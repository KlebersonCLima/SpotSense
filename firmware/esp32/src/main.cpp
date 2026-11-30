#include <Arduino.h>
#include <HTTPClient.h>
#include <SensorVaga.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>

#include "secrets.h"

// SpotSense — vaga física no ESP32 (sensor HC-SR04 + envio por Wi-Fi).
//
// A lógica do sensor está em firmware/comum/SensorVaga (compartilhada com o UNO).
// Quando a situação muda (e a cada INTERVALO_REENVIO_MS), envia:
//   POST <URL_FUNCAO>  headers x-dispositivo-id / x-dispositivo-token
//   corpo {"situacao":"ocupada"} ou {"situacao":"livre"}
//
// Dois núcleos trabalham em paralelo:
//   - loop() (núcleo 1): lê o sensor sem parar e decide livre/ocupada.
//   - tarefaEnvio() (núcleo 0): conecta no Wi-Fi e envia. Um envio HTTPS leva de 1 a
//     2 s; se rodasse no loop(), o sensor ficaria cego durante esse tempo.
//
// Ligue com a vaga VAZIA: a placa mede o fundo e calibra sozinha.
//
// Ligação (ESP32 DevKit): VCC -> 5V (VIN) | GND -> GND | Trig -> GPIO 5
//   Echo -> GPIO 18 **através de divisor de tensão** (o Echo responde com 5 V
//   e o pino do ESP32 aguenta no máximo 3,3 V): Echo -> 1 kΩ -> GPIO 18 -> 2 kΩ -> GND.

const uint8_t PINO_GATILHO = 5;
const uint8_t PINO_ECO = 18;
const uint8_t PINO_LED = 2;  // LED da placa; acende quando a vaga está ocupada

const unsigned long INTERVALO_LEITURA_MS = 10;
// Reenvio periódico (sinal de vida). Curto de propósito: mantém a conexão HTTPS
// aberta, e o próximo envio de uma mudança não paga o aperto de mão TLS (~1 s).
const unsigned long INTERVALO_REENVIO_MS = 10000;
const unsigned long INTERVALO_NOVA_TENTATIVA_MS = 3000;
// Por rede. A rede da casa levou pouco mais de 10 s para conectar nos testes, e
// desistir antes disso fazia a placa abortar uma conexão que estava quase pronta.
const unsigned long TEMPO_LIMITE_WIFI_MS = 20000;

// Imprime a distância lida a cada INTERVALO_DEPURACAO_MS (para diagnóstico no monitor serial).
const bool DEPURACAO = true;
const unsigned long INTERVALO_DEPURACAO_MS = 1000;

SensorVaga sensor(PINO_GATILHO, PINO_ECO);

// Estado compartilhado entre o loop() e a tarefa de envio. A tarefa envia sempre o
// estado mais recente; se a situação mudar durante um envio, ela envia de novo em seguida.
volatile bool situacaoOcupada = false;
volatile uint32_t versaoSituacao = 1;  // aumenta a cada mudança (começa em 1: envia a situação inicial)
volatile uint32_t versaoEnviada = 0;

// Procura redes ao alcance (~2 s). Evita esperar 15 s por uma rede que nem está ligada
// (ex.: hotspot do celular desligado).
int redesEncontradas = -1;

bool redeAoAlcance(const char* ssid) {
    if (redesEncontradas < 0) {
        return true;  // a busca falhou: tenta conectar mesmo assim
    }
    for (int i = 0; i < redesEncontradas; i++) {
        if (WiFi.SSID(i) == ssid) {
            return true;
        }
    }
    return false;
}

// Tenta uma rede e espera até TEMPO_LIMITE_WIFI_MS. Retorna true se conectou.
bool tentarRede(const char* ssid, const char* senha) {
    if (!redeAoAlcance(ssid)) {
        Serial.printf("Wi-Fi \"%s\" fora de alcance; pulando.\n", ssid);
        return false;
    }
    int sinal = 0;
    for (int i = 0; i < redesEncontradas; i++) {
        if (WiFi.SSID(i) == ssid) {
            sinal = WiFi.RSSI(i);
            break;
        }
    }
    Serial.printf("Tentando Wi-Fi \"%s\" (sinal %d dBm)...\n", ssid, sinal);
    WiFi.disconnect();
    WiFi.begin(ssid, senha);
    unsigned long inicio = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - inicio < TEMPO_LIMITE_WIFI_MS) {
        delay(250);
    }
    return WiFi.status() == WL_CONNECTED;
}

// As redes são tentadas NA ORDEM de secrets.h: WIFI_SSID tem prioridade e
// WIFI_SSID_2 só é usada se a primeira não conectar.
void conectarWifi() {
    if (WiFi.status() == WL_CONNECTED) {
        return;
    }
    WiFi.mode(WIFI_STA);
    redesEncontradas = WiFi.scanNetworks();

    bool conectou = tentarRede(WIFI_SSID, WIFI_SENHA);
#ifdef WIFI_SSID_2
    if (!conectou) {
        conectou = tentarRede(WIFI_SSID_2, WIFI_SENHA_2);
    }
#endif
    WiFi.scanDelete();

    if (conectou) {
        // Sem economia de energia do Wi-Fi: no modo padrão o rádio "cochila" entre
        // pacotes, o que soma dezenas a centenas de ms a cada envio.
        WiFi.setSleep(false);
        WiFi.setAutoReconnect(true);
        Serial.printf("Wi-Fi conectado em \"%s\". IP: ", WiFi.SSID().c_str());
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("Wi-Fi indisponível; nova tentativa em breve.");
    }
}

// Conexão reaproveitada entre envios (keep-alive): o aperto de mão TLS, que é a
// parte mais lenta do HTTPS no ESP32, acontece só no primeiro envio, e não a cada um.
// Globais de propósito: vivem o programa inteiro, então não há problema de ordem
// de destruição entre o HTTPClient e o cliente de conexão.
WiFiClientSecure clienteSeguro;
WiFiClient clienteSimples;
HTTPClient http;

// Envia a situação informada. Retorna true se o servidor respondeu 2xx.
bool enviarSituacao(bool ocupada) {
    if (WiFi.status() != WL_CONNECTED) {
        return false;
    }

    static bool clienteConfigurado = false;
    static bool https = String(URL_FUNCAO).startsWith("https");
    if (!clienteConfigurado) {
        clienteSeguro.setInsecure();  // projeto acadêmico: sem validar o certificado
        // Envia cada pacote pequeno na hora, sem esperar para juntar com outros (algoritmo de Nagle).
        clienteSeguro.setNoDelay(true);
        clienteSimples.setNoDelay(true);
        http.setReuse(true);
        http.setTimeout(5000);
        clienteConfigurado = true;
    }

    unsigned long inicio = millis();
    if (https) {
        http.begin(clienteSeguro, URL_FUNCAO);
    } else {
        http.begin(clienteSimples, URL_FUNCAO);
    }
    http.addHeader("Content-Type", "application/json");
    http.addHeader("x-dispositivo-id", DISPOSITIVO_ID);
    http.addHeader("x-dispositivo-token", DISPOSITIVO_TOKEN);

    String corpo = String("{\"situacao\":\"") + (ocupada ? "ocupada" : "livre") + "\"}";
    int codigo = http.POST(corpo);
    String resposta = http.getString();
    http.end();  // com setReuse(true), mantém a conexão aberta para o próximo envio

    bool sucesso = codigo >= 200 && codigo < 300;
    if (!sucesso) {
        // Conexão velha ou derrubada pelo servidor: fecha para abrir uma nova na próxima.
        clienteSeguro.stop();
        clienteSimples.stop();
    }
    Serial.printf("POST %s -> HTTP %d em %lu ms %s\n", corpo.c_str(), codigo, millis() - inicio,
                  resposta.c_str());
    return sucesso;
}

// Roda no núcleo 0: cuida do Wi-Fi e dos envios, sem atrapalhar a leitura do sensor.
void tarefaEnvio(void*) {
    unsigned long ultimoEnvioMs = 0;
    unsigned long ultimaTentativaMs = 0;
    bool ultimaTentativaFalhou = false;

    for (;;) {
        unsigned long agora = millis();
        bool mudancaPendente = versaoEnviada != versaoSituacao;
        bool reenvioPeriodico = agora - ultimoEnvioMs >= INTERVALO_REENVIO_MS;
        // A espera entre tentativas vale só depois de uma FALHA.
        bool podeTentar = !ultimaTentativaFalhou || agora - ultimaTentativaMs >= INTERVALO_NOVA_TENTATIVA_MS;

        if ((mudancaPendente || reenvioPeriodico) && podeTentar) {
            ultimaTentativaMs = agora;
            uint32_t versao = versaoSituacao;
            bool ocupada = situacaoOcupada;
            conectarWifi();
            if (enviarSituacao(ocupada)) {
                versaoEnviada = versao;
                ultimoEnvioMs = millis();
                ultimaTentativaFalhou = false;
            } else {
                ultimaTentativaFalhou = true;
            }
        }
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

void setup() {
    Serial.begin(115200);
    Serial.println("SpotSense ESP32 iniciado");
    pinMode(PINO_LED, OUTPUT);
    sensor.iniciar();  // ligar com a vaga vazia: calibra o fundo
    Serial.printf("Vaga vazia calibrada em %.1f cm\n", sensor.distanciaFundoCm());
    if (sensor.fundoMuitoPerto()) {
        Serial.println("AVISO: sensor muito perto da superficie; eleve o sensor (ideal 10 a 30 cm)");
    }
    situacaoOcupada = sensor.ocupada();

    // 10 KB de pilha: o TLS do HTTPS precisa de bastante memória.
    xTaskCreatePinnedToCore(tarefaEnvio, "envio", 10240, nullptr, 1, nullptr, 0);
}

void loop() {
    if (sensor.atualizar()) {
        digitalWrite(PINO_LED, sensor.ocupada() ? HIGH : LOW);
        Serial.printf("Situação mudou: %s (%.1f cm)\n", sensor.situacao(), sensor.ultimaDistanciaCm());
        situacaoOcupada = sensor.ocupada();
        versaoSituacao = versaoSituacao + 1;
    }

    if (DEPURACAO) {
        static unsigned long ultimaDepuracaoMs = 0;
        unsigned long agora = millis();
        if (agora - ultimaDepuracaoMs >= INTERVALO_DEPURACAO_MS) {
            ultimaDepuracaoMs = agora;
            Serial.printf("dist %.1f cm | fundo %.1f cm | %s\n", sensor.ultimaDistanciaCm(),
                          sensor.distanciaFundoCm(), sensor.situacao());
        }
    }

    delay(INTERVALO_LEITURA_MS);
}

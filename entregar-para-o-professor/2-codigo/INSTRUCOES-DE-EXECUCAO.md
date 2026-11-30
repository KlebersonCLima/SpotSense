# SpotSense — instruções de execução

Repositório: https://github.com/KlebersonCLima/SpotSense
Site publicado (modo nuvem): https://klebersonclima.github.io/SpotSense/

O professor pode **ver o sistema funcionando sem instalar nada** abrindo o site publicado. Para rodar o código, siga abaixo.

## Requisitos

| Item | Versão | Para quê |
|---|---|---|
| Node.js | 22 ou superior | Site |
| pnpm | 11 ou superior | Gerenciador de pacotes (monorepo) |
| Docker Desktop | qualquer recente | Supabase local (banco, login, tempo real, funções) |
| Python | 3.11+ | PlatformIO e ponte serial (só para o hardware) |
| PlatformIO | qualquer recente | Gravar o ESP32 (só para o hardware) |

## 1. Rodar o site (modo local, sem internet)

```bash
pnpm install
pnpm db:start                              # sobe o Supabase local no Docker (1ª vez demora)
cp apps/web/.env.example apps/web/.env     # copie e preencha URL e chave (a saída do comando acima mostra os valores)
pnpm dev                                   # abre em http://localhost:3000
```

No Windows (PowerShell), no lugar do `cp`: `Copy-Item apps/web/.env.example apps/web/.env`.

Ao subir, o banco é criado a partir de `supabase/migrations/` e populado com `supabase/seed.sql`.
Crie uma conta na tela de login e entre.

Comandos úteis:

| Comando | O que faz |
|---|---|
| `pnpm lint` | Verifica o estilo do código |
| `pnpm typecheck` | Verifica os tipos TypeScript |
| `pnpm db:reset` | Recria o banco do zero |
| `pnpm db:types` | Regenera os tipos a partir do banco |
| `pnpm db:stop` | Desliga o Supabase local |

## 2. Testar a vaga física sem a placa (simulando o ESP32)

1. No site, abra um estacionamento, crie uma vaga **física** e registre um **dispositivo IoT** nela. Copie o **identificador** e o **token** (o token aparece uma única vez).
2. Envie a situação como o ESP32 faria:

```bash
curl -X POST "http://127.0.0.1:54321/functions/v1/iot-situacao-vaga" \
  -H "x-dispositivo-id: <identificador>" \
  -H "x-dispositivo-token: <token>" \
  -H "Content-Type: application/json" \
  -d '{"situacao":"ocupada"}'
```

Resposta esperada: `200 {"ok":true,...}`, e a vaga muda de cor no site sozinha. Com token errado: `401`.
Se a função não responder, rode `pnpm functions:serve` em outro terminal.

## 3. Montar o hardware (ESP32 + sensor)

Guia completo em [`firmware/README.md`](../../firmware/README.md). Resumo:

| HC-SR04 | ESP32 (DevKit) | Observação |
|---|---|---|
| VCC | VIN (5 V) | |
| GND | GND | |
| Trig | GPIO 5 | |
| Echo | GPIO 18 | **Por um divisor de tensão** (1 kΩ + 2 kΩ), pois o Echo responde com 5 V |

1. Em `firmware/esp32/include/`, copie `secrets.example.h` para `secrets.h` e preencha Wi-Fi, URL da função, identificador e token (`secrets.h` **não vai para o git**).
2. Conecte o ESP32 por USB e, em `firmware/esp32`, rode `python -m platformio run -t upload`.
3. Acompanhe com `python -m platformio device monitor` (115200). Deve aparecer `POST ... -> HTTP 200`.
4. **Ligue a placa com a vaga vazia**: nesse momento ela mede o "fundo".

Destino do envio (`URL_FUNCAO`):

| Modo | URL |
|---|---|
| Nuvem | `https://<projeto>.supabase.co/functions/v1/iot-situacao-vaga` |
| Local | `http://<IP do notebook>:54321/functions/v1/iot-situacao-vaga` (notebook e ESP32 na mesma rede) |

Protótipo alternativo com Arduino UNO (sem Wi-Fi): grave `firmware/uno` e rode `firmware/ponte/ponte_serial.py` no notebook (configuração em `firmware/ponte/.env.example`).

## 4. Publicação na nuvem

A cada push na `main`, o workflow `.github/workflows/pages.yml` gera o site estático e publica no GitHub Pages. O banco e a função ficam no Supabase na nuvem.

## Segurança — o que **não** está no pacote

`secrets.h`, `.env`, chaves `service_role`, `node_modules` e `.nuxt` ficam de fora. A chave pública do Supabase usada pelo site é protegida por RLS; a `service_role` existe só dentro da Edge Function.

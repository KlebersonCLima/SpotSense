# Evidências (prints, fotos e screencasts)

Material de apoio ao relatório, aos slides e ao vídeo. Salve em `prints/` e `videos-demo/`.

## Prints (telas da aplicação)

- [x] Login
- [x] Lista de estacionamentos
- [x] Mapa de vagas com vagas livres e ocupadas (simulada e física visíveis)
- [x] Vaga física tentando ser alterada pela tela (bloqueio)
- [x] Feed de atividade mostrando origem "Sensor IoT"
- [x] Modal de registro do dispositivo IoT (esconder o token!)
- [x] Versão celular (barra inferior)
- [ ] Monitor serial do ESP32 mostrando `POST ... -> HTTP 200`
- [ ] Terminal com `curl` retornando 200 e 401

## Fotos

- [x] Maquete completa
- [x] Ligação do sensor ao ESP32 (com o divisor de tensão visível)

## Screencasts

- [ ] Sensor detectando e a vaga mudando no site (tela + maquete)
- [ ] Teste de falso alarme / estabilidade do sensor

## Medições para o relatório (seção Resultados)

- [ ] Tempo entre o objeto surgir e a vaga mudar (≥ 10 testes)
- [ ] Acertos e erros do sensor em N ensaios
- [ ] Faixa de distância confiável

> Cuidado: **nunca** deixe token, `secrets.h` ou chave do Supabase aparecendo nos prints.

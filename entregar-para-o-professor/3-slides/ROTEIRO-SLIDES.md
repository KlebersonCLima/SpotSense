# Slides da apresentação em sala (10 pts)

**Exigência do professor:** conjunto de slides que registre, de forma clara e organizada, **todas as etapas desenvolvidas ao longo do semestre**, com **objetivos e resultados alcançados**. Pode incluir **prints e/ou screencasts** da aplicação em execução.

**Tempo:** os grupos têm ~10 minutos (horários de 10 em 10 min no cronograma). Mire em 8 min de fala + perguntas.
**Datas:** 02/12 (quarta) ou 04/12 (sexta) — confirmar a do grupo.

Salvar aqui: `SpotSense-slides.pptx` e `SpotSense-slides.pdf`. Prints em `prints/` (ou reaproveitar de `../5-evidencias/prints/`).

## Estrutura sugerida (≈ 14 slides)

| # | Slide | Conteúdo | Visual |
|---|---|---|---|
| 1 | Capa | SpotSense, grupo, integrantes, disciplina, professor | Logo |
| 2 | Problema | Procurar vaga livre gasta tempo; gestor não sabe a ocupação | Foto/ícone |
| 3 | Solução e diferencial | Sensor real → site em tempo real; vagas simuladas + 1 vaga física | Diagrama curto |
| 4 | Objetivos | Os objetivos específicos do relatório (seção 3) | Lista |
| 5 | Arquitetura | Sensor → ESP32 → Edge Function → Banco → Realtime → Site | Diagrama |
| 6 | **Etapa 1 — Estrutura** | Monorepo, regras, documentação · *Resultado:* base pronta | — |
| 7 | **Etapa 2 — Banco e site** | Tabelas, RLS, triggers, mapa em tempo real, Edge Function · *Resultado:* testado com `curl` | Print do mapa |
| 8 | **Etapa 3 — Padronização** | Código e banco em português · *Resultado:* lint e typecheck limpos | — |
| 9 | **Etapa 4 — Protótipo UNO** | Sensor + UNO + ponte serial · *Resultado:* mão no sensor muda a vaga | Foto |
| 10 | **Etapa 5 — Ajuste do sensor** | Falsos alarmes → mediana, calibração, histerese, 3 confirmações | Gráfico de leituras |
| 11 | **Etapa 6 — ESP32 / Etapa 7 — Nuvem** | Wi-Fi direto à função; Supabase na nuvem + GitHub Pages · *Resultado:* HTTP 200 e site refletindo | Print do monitor serial |
| 12 | Segurança | Token com hash, service_role só no servidor, regra no banco, RLS | Tabela |
| 13 | Demonstração | Screencast curto (ou demo ao vivo com plano B) | Vídeo |
| 14 | Resultados, limitações e próximos passos | Números medidos; 1 vaga física; mais sensores | Tabela |
| 15 | Conclusão e perguntas | Aprendizados · links do repositório e do site | QR code |

> Cada etapa precisa de **objetivo** e **resultado** explícitos — é o que o professor pede. As etapas acima vêm do histórico real do Git (04/11, 13/11, 26/11) e de [docs/guia-de-apresentacao.md](../../docs/guia-de-apresentacao.md), seção 5. Se o grupo tiver feito outras etapas no semestre (pesquisa, escolha de sensor, maquete, definição de requisitos), **acrescente-as** — o enunciado pede todas.

## Prints/screencasts a capturar

Ver a lista em [../5-evidencias/LEIAME.md](../5-evidencias/LEIAME.md).

## Perguntas prováveis

Respostas prontas em [docs/guia-de-apresentacao.md](../../docs/guia-de-apresentacao.md), seção 7.

## Checklist antes de apresentar

- [ ] Placa ligada com a vaga **vazia** (é aí que calibra)
- [ ] Wi-Fi 2,4 GHz disponível (casa ou hotspot do celular)
- [ ] Site aberto e logado
- [ ] Plano B: Docker + `pnpm db:start` + `pnpm dev`, placa apontando para o notebook
- [ ] Slides abertos em `.pdf` também (se o `.pptx` falhar)

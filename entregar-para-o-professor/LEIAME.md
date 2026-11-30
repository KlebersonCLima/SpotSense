# Entrega final: SpotSense (40 pontos)

Tudo o que vai para o professor fica **somente nesta pasta**.

- **Prazo de envio:** 01/12/2026
- **Apresentação em sala:** 02/12 (quarta) ou 04/12 (sexta). Confirmar a data do grupo.

## Estrutura

```
entregar-para-o-professor/
├── LEIAME.md                 este guia
├── relatorio/                relatório em LaTeX (template da disciplina)
│   ├── main.tex              arquivo principal
│   ├── secoes/               uma seção por arquivo (00 a 07)
│   └── figuras/              imagens usadas no relatório
├── codigo/                   instruções de execução e arquitetura dos arquivos
├── slides/                   roteiro dos slides
└── video-pitch/              roteiro do vídeo (e onde salvar o vídeo)
```

## Pontuação x o que entregar

| Pontos | Critério | Onde | Estado |
|---|---|---|---|
| 10 | Proposta e Relatório Final | [relatorio](relatorio/) | Escrito e completo. Falta preencher **2 campos** (e-mails e orientador) e compilar no Overleaf |
| 10 | Complexidade e desenvolvimento | [codigo](codigo/) e GitHub | Código publicado no GitHub, com instruções e arquitetura |
| 10 | Vídeo pitch (máx. 3 min) | [video-pitch](video-pitch/) | Falta gravar |
| 10 | Apresentação em sala | [slides](slides/) | Falta montar os slides |

## O que falta fazer

1. **Relatório:** em `relatorio/main.tex`, trocar `\emailsintegrantes` e `\orientador` (aparecem em vermelho). Enviar a pasta `relatorio/` inteira ao Overleaf e compilar com **pdfLaTeX**. O relatório **não foi compilado antes de entregar a você**; se o Overleaf mostrar erro, o log aponta a linha.
2. **Fotos que ainda faltam** (opcionais, melhoram o relatório): a ligação do sensor ao ESP32 de perto (com o divisor de tensão), o print do monitor serial com `POST ... HTTP 200` e o terminal com o `curl` retornando 200 e 401. Salvar em `relatorio/figuras/` e incluir em `04-implementacao-resultados.tex`.
3. **Vídeo:** gravar seguindo [video-pitch/ROTEIRO.md](video-pitch/ROTEIRO.md). Menos de 3:00.
4. **Slides:** montar seguindo [slides/ROTEIRO-SLIDES.md](slides/ROTEIRO-SLIDES.md).
5. **Código:** conferir se o push final foi feito e se o repositório abre sem login.

## Checklist final de envio

- [ ] `relatorio.pdf` gerado no Overleaf, sem texto vermelho
- [ ] Repositório público com o push final: https://github.com/KlebersonCLima/SpotSense
- [ ] Site abrindo: https://klebersonclima.github.io/SpotSense/
- [ ] Slides exportados em `.pptx` e `.pdf`
- [ ] Vídeo com duração de até 3:00 e áudio audível
- [ ] Todos os integrantes citados no relatório e nos slides
- [ ] Forma de envio conferida (plataforma ou e-mail do professor)

## Imagens do relatório

Todas ficam em `relatorio/figuras/`, com o padrão `origem-contexto-assunto.jpg`:

| Arquivo | O que mostra |
|---|---|
| `maquete-sensor-vaga.jpg` | Maquete com o sensor sobre a vaga |
| `site-login.jpg` | Tela de login |
| `site-modal-dispositivo-iot.jpg` | Registro do dispositivo (token coberto) |
| `site-desktop-mapa-vagas-simuladas.jpg` | Mapa com vagas simuladas (desktop) |
| `site-desktop-atividade-sensor.jpg` | Mapa e atividade do sensor (desktop) |
| `site-desktop-bloqueio-vaga-fisica.jpg` | Aviso ao clicar numa vaga física (desktop) |
| `site-celular-vaga-fisica-ocupada.jpg` | Vaga 20 ocupada (celular) |
| `site-celular-vaga-fisica-livre.jpg` | Vaga 20 livre (celular) |
| `site-celular-atividade-sensor.jpg` | Aba de atividade (celular) |
| `site-celular-bloqueio-vaga-fisica.jpg` | Aviso ao clicar numa vaga física (celular) |

> Nunca salvar aqui imagens com token, senha de Wi-Fi ou chave do Supabase visíveis.

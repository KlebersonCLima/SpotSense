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
├── slides/                   apresentação (pitch.html) e roteiro de falas
└── video-pitch/              roteiro do vídeo (e onde salvar o vídeo)
```

## Pontuação x o que entregar

| Pontos | Critério | Onde | Estado |
|---|---|---|---|
| 10 | Proposta e Relatório Final | [relatorio](relatorio/) | Escrito e completo. Falta compilar no Overleaf e conferir o PDF |
| 10 | Complexidade e desenvolvimento | [codigo](codigo/) e GitHub | Código publicado no GitHub, com instruções e arquitetura |
| 10 | Vídeo pitch (máx. 3 min) | [video-pitch](video-pitch/) | Roteiro com fala pronto; falta gravar |
| 10 | Apresentação em sala | [slides](slides/) | **Pronta**: `pitch.html?sala` (8 slides, ~5 min) + demo ao vivo |

## O que falta fazer

1. **Relatório:** o cabeçalho já está preenchido. Enviar a pasta `relatorio/` inteira ao Overleaf e compilar com **pdfLaTeX**. O relatório **não foi compilado antes de entregar a você**; se o Overleaf mostrar erro, o log aponta a linha.
2. **Fotos que ainda faltam** (opcionais, melhoram o relatório): a ligação do sensor ao ESP32 de perto (com o divisor de tensão), o print do monitor serial com `POST ... HTTP 200` e o terminal com o `curl` retornando 200 e 401. Salvar em `relatorio/figuras/` e incluir em `04-implementacao-resultados.tex`.
3. **Vídeo:** gravar seguindo [video-pitch/ROTEIRO.md](video-pitch/ROTEIRO.md). Menos de 3:00.
4. **Slides:** abrir `slides/pitch.html` (vídeo) e `slides/pitch.html?sala` (sala) e ensaiar. Quem fala o quê: [slides/ROTEIRO-FALAS.txt](slides/ROTEIRO-FALAS.txt). Se o grupo teve outras etapas do semestre, acrescentar no slide de etapas.
5. **Código:** conferir se o push final foi feito e se o repositório abre sem login.

## Checklist final de envio

- [ ] `relatorio.pdf` gerado no Overleaf, sem texto vermelho
- [ ] Repositório público com o push final: https://github.com/KlebersonCLima/SpotSense
- [ ] Site abrindo: https://klebersonclima.github.io/SpotSense/
- [ ] Slides: `slides/pitch.html?sala` para apresentar (vídeo: `slides/pitch.html`); PDF de reserva: `slides/SpotSense-pitch.pdf`
- [ ] Vídeo com duração de até 3:00 e áudio audível
- [ ] Todos os integrantes citados no relatório e nos slides
- [ ] Forma de envio conferida (plataforma ou e-mail do professor)

## Imagens do relatório

Todas ficam em `relatorio/figuras/`, com o padrão `origem-contexto-assunto.jpg`:

| Arquivo | O que mostra |
|---|---|
| `maquete-sensor-vaga.jpg` | Maquete com o sensor sobre a vaga |
| `site-modal-dispositivo-iot.jpg` | Registro do dispositivo (token coberto) |
| `site-desktop-atividade-sensor.jpg` | Mapa e atividade do sensor (desktop) |
| `site-celular-vaga-fisica-ocupada.jpg` | Vaga 20 ocupada (celular) |
| `site-celular-vaga-fisica-livre.jpg` | Vaga 20 livre (celular) |
| `site-celular-bloqueio-vaga-fisica.jpg` | Aviso ao clicar numa vaga física (celular) |

O esquema elétrico, o diagrama de arquitetura, o fluxograma e o gráfico de tempos são desenhados no próprio LaTeX (TikZ e pgfplots), então não há arquivo de imagem para eles.

> Nunca salvar aqui imagens com token, senha de Wi-Fi ou chave do Supabase visíveis.

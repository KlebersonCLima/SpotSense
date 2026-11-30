# Slides da apresentação em sala (10 pts)

**Exigência do professor:** slides que registrem, de forma clara e organizada, **todas as etapas desenvolvidas ao longo do semestre**, com **objetivos e resultados alcançados**, podendo incluir prints e screencasts da aplicação.

**Datas:** 02/12 (quarta) ou 04/12 (sexta). Cada grupo tem cerca de 10 minutos. Confirmar a data do grupo.

## O que tem aqui

| Arquivo | Para quê |
|---|---|
| `index.html` | A apresentação (site de slides). **Abrir com duplo clique no navegador.** |
| `SpotSense-slides.pdf` | A mesma apresentação em PDF (14 páginas), para enviar ou usar de reserva |
| `estilo.css` | Visual dos slides |
| `lib/` | Biblioteca Reveal.js (licença MIT), já incluída. **Funciona sem internet.** |

As imagens dos slides vêm de `../relatorio/figuras/`. **Não mova** a pasta `slides/` para longe da pasta `relatorio/`, senão as imagens somem.

## Como apresentar

1. Abra `index.html` no Chrome ou no Edge (duplo clique).
2. **Tela cheia: tecla `F`.** Sair: `Esc`.
3. Avançar: seta direita, espaço ou clique nas setas. Voltar: seta esquerda.
4. Muitos slides têm animação: cada toque na seta revela o próximo item.
5. `Esc` mostra a **visão geral** de todos os slides (bom para pular para um específico).
6. `S` abre a **visão do apresentador**, com as anotações de fala de cada slide (precisa abrir pelo navegador; se não abrir, use o roteiro abaixo).

## Gerar o PDF de novo (se mudar algo)

Abra `index.html?print-pdf` no Chrome, aperte `Ctrl+P`, escolha **Salvar como PDF**, margens **Nenhuma**, ative **Gráficos de plano de fundo**. Cada slide vira uma página.

## Roteiro dos 14 slides (cerca de 10 minutos)

| # | Slide | Tempo | O que falar |
|---|---|---|---|
| 1 | Capa | 0:20 | Apresentar o grupo e o projeto |
| 2 | O problema | 0:40 | Motorista, gestor e cidade: falta informação automática sobre cada vaga |
| 3 | A solução | 0:50 | Caminho da informação; vaga simulada x vaga física |
| 4 | Hardware e maquete | 0:40 | ESP32, sensor, divisor de tensão, LED, Wi-Fi |
| 5 | Etapas (1/2) | 0:50 | Estrutura, banco e site, protótipo com UNO |
| 6 | Etapas (2/2) | 0:50 | Ajuste do sensor, ESP32 e nuvem, testes |
| 7 | Como o sensor decide | 0:50 | Mediana, calibração, margem, histerese |
| 8 | Segurança | 0:40 | Token com hash, chave fora da placa, regra no banco |
| 9 | A aplicação | 0:30 | Mapa, vaga física, atividade com origem do sensor |
| 10 | Demonstração | 1:30 | **Demo ao vivo** com o roteiro do slide |
| 11 | Resultados dos testes | 0:50 | 6 de 6 corretas; 3,2 s medido; 1 a 1,5 s estimado |
| 12 | Problemas e aprendizados | 0:40 | Sensor danificado, histerese, margem, Wi-Fi |
| 13 | Oportunidade de negócio | 0:30 | Quem compraria, como vender, o que falta |
| 14 | Conclusão | 0:30 | Resumo, próximos passos e links. Abrir para perguntas |

> O professor pediu **todas as etapas do semestre**. Os slides 5 e 6 usam as etapas registradas no Git (04/11 a 30/11). Se o grupo teve outras etapas antes do código (pesquisa, escolha do sensor, montagem da maquete), **acrescentem** nesses slides.

## Antes de apresentar

- [ ] Abrir `index.html` e passar por todos os slides uma vez
- [ ] **Hotspot do celular ligado** (2,4 GHz) antes de ligar a placa
- [ ] Placa ligada com a vaga **vazia** e "Wi-Fi conectado" no monitor
- [ ] Objeto com **2 cm ou mais**, bem sob o sensor
- [ ] Site aberto e logado (para a demo do slide 10)
- [ ] `SpotSense-slides.pdf` à mão, caso o navegador falhe
- [ ] Respostas às perguntas prováveis: [docs/guia-de-apresentacao.md](../../docs/guia-de-apresentacao.md), seção 7

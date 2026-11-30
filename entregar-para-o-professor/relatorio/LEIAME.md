# Relatório Final (LaTeX)

Segue o template da disciplina (PUC Minas, "Internet das Coisas: Aplicações e Oportunidades de Negócio"), com as mesmas seções e numeração.

| Seção do template | Arquivo |
|---|---|
| Título, subtítulo, autores | `main.tex` |
| Resumo | `secoes/00-resumo.tex` |
| 1. Introdução | `secoes/01-introducao.tex` |
| 2. Objetivos | `secoes/02-objetivos.tex` |
| 3. Materiais Utilizados | `secoes/03-materiais.tex` |
| 4. Implementação e Resultados | `secoes/04-implementacao-resultados.tex` |
| 5. Análise de Aplicação e Oportunidades de Negócio | `secoes/05-oportunidades-negocio.tex` |
| 6. Conclusão | `secoes/06-conclusao.tex` |
| 7. Referências Bibliográficas | `secoes/07-referencias.tex` |

## Compilar no Overleaf

1. Compacte a pasta `relatorio/` em `.zip` e use **New Project > Upload Project**.
2. Em **Menu > Compiler**, escolha **pdfLaTeX**. O arquivo principal é `main.tex`.
3. O cabeçalho (autores e e-mails) já está preenchido no `main.tex`.

> O relatório não foi compilado antes da entrega (não havia LaTeX neste computador). Se aparecer erro no Overleaf, o log indica a linha.

## Pendências

- Conferir o último e-mail do cabeçalho: o texto colado terminava em `1467695@pucminas.edu.` e eu completei com `.br`.
- Opcional: incluir foto da ligação do sensor ao ESP32, print do monitor serial e do `curl`. Salvar em `figuras/` e inserir com `\includegraphics` em `04-implementacao-resultados.tex`.
- Tempo de resposta: a versão final do firmware está registrada como **estimativa** (1 a 1,5 s). Se medirem com cronômetro, troquem a estimativa pelo número medido na subseção "Testes e resultados".

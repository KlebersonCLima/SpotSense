# Relatório Final (LaTeX) — segue o template do professor

O template recebido (`template_projeto_final_IOT.pdf`, PUC Minas, "Internet das Coisas: Aplicações e Oportunidades de Negócio") foi seguido seção por seção:

| Template | Arquivo |
|---|---|
| Título, subtítulo, autores, e-mails | `main.tex` (cabeçalho) |
| Resumo (1 frase: Introdução, Problema, Objetivos, Desenvolvimento, Contribuição) | `secoes/00-resumo.tex` |
| 1. Introdução | `secoes/01-introducao.tex` |
| 2. Objetivos | `secoes/02-objetivos.tex` |
| 3. Materiais Utilizados (Hardware / Software) | `secoes/03-materiais.tex` |
| 4. Implementação e Resultados | `secoes/04-implementacao-resultados.tex` |
| 5. Análise de Aplicação e Oportunidades de Negócio (**"essencial na disciplina"**) | `secoes/05-oportunidades-negocio.tex` |
| 6. Conclusão | `secoes/06-conclusao.tex` |
| 7. Referências (ordem alfabética, fonte 12, 6 pt antes, 1ª linha sem recuo, demais 0,5 cm) | `secoes/07-referencias.tex` |

Formato: A4, Times 12 pt, texto justificado, títulos em negrito, mesma numeração do template.

## Como compilar

Não há LaTeX neste computador. O rascunho **ainda não foi compilado**.

- **Overleaf (mais fácil):** envie esta pasta (`main.tex`, `secoes/`, `figuras/`) e compile com **pdfLaTeX**.
- **Local:** instale o MiKTeX e rode `pdflatex main` duas vezes.

## O que falta

- Trocar todos os `PREENCHER` (aparecem em vermelho): autores, e-mails, orientador, lista real de materiais, datas de acesso das referências, anos.
- **Seção 4** — o template pede *diagramas, fluxogramas, esquemas elétricos, prints de dashboards, trechos de código e fotos do protótipo*. Salve as imagens em `figuras/` e descomente os trechos `% FIGURA:`.
- **Seção 4, Testes e resultados** — o template sugere tabela de valores **esperados × obtidos**; preencher com medições reais.
- **Seção 5** — rascunho conceitual; se puder, acrescente dados de mercado com fonte e custo por vaga.
- Revisar tudo: o texto foi gerado a partir da documentação do repositório.

# Vídeo pitch comercial (10 pts)

**Exigência do professor:** no máximo **3 minutos**, com **problema**, **motivação/justificativa** e **demo da solução**, em formato de **pitch comercial**.

**Meta:** 2:40 a 2:55 de vídeo, para sobrar folga. Salvar aqui como `SpotSense-pitch.mp4`.

**Slides do vídeo:** abrir `slides/pitch.html` (6 slides, em tela cheia com `F`). Quem fala cada parte está em `slides/ROTEIRO-FALAS.txt`. Se o professor aceitar uma pessoa só, ela lê tudo.

## Roteiro com fala

| Tempo | Parte | O que aparece | Fala sugerida |
|---|---|---|---|
| 0:00 a 0:25 | **Problema** | Slides 1 e 2 do `pitch.html` | "Todo mundo já rodou um estacionamento inteiro atrás de vaga. Perde tempo, gasta combustível e ainda atrapalha quem está saindo. E para quem administra o lugar, não existe um número confiável de quantas vagas estão ocupadas agora." |
| 0:25 a 0:55 | **Motivação** | Slide 3 do `pitch.html` (fluxo sensor → site) | "Hoje sensor e placa com Wi-Fi custam pouco, então dá para saber a situação de cada vaga. Foi isso que a gente fez no SpotSense: um sensor mede a vaga, uma placa envia a informação e o site atualiza sozinho, sem ninguém clicar." |
| 0:55 a 2:05 | **Demo** | Slide 4 e gravação da tela do site ao lado da maquete (passos abaixo) | Narrar cada passo da demo, curto: "Aqui está o mapa com as vagas. Essas são simuladas, mudam com um clique. Esta é a vaga física: se eu tentar clicar, o sistema não deixa. Agora vou colocar um objeto sob o sensor... a vaga muda para ocupada sozinha. Tiro o objeto, volta para livre. E na atividade aparece que a origem foi o sensor IoT." |
| 2:05 a 2:35 | **Valor** | Slide 5 do `pitch.html` | "Para o gestor, são dados de ocupação em tempo real. Para o motorista, achar vaga mais rápido. E é um serviço que escala: cada vaga é uma placa com token próprio, e o modelo é assinatura por vaga monitorada." |
| 2:35 a 2:50 | **Fechamento** | Slide 6 do `pitch.html`, com os links | "Eu sou [nome], e esse é o SpotSense. O código e o site estão no GitHub, os links estão na tela. Obrigado." |

## Passos da demo (1:10)

1. Mostrar o mapa de vagas (3 s).
2. Clicar numa vaga **simulada**: ela troca na hora.
3. Clicar na vaga **física**: aparece o aviso de que só o sensor muda o estado.
4. **Colocar o objeto** sob o sensor: a vaga 20 vira ocupada e o aviso aparece. Mostrar a maquete e a tela juntas.
5. **Tirar o objeto**: volta para livre.
6. Abrir a **atividade** e mostrar a origem "Sensor IoT".

## Antes de gravar

- [ ] **Hotspot do celular ligado** (2,4 GHz) antes de ligar a placa. A placa tenta o hotspot primeiro.
- [ ] Ligar a placa com a **vaga vazia** (é aí que ela calibra) e esperar o "Wi-Fi conectado".
- [ ] Objeto com **2 cm ou mais de altura**, colocado **bem embaixo do sensor**. Objeto fino ou na borda não é detectado.
- [ ] Site aberto e logado, na página do estacionamento com a vaga física.
- [ ] Gravar a tela do computador e a maquete (celular parado, sem tremer). Dá para gravar tudo junto, com a tela e a maquete no mesmo enquadramento.
- [ ] Fazer **um ensaio** antes e **cronometrar**: menos de 3:00.
- [ ] Áudio claro, sem ruído de fundo.

## Plano B para a gravação

Se o sensor falhar no dia, grave a demo da vaga física com o `curl` simulando a placa (comando em `codigo/INSTRUCOES-DE-EXECUCAO.md`) e diga na narração que a chamada simula o ESP32. É menos convincente que o sensor real, então use só como reserva.

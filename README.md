<h1 align="center">Chocadeira Automatizada com ESP32</h1>

<p align="center"><b>Sistemas Embarcados · Instrumentação · Automação e Controle</b></p>
<p align="center">Projeto acadêmico de Instrumentação — UFERSA, 2026</p>

<p align="center">
  <img src="https://img.shields.io/badge/ESP32-000000?style=flat-square&amp;logo=espressif&amp;logoColor=white" alt="ESP32"/>
  <img src="https://img.shields.io/badge/C%2B%2B-00599C?style=flat-square&amp;logo=cplusplus&amp;logoColor=white" alt="C++"/>
  <img src="https://img.shields.io/badge/Arduino-00979D?style=flat-square&amp;logo=arduino&amp;logoColor=white" alt="Arduino"/>
  <img src="https://img.shields.io/badge/Firmware-V5.0-7952A3?style=flat-square" alt="Firmware V5.0"/>
</p>

## Sobre o projeto

Sistema embarcado para monitoramento térmico e automação de uma chocadeira, desenvolvido com ESP32. A solução integra aquisição e tratamento de sinais, controle de temperatura por histerese, interface local e acionamento temporizado de dispositivos eletromecânicos.

A equipe atuou na **instrumentação, programação embarcada, integração eletromecânica e testes**, aproveitando o gabinete de madeira e a bandeja de roletes já existentes.

| Funcionalidade | Implementação |
| --- | --- |
| Controle térmico | Sensor NTC, aquisição analógica e controle ON/OFF |
| Rolagem automatizada | Acionamento temporizado de motor síncrono |
| Circulação de ar | Ventilação contínua |
| Ovoscopia | Comando local e desligamento temporizado |
| Interface | OLED, botões e armazenamento da referência |

## Arquitetura do sistema

<p align="center">
  <img src="assets/arquitetura_sistema.png" width="900" alt="Diagrama funcional das entradas, ESP32, interface e atuadores"/>
</p>
<p align="center"><sub>Arquitetura funcional do sistema; não representa ligações elétricas de potência.</sub></p>

O ESP32 recebe o sinal do sensor NTC e os comandos dos botões, processa a temperatura e controla os quatro canais utilizados do módulo de relés. O OLED apresenta as informações de operação em tempo real.

## Protótipo

<p align="center">
  <img src="assets/chocadeira_interior.jpg" width="850" alt="Chocadeira aberta, com lâmpadas de aquecimento e bandeja de roletes"/>
</p>
<p align="center"><sub>Protótipo integrado durante os testes de funcionamento.</sub></p>

<table align="center">
  <tr>
    <th>Interface de controle</th>
    <th>Acionamento eletromecânico</th>
  </tr>
  <tr>
    <td align="center" valign="top"><img src="assets/interface_esp32_oled.jpg" width="270" alt="ESP32 e display OLED em operação"/></td>
    <td align="center" valign="top"><img src="assets/mecanismo_rolagem.jpg" width="204" alt="Motor externo e mecanismo de rolagem"/></td>
  </tr>
  <tr>
    <td align="center"><sub>Monitoramento e ajuste de temperatura.</sub></td>
    <td align="center"><sub>Motor síncrono integrado à haste e à bandeja.</sub></td>
  </tr>
</table>

### Simulação do mecanismo de rolagem

<p align="center">
  <img src="assets/simulacao_mecanismo_rolagem_revisada.gif" width="900" alt="Animação 3D do mecanismo de rolagem"/>
</p>
<p align="center"><sub>Reconstrução cinemática ilustrativa, baseada na montagem e no movimento observado. Modelo sem escala.</sub></p>

A rotação do motor é convertida em deslocamento alternado por meio do pino, da chapa rasgada e da haste ligada à bandeja. A animação ilustra a alternância de sentido relatada pela equipe, com 12 s por sentido. O firmware apenas temporiza a energização do motor; não controla seu sentido de rotação.

## Desenvolvimento e implementação

### Instrumentação e controle térmico

A temperatura é estimada pela equação de Steinhart–Hart, a partir da resistência de um termistor NTC de 10 kΩ. O firmware calcula a média de 32 amostras do ADC e atualiza a leitura a cada 500 ms.

O controle opera em malha fechada, por histerese: com a referência inicial de 37,5 °C, o aquecimento liga a 37,3 °C ou abaixo e desliga a 37,5 °C ou acima. Entre esses limites, mantém-se o estado anterior.

| Parâmetro | Valor no firmware V5.0 |
| --- | ---: |
| Referência inicial | 37,5 °C |
| Histerese | 0,2 °C |
| Intervalo com motor desligado | 60 s |
| Tempo de acionamento do motor | 12 s |
| Tempo máximo da ovoscopia | 60 s |

Os tempos de rolagem foram configurados para a demonstração acadêmica, não para um ciclo completo de incubação.

### Hardware e firmware

| Componente | Aplicação |
| --- | --- |
| ESP32 DevKit V1 | Processamento e controle |
| NTC de 10 kΩ e divisor resistivo | Medição de temperatura |
| OLED SSD1306 (128 × 64, I²C) | Interface de monitoramento |
| Botões | Ajuste e confirmação da referência |
| Módulo de relés SONGLE (8 canais, 4 usados) | Acionamento das cargas |
| Duas lâmpadas de 42 W / 220 V | Aquecimento |
| Cooler nominal de 12 V | Circulação de ar, testado a 5 V |
| Motor síncrono de micro-ondas / 220 V | Rolagem automatizada |
| Lâmpada de ovoscopia | Observação dos ovos |

O firmware foi desenvolvido em C++ no Arduino IDE, utilizando Wire, Adafruit GFX, Adafruit SSD1306 e Preferences. Implementa temporização não bloqueante com `millis()`, armazenamento da referência em NVS, ovoscopia temporizada, alarme visual e tratamento de falhas do sensor.

### Interface local — OLED e botões

O OLED exibe a temperatura estimada, a referência selecionada e os estados do aquecimento (L), ventilação (F), motor (M) e ovoscopia (OVO).

| Botão | GPIO | Função |
| :---: | :---: | --- |
| B2 | 4 | Aumentar a referência em 0,1 °C |
| B3 | 16 | Diminuir a referência em 0,1 °C |
| B4 | 17 | Toque curto: confirmar e armazenar o ajuste, se disponível |
| B4 | 17 | Toque de 2 s: alternar a ovoscopia |

A referência é ajustável entre 37,4 e 37,7 °C. O firmware adota debounce de 40 ms e entradas com pull-up interno.

### Integração elétrica e pinagem

| GPIO | Periférico |
| :---: | --- |
| 34 | NTC — entrada analógica |
| 21 / 22 | OLED — SDA / SCL |
| 25 | IN1 — aquecimento |
| 27 | IN2 — circulação de ar |
| 33 | IN3 — motor de rolagem |
| 23 | IN4 — ovoscopia |

Os relés são comandados em nível baixo (LOW). Em caso de falha detectada no NTC, o firmware comanda o desligamento do aquecimento, motor e ovoscopia, mantendo a ventilação ligada. A pinagem acima corresponde ao firmware V5.0 e não constitui um esquema de potência.

Detalhes sobre instrumentação, alimentação e pinagem: [hardware/componentes_e_pinagem.md](hardware/componentes_e_pinagem.md).

## Resultados e limitações

Durante o desenvolvimento, foram verificadas a resposta do NTC ao aquecimento, a interface local, o acionamento de quatro canais de relés e o funcionamento dos atuadores.

A caracterização anterior do termistor apresentou erro RMS de ajuste de 0,18 °C e erro máximo de 0,59 °C, no intervalo de 0,6 a 51 °C. Esses dados referem-se à caracterização do sensor, não à exatidão térmica da chocadeira montada.

O protótipo não teve validação de um ciclo completo de incubação, uniformidade térmica, monitoramento de umidade ou avaliação de eclosão. Consulte [os registros de testes](testes/resultados.md).

> **Segurança:** protótipo acadêmico com cargas de 220 V, sem validação elétrica ou térmica para operação autônoma. Rotinas de falha do firmware não substituem proteções independentes de hardware.

## Estrutura do repositório

| Diretório | Conteúdo |
| --- | --- |
| [firmware/](firmware/Chocadeira_ESP32/Chocadeira_ESP32.ino) | Código-fonte do firmware V5.0 |
| [hardware/](hardware/componentes_e_pinagem.md) | Componentes, instrumentação e pinagem |
| [testes/](testes/resultados.md) | Registros de funcionamento e limitações |
| [assets/](assets/) | Fotografias, diagramas e simulação cinemática |

## Autoria

Projeto desenvolvido em grupo na Universidade Federal Rural do Semi-Árido (UFERSA), Campus Pau dos Ferros, na disciplina de Instrumentação.

- [Stheffany da Câmara Guilhermino](https://github.com/cstherg)
- [Pablo Geraldo Linhares do Nascimento Leite](https://github.com/pablonascimento1)
- [Carlos Henrique de Queiroz](https://github.com/CarlossQueiroz)

**Docente:** Prof. Dr. Francisco Carlos Gurgel da Silva Segundo.

**Referências:** Steinhart, J. S.; Hart, S. R. *Calibration curves for thermistors* (1968); [ChocadeiraF1800](https://github.com/JV-ANUBIS/ChocadeiraF1800), referência mecânica consultada.

---

<p align="center"><sub>UFERSA · Instrumentação · 2026</sub></p>

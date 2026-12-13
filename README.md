<h1 align="center">Chocadeira Automatizada com ESP32</h1>

<p align="center"><b>Sistemas Embarcados · Instrumentação · Automação e Controle</b></p>
<p align="center">Projeto acadêmico de Instrumentação — UFERSA, 2026</p>

<p align="center">
  <img src="https://capsule-render.vercel.app/api?type=rect&color=0:7952A3,100:C4A8E8&height=3" width="100%" alt="Divisor"/>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/ESP32-000000?style=flat-square&amp;logo=espressif&amp;logoColor=white" alt="ESP32"/>
  <img src="https://img.shields.io/badge/C%2B%2B-00599C?style=flat-square&amp;logo=cplusplus&amp;logoColor=white" alt="C++"/>
  <img src="https://img.shields.io/badge/Arduino-00979D?style=flat-square&amp;logo=arduino&amp;logoColor=white" alt="Arduino"/>
  <img src="https://img.shields.io/badge/Firmware-V5.0-7952A3?style=flat-square" alt="Firmware V5.0"/>
</p>

## Sobre o projeto

Sistema embarcado para monitoramento térmico e automação de uma chocadeira, desenvolvido com ESP32. A solução integra aquisição e tratamento de sinais, controle de temperatura por histerese, interface local e acionamento temporizado de dispositivos eletromecânicos.

A equipe atuou na **instrumentação, programação embarcada, integração eletromecânica e testes**, aproveitando o gabinete de madeira e a bandeja de roletes já existentes.

<table align="center">
  <thead>
    <tr>
      <th>Funcionalidade</th>
      <th>Implementação</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td>Controle térmico</td>
      <td>Sensor NTC, aquisição analógica e controle ON/OFF</td>
    </tr>
    <tr>
      <td>Rolagem automatizada</td>
      <td>Acionamento temporizado de motor síncrono</td>
    </tr>
    <tr>
      <td>Circulação de ar</td>
      <td>Ventilação contínua</td>
    </tr>
    <tr>
      <td>Ovoscopia</td>
      <td>Comando local e desligamento temporizado</td>
    </tr>
    <tr>
      <td>Interface</td>
      <td>OLED, botões e armazenamento da referência</td>
    </tr>
  </tbody>
</table>

## Arquitetura do sistema

<p align="center">
  <img src="assets/arquitetura_sistema.png" width="760" alt="Diagrama funcional das entradas, ESP32, interface e atuadores"/>
</p>
<p align="center"><sub>Arquitetura funcional do sistema; não representa ligações elétricas de potência.</sub></p>

O ESP32 recebe o sinal do sensor NTC e os comandos dos botões, processa a temperatura e controla os quatro canais utilizados do módulo de relés. O OLED apresenta as informações de operação em tempo real.

## Protótipo

<p align="center">
  <img src="assets/galeria_prototipo.png" width="760" alt="Registros do protótipo: vista interna da chocadeira, interface ESP32 com OLED e mecanismo de rolagem."/>
</p>

<p align="center">
  <img src="assets/simulacao_mecanismo_rolagem_revisada.gif" width="760" alt="Animação 3D do mecanismo de rolagem"/>
</p>
<p align="center"><sub>Animação ilustrativa baseada na montagem e no movimento observado (sem escala).</sub></p>

A rotação do motor é convertida em deslocamento alternado por meio do pino, da chapa rasgada e da haste ligada à bandeja. A animação ilustra a alternância de sentido relatada pela equipe, com 12 s por sentido. O firmware apenas temporiza a energização do motor; não controla seu sentido de rotação.

## Desenvolvimento e implementação

### Instrumentação e lógica de controle

A temperatura é estimada pela equação de Steinhart–Hart, a partir da resistência de um termistor NTC de 10 kΩ. O firmware calcula a média de 32 amostras do ADC e atualiza a leitura a cada 500 ms.

O controle opera em malha fechada, por histerese: com a referência inicial de 37,5 °C, o aquecimento liga a 37,3 °C ou abaixo e desliga a 37,5 °C ou acima. Entre esses limites, mantém-se o estado anterior.

<table align="center">
  <thead>
    <tr>
      <th>Parâmetro</th>
      <th>Valor no firmware V5.0</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td>Referência inicial</td>
      <td align="right">37,5 °C</td>
    </tr>
    <tr>
      <td>Histerese</td>
      <td align="right">0,2 °C</td>
    </tr>
    <tr>
      <td>Intervalo com motor desligado</td>
      <td align="right">60 s</td>
    </tr>
    <tr>
      <td>Tempo de acionamento do motor</td>
      <td align="right">12 s</td>
    </tr>
    <tr>
      <td>Tempo máximo da ovoscopia</td>
      <td align="right">60 s</td>
    </tr>
  </tbody>
</table>

Os tempos de rolagem foram configurados para a demonstração acadêmica, não para um ciclo completo de incubação.

### Hardware e firmware

<table align="center">
  <thead>
    <tr>
      <th>Componente</th>
      <th>Aplicação</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td>ESP32 DevKit V1</td>
      <td>Processamento e controle</td>
    </tr>
    <tr>
      <td>NTC de 10 kΩ e divisor resistivo</td>
      <td>Medição de temperatura</td>
    </tr>
    <tr>
      <td>OLED SSD1306 (128 × 64, I²C)</td>
      <td>Interface de monitoramento</td>
    </tr>
    <tr>
      <td>Botões</td>
      <td>Ajuste e confirmação da referência</td>
    </tr>
    <tr>
      <td>Módulo de relés SONGLE (4 canais)</td>
      <td>Acionamento das cargas</td>
    </tr>
    <tr>
      <td>Duas lâmpadas de 42 W / 220 V</td>
      <td>Aquecimento</td>
    </tr>
    <tr>
      <td>Cooler nominal de 12 V</td>
      <td>Circulação de ar, testado a 5 V</td>
    </tr>
    <tr>
      <td>Motor síncrono de micro-ondas / 220 V</td>
      <td>Rolagem automatizada</td>
    </tr>
    <tr>
      <td>Lâmpada de ovoscopia</td>
      <td>Observação dos ovos</td>
    </tr>
  </tbody>
</table>

O firmware foi desenvolvido em C++ no Arduino IDE, utilizando Wire, Adafruit GFX, Adafruit SSD1306 e Preferences. Implementa temporização não bloqueante com `millis()`, armazenamento da referência em NVS, ovoscopia temporizada, alarme visual e tratamento de falhas do sensor.

[Consultar o código-fonte do firmware V5.0](firmware/Chocadeira_ESP32/Chocadeira_ESP32.ino).

### Interface local — OLED e botões

O OLED exibe a temperatura estimada, a referência selecionada e os estados do aquecimento (L), ventilação (F), motor (M) e ovoscopia (OVO).

<table align="center">
  <thead>
    <tr>
      <th>Botão</th>
      <th>GPIO</th>
      <th>Função</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td align="center">B2</td>
      <td align="center">4</td>
      <td>Aumentar a referência em 0,1 °C</td>
    </tr>
    <tr>
      <td align="center">B3</td>
      <td align="center">16</td>
      <td>Diminuir a referência em 0,1 °C</td>
    </tr>
    <tr>
      <td align="center">B4</td>
      <td align="center">17</td>
      <td>Toque curto: confirmar e armazenar o ajuste, se disponível</td>
    </tr>
    <tr>
      <td align="center">B4</td>
      <td align="center">17</td>
      <td>Toque de 2 s: alternar a ovoscopia</td>
    </tr>
  </tbody>
</table>

A referência é ajustável entre 37,4 e 37,7 °C. O firmware adota debounce de 40 ms e entradas com pull-up interno.

### Integração elétrica e pinagem

<table align="center">
  <thead>
    <tr>
      <th>GPIO</th>
      <th>Periférico</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td align="center">34</td>
      <td>NTC — entrada analógica</td>
    </tr>
    <tr>
      <td align="center">21 / 22</td>
      <td>OLED — SDA / SCL</td>
    </tr>
    <tr>
      <td align="center">25</td>
      <td>IN1 — aquecimento</td>
    </tr>
    <tr>
      <td align="center">27</td>
      <td>IN2 — circulação de ar</td>
    </tr>
    <tr>
      <td align="center">33</td>
      <td>IN3 — motor de rolagem</td>
    </tr>
    <tr>
      <td align="center">23</td>
      <td>IN4 — ovoscopia</td>
    </tr>
  </tbody>
</table>

Os relés são comandados em nível baixo (LOW). Em caso de falha detectada no NTC, o firmware comanda o desligamento do aquecimento, motor e ovoscopia, mantendo a ventilação ligada. A pinagem acima corresponde ao firmware V5.0 e não constitui um esquema de potência.

Nos registros do protótipo, a alimentação das bobinas dos relés era separada da alimentação lógica, com referência GND comum. A documentação descreve os sinais de controle, não as conexões de potência.

## Resultados e limitações

Os testes funcionais realizados durante o desenvolvimento acadêmico verificaram os seguintes subsistemas:

<table align="center">
  <thead>
    <tr>
      <th>Subsistema</th>
      <th>Resultado registrado</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td>Sensor NTC</td>
      <td>Redução da resistência com o aquecimento, observada com multímetro</td>
    </tr>
    <tr>
      <td>Interface local</td>
      <td>Display OLED e botões testados</td>
    </tr>
    <tr>
      <td>Relés</td>
      <td>Quatro canais acionados e verificados por continuidade COM–NO</td>
    </tr>
    <tr>
      <td>Aquecimento e ventilação</td>
      <td>Lâmpadas acionadas e cooler operando a 5 V durante os testes</td>
    </tr>
    <tr>
      <td>Rolagem e ovoscopia</td>
      <td>Funcionamento dos atuadores relatado pela equipe</td>
    </tr>
  </tbody>
</table>

### Estudo experimental e calibração do NTC

Previamente ao desenvolvimento da chocadeira, foi realizado um estudo do termistor NTC de 10 kΩ, contemplando a caracterização experimental do sensor, sua calibração e o ajuste do modelo matemático que relaciona resistência e temperatura.

<table align="center">
  <thead>
    <tr>
      <th>Parâmetro</th>
      <th>Resultado</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td>Faixa de calibração</td>
      <td align="right">0,6 a 51 °C</td>
    </tr>
    <tr>
      <td>Patamares de temperatura</td>
      <td align="right">15</td>
    </tr>
    <tr>
      <td>Número de leituras</td>
      <td align="right">50</td>
    </tr>
    <tr>
      <td>Erro RMS de ajuste</td>
      <td align="right">0,18 °C</td>
    </tr>
    <tr>
      <td>Erro máximo</td>
      <td align="right">0,59 °C</td>
    </tr>
  </tbody>
</table>

*Os resultados referem-se à caracterização e à calibração do NTC, não à precisão térmica do sistema completo.*

**Limitações:** o protótipo foi submetido a testes funcionais, sem validação de um ciclo completo de incubação, da uniformidade térmica ou da taxa de eclosão. O sistema não contempla o monitoramento da umidade.

> **Segurança:** protótipo acadêmico com cargas de 220 V, sem proteção térmica independente ou fusível/disjuntor dedicado e sem validação para operação autônoma. O tratamento de falhas do firmware não substitui proteções independentes de hardware.

## Autoria

Projeto desenvolvido em grupo na Universidade Federal Rural do Semi-Árido (UFERSA), Campus Pau dos Ferros, na disciplina de Instrumentação.

* [Stheffany da Câmara Guilhermino](https://github.com/cstherg)
* [Pablo Geraldo Linhares do Nascimento Leite](https://github.com/pablonascimento1)
* [Carlos Henrique de Queiroz](https://github.com/CarlossQueiroz)

**Docente:** Prof. Dr. Francisco Carlos Gurgel da Silva Segundo.

**Referências:** Steinhart, J. S.; Hart, S. R. *Calibration curves for thermistors* (1968); [ChocadeiraF1800](https://github.com/JV-ANUBIS/ChocadeiraF1800), referência mecânica consultada.

---

<p align="center"><sub>UFERSA · Instrumentação · 2026</sub></p>


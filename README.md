<h1 align="center">Chocadeira Automatizada com ESP32</h1>

<p align="center">
  <b>Sistemas Embarcados · Instrumentação · Automação e Controle</b>
</p>

<p align="center">Projeto acadêmico de Instrumentação — UFERSA, 2026</p>

<p align="center">
  <img src="https://capsule-render.vercel.app/api?type=rect\\\&amp;color=0:7952A3,100:C4A8E8\\\&amp;height=3" width="100%" alt="Divisor"/>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/ESP32-000000?style=flat-square\\\&amp;logo=espressif\\\&amp;logoColor=white" alt="ESP32"/>
  <img src="https://img.shields.io/badge/C%2B%2B-00599C?style=flat-square\\\&amp;logo=cplusplus\\\&amp;logoColor=white" alt="C++"/>
  <img src="https://img.shields.io/badge/Arduino-00979D?style=flat-square\\\&amp;logo=arduino\\\&amp;logoColor=white" alt="Arduino"/>
  <img src="https://img.shields.io/badge/Firmware-V5.0-7952A3?style=flat-square" alt="Firmware V5.0"/>
</p>

<p align="center">
  <img src="./assets/chocadeira\\\_interior.jpg" width="720" alt="Protótipo da chocadeira com aquecimento e bandeja de roletes"/>
</p>

## Sobre o projeto

Sistema embarcado desenvolvido para automatizar o controle térmico e a rolagem de ovos em uma chocadeira, integrando aquisição de sinais, processamento e acionamento de dispositivos por meio do ESP32.

A equipe foi responsável pela **instrumentação, programação embarcada, integração eletromecânica e testes**. O gabinete de madeira e a bandeja de roletes foram recebidos prontos e reaproveitados no desenvolvimento.

## Arquitetura do sistema

<p align="center">
  <img src="./assets/arquitetura\\\_sistema.svg" width="100%" alt="Diagrama funcional dos sensores, ESP32, interface e atuadores"/>
  <br><sub>Arquitetura funcional — não representa ligações elétricas de potência.</sub>
</p>

O ESP32 processa a temperatura medida pelo NTC e comanda o aquecimento, a circulação de ar, o motor de rolagem e a ovoscopia por quatro canais de um módulo de relés. O display OLED permite acompanhar a temperatura e os estados do sistema, enquanto os botões permitem ajustar e confirmar a referência.

## Desenvolvimento e implementação

### Instrumentação e controle térmico

A temperatura é estimada pela equação de Steinhart–Hart a partir da resistência de um termistor NTC de 10 kΩ. O firmware realiza a média de 32 amostras do ADC e atualiza a leitura a cada 500 ms.

O controle opera em malha fechada com estratégia ON/OFF por histerese: para a referência inicial de 37,5 °C, o aquecimento liga a 37,3 °C ou abaixo e desliga a 37,5 °C ou acima. Entre esses limites, o estado anterior é mantido. A circulação de ar permanece acionada.

<table align="center">
  <tr>
    <td align="center" width="300"><h2>37,5 °C</h2><b>Setpoint inicial</b></td>
    <td align="center" width="300"><h2>0,2 °C</h2><b>Histerese</b></td>
  </tr>
  <tr>
    <td align="center"><h2>60 s</h2><b>Repouso entre rolagens</b></td>
    <td align="center"><h2>12 s</h2><b>Acionamento do motor</b></td>
  </tr>
</table>

<p align="center"><sub>Parâmetros do firmware de demonstração, não métricas experimentais.</sub></p>

### Hardware e firmware

|Componente|Função|
|-|-|
|ESP32 DevKit V1|Processamento e controle|
|NTC de 10 kΩ + divisor resistivo|Medição de temperatura|
|OLED SSD1306 e botões|Interface local|
|Módulo de relés de 8 canais|Acionamento de quatro cargas|
|Lâmpadas e cooler|Aquecimento e circulação de ar|
|Motor síncrono e roletes|Movimentação dos ovos|

Além do controle térmico, o firmware implementa rolagem temporizada com `millis()`, armazenamento da referência em memória NVS, ovoscopia com desligamento após 60 s, alarme visual e tratamento de falhas do sensor.

Desenvolvido em C++ no Arduino IDE, com as bibliotecas Wire, Adafruit GFX, Adafruit SSD1306 e Preferences.

## Protótipo

<table align="center">
  <tr>
    <th>Interface OLED</th>
    <th>Mecanismo de rolagem</th>
  </tr>
  <tr>
    <td align="center" valign="top"><img src="./assets/interface\\\_esp32\\\_oled.jpg" width="270" alt="ESP32 e OLED em operação"/></td>
    <td align="center" valign="top"><img src="./assets/mecanismo\\\_rolagem.jpg" width="204" alt="Motor integrado ao conjunto de roletes"/></td>
  </tr>
  <tr>
    <td align="center"><sub>Leitura de temperatura e estados de controle.</sub></td>
    <td align="center"><sub>Integração do motor ao mecanismo existente.</sub></td>
  </tr>
</table>

<p align="center">
  <img src="./assets/chocadeira\\\_fechada.jpg" width="560" alt="Vista externa da chocadeira fechada"/>
  <br><sub>Vista externa do protótipo.</sub>
</p>

\### Simulação do mecanismo de rolagem



<p align="center">

&#x20; <img src="./assets/simulacao\_mecanismo\_rolagem\_revisada.gif"

&#x20;      width="850" alt="Simulação 3D do mecanismo de rolagem"/>

</p>



<p align="center">

&#x20; <sub>Representação cinemática do sistema de rolagem automatizada.</sub>

</p>

## Resultados e limitações

Os testes acadêmicos incluíram a resposta do NTC ao aquecimento, a interface OLED, os quatro canais de relés e verificações funcionais dos atuadores.

Na caracterização anterior do termistor, o ajuste de Steinhart–Hart apresentou erro RMS de 0,18 °C e erro máximo de 0,59 °C em relação à referência, entre 0,6 e 51 °C. Esses valores descrevem o ajuste do sensor, não a exatidão da chocadeira montada.

O protótipo foi apresentado com temporização de rolagem acelerada, sem validação de um ciclo completo de incubação. Não houve monitoramento de umidade, confirmação de posição dos ovos ou avaliação de eclosão. O cooler nominal de 12 V operou a 5 V durante a prototipagem.

> \\\*\\\*Segurança:\\\*\\\* protótipo acadêmico com cargas de 220 V, sem validação elétrica ou térmica para operação autônoma. A montagem apresentada não tinha proteção térmica independente nem fusível/disjuntor dedicado. As rotinas de falha do firmware não substituem proteções de hardware.

## Estrutura do repositório

|Arquivo ou diretório|Conteúdo|
|-|-|
|[firmware/](./firmware/Chocadeira_ESP32/Chocadeira_ESP32.ino)|Firmware V5.0, com comentários revisados|
|[hardware/](./hardware/componentes_e_pinagem.md)|Componentes, pinagem e modelo do NTC|
|[testes/](./testes/resultados.md)|Evidências de funcionamento e limitações|
|[assets/](./assets/)|Fotografias e diagrama do sistema|

Referência matemática: Steinhart, J. S.; Hart, S. R. *Calibration curves for thermistors* (1968). Referência mecânica consultada: [ChocadeiraF1800](https://github.com/JV-ANUBIS/ChocadeiraF1800).

## Autoria

Projeto desenvolvido em grupo na Universidade Federal Rural do Semi-Árido (UFERSA), Campus Pau dos Ferros, na disciplina de Instrumentação.

\- \[Stheffany da Câmara Guilhermino](https://github.com/cstherg)

\- \[Pablo Geraldo Linhares do Nascimento Leite](https://github.com/pablonascimento1)

\- \[Carlos Henrique de Queiroz](https://github.com/CarlossQueiroz)

**Docente:** Prof. Dr. Francisco Carlos Gurgel da Silva Segundo.

\---

<p align="center">
  <sub>UFERSA · Instrumentação · 2026</sub>
</p>


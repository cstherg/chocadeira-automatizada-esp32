# Chocadeira automatizada com ESP32

![Protótipo da chocadeira com a bandeja de roletes e o sistema de aquecimento](assets/chocadeira_interior.jpg)

Protótipo acadêmico de automação e instrumentação desenvolvido em equipe na disciplina de Instrumentação da UFERSA — Campus Pau dos Ferros, em 2026.

O projeto integra um ESP32, um sensor de temperatura NTC, um display OLED e um módulo de relés para automatizar o aquecimento, a circulação de ar, a rolagem dos ovos e a ovoscopia.

## Escopo e autoria

A caixa de madeira e a estrutura interna de roletes (canos) foram recebidas prontas e reaproveitadas. O trabalho da equipe concentrou-se na instrumentação, no desenvolvimento e na configuração do firmware, na integração dos atuadores e dos circuitos de controle, na montagem da automação e nos testes do protótipo.

O desenvolvimento foi colaborativo, sem atribuição exclusiva de subsistemas a integrantes.

- Stheffany da Câmara Guilhermino
- Pablo Geraldo Linhares do Nascimento Leite
- Carlos Henrique de Queiroz

**Docente:** Prof. Dr. Francisco Carlos Gurgel da Silva Segundo.

Os perfis GitHub dos integrantes serão vinculados após confirmação dos respectivos nomes de usuário.

## Funcionalidades

- Medição da temperatura com NTC de 10 kΩ e equação de Steinhart–Hart.
- Controle de aquecimento ON/OFF com histerese.
- Circulação contínua de ar.
- Rolagem temporizada da bandeja por motor.
- Ovoscopia acionada por botão, com desligamento automático.
- Interface local por OLED e botões com gravação do setpoint em memória não volátil.
- Alarme visual de temperatura elevada e tratamento de falha do sensor.

## Arquitetura funcional

```mermaid
flowchart TD
    N["NTC e divisor resistivo"] --> E["ESP32"]
    B["Botões"] --> E
    E --> O["OLED"]
    E --> R["Módulo de relés"]
    R --> A["Aquecimento"]
    R --> C["Cooler"]
    R --> M["Motor de rolagem"]
    R --> V["Ovoscopia"]
    A -. Temperatura .-> N
```

A arquitetura acima representa a lógica funcional, não um diagrama de ligação de potência.

## Instrumentação e controle

O firmware estima a resistência do termistor a partir da tensão do divisor e calcula a temperatura pela equação de Steinhart–Hart. O ADC do ESP32 é configurado para 12 bits e atenuação de 11 dB; a tensão é obtida por `analogReadMilliVolts()`. A leitura é atualizada a cada 500 ms, a partir da média de 32 amostras, e a temperatura resultante é arredondada a 0,1 °C. Essa resolução não representa uma garantia de exatidão.

Os detalhes do sensoriamento e os coeficientes utilizados estão documentados em [Componentes e pinagem lógica](hardware/componentes_e_pinagem.md).

| Parâmetro do firmware V5.0 | Valor |
| --- | --- |
| Setpoint inicial | 37,5 °C |
| Faixa configurável | 37,4–37,7 °C |
| Passo de ajuste | 0,1 °C |
| Histerese | 0,2 °C |
| Circulação de ar | Comando contínuo |
| Repouso entre rolagens | 60 s |
| Acionamento do motor | 12 s |
| Tempo máximo da ovoscopia | 60 s |
| Alarme visual | 37,8 °C ou mais por 5 s consecutivos |

O aquecimento é habilitado quando a temperatura calculada atinge ou cai abaixo de 37,3 °C para o setpoint de 37,5 °C, e desabilitado ao atingir ou superar o setpoint. Entre os limites, o estado anterior é mantido.

A estratégia empregada é ON/OFF por realimentação de temperatura, sem PID.

### Caracterização do NTC

Segundo a documentação acadêmica da equipe, a caracterização experimental que fundamentou os coeficientes de Steinhart–Hart abrangeu 0,6 °C a 51 °C, em 15 patamares e 50 leituras, com erro RMS do ajuste de 0,18 °C e erro máximo de 0,59 °C **em relação ao instrumento de referência**. Esses números são do ajuste do modelo em uma prática anterior de instrumentação, não da exatidão da chocadeira montada.

### Interface e supervisão

Os botões de aumento e diminuição ajustam a temperatura em incrementos de 0,1 °C. Um toque curto no botão B4 confirma o ajuste e tenta armazená-lo na memória NVS; um toque de aproximadamente 2 s alterna a ovoscopia. O OLED indica a temperatura estimada, o setpoint, os comandos de saída e as mensagens de supervisão. Os estados exibidos não constituem confirmação física do acionamento dos componentes.

<img src="assets/interface_esp32_oled.jpg" alt="ESP32 e OLED em funcionamento durante o aquecimento" width="420">

*Registro da etapa de aquecimento: temperatura estimada de 28,8 °C e setpoint de 37,4 °C. A imagem demonstra a interface em funcionamento, não um ensaio de estabilidade térmica.*

## Montagem do protótipo

| Gabinete reaproveitado | Mecanismo de rolagem |
| --- | --- |
| ![Vista externa](assets/chocadeira_fechada.jpg) | ![Motor e acionamento mecânico](assets/mecanismo_rolagem.jpg) |

## Firmware e documentação

- [Firmware original da apresentação (V5.0, 12 s)](firmware/Chocadeira_ESP32/Chocadeira_ESP32.ino)
- [Componentes e pinagem lógica](hardware/componentes_e_pinagem.md)
- [Registros e limitações dos testes](testes/resultados.md)

O código foi desenvolvido em C++ no ambiente Arduino para ESP32 clássico (DevKit V1). Utiliza Arduino, Wire, Adafruit_GFX, Adafruit_SSD1306, Preferences, math e driver/gpio. O monitor serial opera a 115200 baud. O endereço I²C do OLED é 0x3C.

O arquivo foi preservado sem alterações de conteúdo; somente o nome e a pasta foram padronizados para o Arduino IDE. As versões das dependências não foram registradas nesta documentação preliminar.

## Limitações e segurança

Este é um protótipo acadêmico, não um equipamento comercial validado.

- Não há sensor de umidade nem confirmação de posição da bandeja.
- O relé de rolagem comanda a energização do motor, não controla sua direção.
- A temporização rápida foi utilizada para demonstração, sem validação de um ciclo completo de incubação.
- O cooler de 12 V foi relatado como alimentado a 5 V durante a prototipagem.
- Não há resultados quantitativos disponíveis de estabilidade térmica, incerteza de medição ou taxa de eclosão.
- O protótipo apresentado inclui cargas de 220 V e, conforme confirmação da equipe, não possui fusível/disjuntor dedicado nem termostato de segurança independente do ESP32. As fotografias e a documentação deste repositório são registros acadêmicos, não instruções de montagem ou autorização de uso. O equipamento não foi validado quanto à segurança elétrica ou térmica e não é destinado à operação autônoma.

Em caso de falha do NTC, o firmware comanda o desligamento do aquecimento, do motor e da ovoscopia, mantendo o cooler ligado. Essa lógica não substitui proteções independentes.

## Referências

- Documentação acadêmica da equipe: Manual Descritivo do Projeto (rev. 01) e Manual de Utilização (rev. 09), UFERSA, 2026. Os documentos completos são mantidos no acervo acadêmico; as informações técnicas pertinentes foram consolidadas neste repositório.
- Steinhart, J. S.; Hart, S. R. *Calibration curves for thermistors*, Deep Sea Research and Oceanographic Abstracts, 1968.


[ChocadeiraF1800](https://github.com/JV-ANUBIS/ChocadeiraF1800) — referência de projeto mecânico consultada durante o desenvolvimento. A estrutura recebida pronta e o mecanismo de roletes reaproveitado não são apresentados como criações originais da equipe.

---

Projeto acadêmico de Instrumentação — UFERSA, 2026.

# Componentes e pinagem lógica

Registro técnico baseado no firmware V5.0 confirmado pela equipe, no histórico de desenvolvimento e na documentação acadêmica da equipe. Não é um esquema elétrico completo de potência.

## Componentes

| Componente | Descrição |
| --- | --- |
| ESP32 | DevKit V1, ESP32 clássico |
| Termistor | NTC nominal de 10 kΩ |
| Resistor | 10 kΩ, divisor de tensão |
| OLED | SSD1306, 128 × 64, I²C |
| Módulo de relés | SONGLE SRD-05VDC-SL-C, 8 canais, bobinas de 5 V; 4 canais utilizados |
| Fonte | Adaptador de saída 5 V / 2 A (segundo rótulo) |
| Aquecimento | 2 lâmpadas de 42 W / 220 V |
| Ventilação | Cooler nominal de 12 V; funcionamento a 5 V relatado no protótipo |
| Rolagem | Motor síncrono de micro-ondas 220 V |
| Ovoscopia | Lâmpada comandada separadamente |
| Interface | 3 botões |
| Estrutura | Gabinete de madeira e conjunto de roletes recebidos prontos |

## Mapeamento de sinais de controle

| GPIO | Destino / função |
| --- | --- |
| 34 | Nó central do divisor do NTC |
| 21 | OLED SDA |
| 22 | OLED SCL |
| 25 | IN1 — aquecimento |
| 27 | IN2 — circulação |
| 33 | IN3 — rolagem |
| 23 | IN4 — ovoscopia |
| 4 | Botão aumentar |
| 16 | Botão diminuir |
| 17 | Botão confirmar / ovoscopia |

O firmware utiliza relés ativos em LOW e entradas dos botões com pull-up interno. A pinagem GPIO23 da ovoscopia substituiu a GPIO26 das versões anteriores.

O histórico de testes registra alimentação de bobinas separada da lógica, remoção do jumper VCC–JD-VCC e referência GND comum na eletrônica. O registro não constitui auditoria elétrica da montagem. A compatibilidade elétrica da montagem final depende de verificação física.

## Modelo do sensor NTC

O divisor de tensão usa 3,3 V, resistor fixo de 10 kΩ e termistor NTC de 10 kΩ nominal. A tensão medida corresponde ao nó entre os resistores, com o NTC referenciado ao GND.

A resistência estimada pelo firmware é:

$$R_{NTC}=R_{fixo}\frac{V_{med}}{V_{CC}-V_{med}}$$

A conversão de resistência em temperatura emprega a equação de Steinhart–Hart (resistência em ohms e logaritmo natural):

$$T_{K}=\frac{1}{A+B\ln(R_{NTC})+C[\ln(R_{NTC})]^3}$$

$$T_{°C}=T_K-273,15$$

| Coeficiente | Valor |
| --- | --- |
| A | 1,0966 × 10⁻³ |
| B | 2,2482 × 10⁻⁴ |
| C | 2,4063 × 10⁻⁷ |

Leituras de tensão ≤ 0,05 V ou ≥ 3,0 V, resultados inválidos e temperaturas calculadas fora de 0 a 80 °C são tratados como falha do NTC.

## Limitações da integração

A documentação não especifica a conexão das cargas à rede elétrica. A equipe confirmou que a montagem apresentada não tinha fusível/disjuntor dedicado nem proteção térmica independente do ESP32. Não se trata de uma montagem validada para operação autônoma.

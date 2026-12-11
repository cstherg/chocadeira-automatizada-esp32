#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>
#include <math.h>
#include <driver/gpio.h>

// Chocadeira ESP32 — firmware V5.0
// Validar interface 3,3 V, estado OFF no reset e proteção térmica independente. Testar sem 220 V.

// Display oled

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1
);

bool oledOK = false;

// Pinagem

const int PIN_NTC = 34;

// Botoes
const int BOTAO_AUMENTAR = 4;
const int BOTAO_DIMINUIR = 16;
const int BOTAO_OK = 17;

// Reles
const int RELE_AQUECIMENTO = 25;
const int RELE_COOLER = 27;
const int RELE_MOTOR = 33;
const int RELE_OVOSCOPIA = 23;

// Reles ativos em nivel baixo
const int RELE_LIGADO = LOW;
const int RELE_DESLIGADO = HIGH;

// Sensor ntc

const float R_FIXO = 10000.0;
const float VCC = 3.3;

// Coeficientes de Steinhart-Hart
const float A = 1.0966e-3;
const float B = 2.2482e-4;
const float C = 2.4063e-7;

float temperatura = 0;
float resistencia = 0;
float tensao = 0;

bool sensorOK = false;

// Controle de temperatura

// Temperaturas em décimos de grau Celsius.
const int TEMP_PADRAO = 375;
const int TEMP_MIN = 374;
const int TEMP_MAX = 377;
const int HISTERESE = 2;

int tempAtual = 0;
int setpoint = TEMP_PADRAO;
int setpointSalvo = TEMP_PADRAO;

bool aquecimento = false;
bool cooler = false;

// Rolagem automatica

// Temporização de demonstração; o relé não controla o sentido do motor.
// Validar curso, frequência e proteções; desabilitar a rolagem a partir do dia 18.
const bool ROLAGEM_HABILITADA = true;
const unsigned long INTERVALO_ROLAGEM = 60000UL;
const unsigned long TEMPO_ROLAGEM = 12000UL;

bool motorLigado = false;

unsigned long ultimaRolagem = 0;
unsigned long inicioMotor = 0;

// Ovoscopia

const unsigned long TEMPO_BOTAO_LONGO = 2000UL;
const unsigned long TEMPO_OVOSCOPIA = 60000UL;

bool ovoscopiaLigada = false;

unsigned long inicioOvoscopia = 0;

// Controle do botao B4
bool b4Anterior = HIGH;
bool b4Estavel = HIGH;
bool b4AcaoLonga = false;

unsigned long instanteB4 = 0;
unsigned long inicioB4 = 0;

// Alarme visual

// Limite absoluto de temperatura: 37,8 C, em decimos de grau.
const int LIMITE_ALARME_ALTO = 378;

// Confirmacao durante 5 segundos
const unsigned long TEMPO_ALARME_ALTO = 5000UL;

bool temperaturaAltaDetectada = false;
bool alarmeTemperaturaAlta = false;

unsigned long inicioTemperaturaAlta = 0;

// Temporizacao geral

unsigned long ultimaLeitura = 0;
unsigned long ultimaTela = 0;

// Memoria interna

Preferences memoria;
bool memoriaOK = false;

// Estrutura dos botoes

struct Botao {
  int pino;
  bool anterior;
  bool estavel;
  unsigned long instante;
};

Botao aumentar = {
  BOTAO_AUMENTAR, HIGH, HIGH, 0
};

Botao diminuir = {
  BOTAO_DIMINUIR, HIGH, HIGH, 0
};

bool pressionado(Botao &b);

bool pressionado(Botao &b) {
  bool leitura = digitalRead(b.pino);

  if (leitura != b.anterior) {
    b.instante = millis();
    b.anterior = leitura;
  }

  if (millis() - b.instante >= 40) {
    if (leitura != b.estavel) {
      b.estavel = leitura;

      if (b.estavel == LOW) {
        return true;
      }
    }
  }

  return false;
}

void salvarTemperatura() {
  if (setpoint != setpointSalvo) {
    // Aplica a temperatura confirmada, mesmo se a NVS falhar.
    setpointSalvo = setpoint;

    if (!memoriaOK || memoria.putInt("temp_v5", setpoint) != sizeof(int32_t)) {
      Serial.println("AVISO: ajuste aplicado, mas nao persistido na memoria");
      return;
    }
  }

  Serial.print("Temperatura salva: ");
  Serial.println(setpointSalvo / 10.0, 1);
}

void desligarOvoscopia() {
  ovoscopiaLigada = false;

  gpio_set_level((gpio_num_t)RELE_OVOSCOPIA,
    RELE_DESLIGADO
  );

  Serial.println("OVOSCOPIA: OFF");
}

void alternarOvoscopia() {
  if (!sensorOK) {
    Serial.println(
      "OVOSCOPIA BLOQUEADA: FALHA NTC"
    );

    return;
  }

  if (ovoscopiaLigada) {
    desligarOvoscopia();
  } else {
    ovoscopiaLigada = true;

    inicioOvoscopia = millis();

    gpio_set_level((gpio_num_t)RELE_OVOSCOPIA,
      RELE_LIGADO
    );

    Serial.println("OVOSCOPIA: ON");
    Serial.println("TEMPO MAXIMO: 60 s");
  }
}

void controlarBotaoB4() {
  unsigned long agora = millis();

  bool leitura = digitalRead(BOTAO_OK);

  if (leitura != b4Anterior) {
    instanteB4 = agora;

    b4Anterior = leitura;
  }

  if (agora - instanteB4 >= 40) {
    if (leitura != b4Estavel) {
      b4Estavel = leitura;

      if (b4Estavel == LOW) {
        inicioB4 = agora;

        b4AcaoLonga = false;
      } else {
        if (!b4AcaoLonga) {
          if (agora - inicioB4 <
              TEMPO_BOTAO_LONGO) {
            salvarTemperatura();
          } else {
            alternarOvoscopia();
          }
        }
      }
    }
  }

  if (b4Estavel == LOW &&
      leitura == LOW &&
      !b4AcaoLonga) {
    if (agora - inicioB4 >=
        TEMPO_BOTAO_LONGO) {
      b4AcaoLonga = true;

      alternarOvoscopia();
    }
  }
}

void lerBotoes() {
  if (pressionado(aumentar)) {
    if (setpoint < TEMP_MAX) {
      setpoint++;
    }
  }

  if (pressionado(diminuir)) {
    if (setpoint > TEMP_MIN) {
      setpoint--;
    }
  }

  controlarBotaoB4();
}

void lerNTC() {
  float soma = 0;

  // Media de 32 medicoes
  for (int i = 0; i < 32; i++) {
    soma += analogReadMilliVolts(PIN_NTC);
  }

  tensao = soma / 32000.0;

  // Verificacao de falha
  if (tensao <= 0.05 || tensao >= 3.0) {
    sensorOK = false;

    Serial.println("ERRO: verificar NTC");

    return;
  }

  // Calculo da resistencia do NTC
  resistencia = R_FIXO * tensao /
                (VCC - tensao);

  if (!isfinite(resistencia) ||
      resistencia <= 0) {
    sensorOK = false;

    Serial.println("ERRO: resistencia invalida");

    return;
  }

  // Equacao de Steinhart-Hart
  float lnR = log(resistencia);

  float temperaturaKelvin = 1.0 / (
    A +
    B * lnR +
    C * lnR * lnR * lnR
  );

  temperatura = temperaturaKelvin - 273.15;

  sensorOK = isfinite(temperatura);

  if (temperatura < 0 || temperatura > 80) {
    sensorOK = false;
  }

  if (sensorOK) {
    tempAtual = round(temperatura * 10.0);
  }
}

void atualizarSaidas() {
  // Cooler independente do aquecimento
  gpio_set_level((gpio_num_t)RELE_COOLER,
    cooler ? RELE_LIGADO : RELE_DESLIGADO
  );

  // Aquecimento independente do cooler
  gpio_set_level((gpio_num_t)RELE_AQUECIMENTO,
    aquecimento ? RELE_LIGADO : RELE_DESLIGADO
  );
}

void controlarTemperatura() {
  int desejada = setpointSalvo;

  // Circulacao continua do ar
  cooler = true;

  // Em caso de falha, desliga o aquecimento
  if (!sensorOK) {
    aquecimento = false;

    atualizarSaidas();

    return;
  }

  // Liga o aquecimento abaixo do limite
  if (tempAtual <= desejada - HISTERESE) {
    aquecimento = true;
  }

  // Desliga ao atingir a temperatura desejada
  else if (tempAtual >= desejada) {
    aquecimento = false;
  }

  // Mantém o estado anterior dentro da histerese.

  atualizarSaidas();
}

void controlarRolagem() {
  unsigned long agora = millis();

  // Bloqueio da rolagem ajustavel (por exemplo, apos o dia 18).
  if (!ROLAGEM_HABILITADA) {
    motorLigado = false;
    gpio_set_level((gpio_num_t)RELE_MOTOR, RELE_DESLIGADO);
    ultimaRolagem = agora;
    return;
  }

  // Interrompe a rolagem se o NTC falhar
  if (!sensorOK) {
    if (motorLigado) {
      Serial.println(
        "ROLAGEM INTERROMPIDA: FALHA NTC"
      );
    }

    motorLigado = false;

    gpio_set_level((gpio_num_t)RELE_MOTOR,
      RELE_DESLIGADO
    );

    ultimaRolagem = agora;

    return;
  }

  if (!motorLigado) {
    if (agora - ultimaRolagem >=
        INTERVALO_ROLAGEM) {
      motorLigado = true;

      inicioMotor = agora;

      gpio_set_level((gpio_num_t)RELE_MOTOR,
        RELE_LIGADO
      );

      Serial.println("INICIANDO ROLAGEM");
      Serial.println("MOTOR: ON");
    }
  } else {
    if (agora - inicioMotor >=
        TEMPO_ROLAGEM) {
      motorLigado = false;

      gpio_set_level((gpio_num_t)RELE_MOTOR,
        RELE_DESLIGADO
      );

      ultimaRolagem = agora;

      Serial.println("ROLAGEM FINALIZADA");
      Serial.println("MOTOR: OFF");
    }
  }
}

void controlarOvoscopia() {
  if (!sensorOK) {
    if (ovoscopiaLigada) {
      desligarOvoscopia();
    }

    return;
  }

  if (ovoscopiaLigada) {
    if (millis() - inicioOvoscopia >=
        TEMPO_OVOSCOPIA) {
      Serial.println(
        "TEMPO LIMITE DA OVOSCOPIA ATINGIDO"
      );

      desligarOvoscopia();
    }
  }
}

unsigned long tempoRestanteOvoscopia() {
  if (!ovoscopiaLigada) {
    return 0;
  }

  unsigned long decorrido =
    millis() - inicioOvoscopia;

  if (decorrido >= TEMPO_OVOSCOPIA) {
    return 0;
  }

  return (
    TEMPO_OVOSCOPIA - decorrido + 999UL
  ) / 1000UL;
}

void controlarAlarmeVisual() {
  unsigned long agora = millis();

  bool estadoAnterior =
    alarmeTemperaturaAlta;

  if (!sensorOK) {
    temperaturaAltaDetectada = false;

    alarmeTemperaturaAlta = false;
  } else if (
    tempAtual >= LIMITE_ALARME_ALTO
  ) {
    if (!temperaturaAltaDetectada) {
      temperaturaAltaDetectada = true;

      inicioTemperaturaAlta = agora;
    }

    if (agora - inicioTemperaturaAlta >=
        TEMPO_ALARME_ALTO) {
      alarmeTemperaturaAlta = true;
    }
  } else {
    temperaturaAltaDetectada = false;

    alarmeTemperaturaAlta = false;
  }

  if (estadoAnterior != alarmeTemperaturaAlta) {
    if (alarmeTemperaturaAlta) {
      Serial.println(
        "ALARME: TEMPERATURA ALTA"
      );
    } else {
      Serial.println("ALARME DESATIVADO");
    }
  }
}

void mostrarSerial() {
  if (!sensorOK) {
    Serial.print("FALHA NTC");

    Serial.print(" | Lampadas: OFF");

    Serial.print(" | Cooler: ON");

    Serial.print(" | Motor: OFF");

    Serial.print(" | Ovoscopia: OFF");
  } else {
    Serial.print("Atual: ");

    Serial.print(tempAtual / 10.0, 1);

    Serial.print(" C | Desejada: ");

    Serial.print(setpointSalvo / 10.0, 1);

    Serial.print(" C | Lampadas: ");

    Serial.print(aquecimento ? "ON" : "OFF");

    Serial.print(" | Cooler: ");

    Serial.print(cooler ? "ON" : "OFF");

    Serial.print(" | Motor: ");

    Serial.print(motorLigado ? "ON" : "OFF");

    Serial.print(" | Ovoscopia: ");

    Serial.print(
      ovoscopiaLigada ? "ON" : "OFF"
    );

    if (ovoscopiaLigada) {
      Serial.print(" (");

      Serial.print(
        tempoRestanteOvoscopia()
      );

      Serial.print(" s)");
    }

    Serial.print(" | NTC: ");

    Serial.print(resistencia / 1000.0, 2);

    Serial.print(" kOhm");
  }

  // Estado do alarme visual
  Serial.print(" | Alarme: ");

  if (!sensorOK) {
    Serial.print("FALHA NTC");
  } else if (alarmeTemperaturaAlta) {
    Serial.print("TEMP ALTA");
  } else {
    Serial.print("OFF");
  }

  // Estados logicos dos GPIOs
  Serial.print(" | GPIO25: ");

  Serial.print(
    gpio_get_level((gpio_num_t)RELE_AQUECIMENTO)
  );

  Serial.print(" | GPIO27: ");

  Serial.print(
    gpio_get_level((gpio_num_t)RELE_COOLER)
  );

  Serial.print(" | GPIO33: ");

  Serial.print(
    gpio_get_level((gpio_num_t)RELE_MOTOR)
  );

  Serial.print(" | GPIO23: ");

  Serial.println(
    gpio_get_level((gpio_num_t)RELE_OVOSCOPIA)
  );
}

void atualizarDisplay() {
  if (!oledOK) {
    return;
  }

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);

  display.setTextWrap(false);

  display.setCursor(16, 0);

  display.print("CHOCADEIRA ESP32");

  display.drawLine(
    0, 10, 127, 10, SSD1306_WHITE
  );

  // Tela de falha do sensor
  if (!sensorOK) {
    display.setCursor(10, 17);

    display.print("FALHA NO SENSOR");

    display.setCursor(0, 30);

    display.print("AQUECIMENTO OFF");

    display.setCursor(0, 43);

    display.print("COOLER ON");

    display.setCursor(22, 56);

    display.print("ALARME ATIVO");

    display.display();

    return;
  }

  // Temperatura atual e desejada
  display.setCursor(0, 15);

  display.print("ATUAL EST.");

  display.setCursor(72, 15);

  display.print("DESEJADA");

  display.setTextSize(2);

  display.setCursor(0, 26);

  display.print(tempAtual / 10.0, 1);

  display.setCursor(72, 26);

  display.print(setpoint / 10.0, 1);

  // Estado dos atuadores
  display.setTextSize(1);

  display.setCursor(0, 45);

  display.print("L:");

  display.print(aquecimento ? "ON" : "OFF");

  display.print(" F:");

  display.print(cooler ? "ON" : "OFF");

  display.print(" M:");

  display.print(motorLigado ? "ON" : "OFF");

  // Mensagem inferior
  display.setCursor(0, 56);

  display.print(
    ovoscopiaLigada ? "OVO:ON " : "OVO:OFF "
  );

  if (alarmeTemperaturaAlta) {
    display.print("TEMP ALTA");
  } else if (setpoint != setpointSalvo) {
    display.print("B4: SALVAR");
  } else if (ovoscopiaLigada) {
    display.print("REST:");

    display.print(
      tempoRestanteOvoscopia()
    );

    display.print("s");
  } else if (motorLigado) {
    display.print("ROLAGEM");
  } else if (aquecimento) {
    display.print("AQUECENDO");
  } else if (tempAtual >
             setpointSalvo + HISTERESE) {
    display.print("CIRCULANDO");
  } else {
    display.print("ESTAVEL");
  }

  display.display();
}

void setup() {
  // Define HIGH antes de habilitar a saída; o estado OFF no reset exige proteção por hardware.
  const int pinosReles[] = {
    RELE_AQUECIMENTO, RELE_COOLER, RELE_MOTOR, RELE_OVOSCOPIA
  };
  for (int pino : pinosReles) {
    gpio_num_t gpio = (gpio_num_t)pino;
    gpio_config_t cfg = {};
    cfg.pin_bit_mask = 1ULL << pino;
    cfg.mode = GPIO_MODE_INPUT;
    cfg.pull_up_en = GPIO_PULLUP_ENABLE;
    cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
    cfg.intr_type = GPIO_INTR_DISABLE;
    if (gpio_config(&cfg) != ESP_OK ||
        gpio_set_level(gpio, RELE_DESLIGADO) != ESP_OK ||
        gpio_set_direction(gpio, GPIO_MODE_INPUT_OUTPUT) != ESP_OK) {
      // Nao continua o controle se uma saida nao puder ser configurada.
      for (int p : pinosReles) {
        gpio_set_level((gpio_num_t)p, RELE_DESLIGADO);
      }
      Serial.begin(115200);
      Serial.println("FALHA NA CONFIGURACAO DOS RELES");
      for (;;) delay(1000);
    }
  }

  // Inicia a circulacao do ar
  cooler = true;

  atualizarSaidas();

  // Comunicacao serial
  Serial.begin(115200);

  Serial.println("========================");
  Serial.println("CHOCADEIRA ESP32");
  Serial.println("VERSAO 5.0");
  Serial.println("CIRCULACAO CONTINUA");
  Serial.println("MODELO STEINHART-HART");
  Serial.println("CONTROLE ON/OFF");
  Serial.println("ROLAGEM AUTOMATICA");
  Serial.println("OVOSCOPIA - GPIO23");
  Serial.println("ALARME VISUAL");
  Serial.println("SEM BUZZER");
  Serial.println("SEM LEDS DE SIMULACAO");
  Serial.println("MOTOR: 12 S LIGADO / 60 S PARADO");
  Serial.println("========================");

  // Configuracao do ADC
  analogReadResolution(12);

  analogSetPinAttenuation(
    PIN_NTC,
    ADC_11db
  );

  // Botoes
  pinMode(
    BOTAO_AUMENTAR,
    INPUT_PULLUP
  );

  pinMode(
    BOTAO_DIMINUIR,
    INPUT_PULLUP
  );

  pinMode(
    BOTAO_OK,
    INPUT_PULLUP
  );

  // Evita comando acidental na inicializacao
  b4Anterior = digitalRead(BOTAO_OK);

  b4Estavel = b4Anterior;

  b4AcaoLonga = (b4Estavel == LOW);

  instanteB4 = millis();

  // Inicializacao do OLED
  Wire.begin(21, 22);

  oledOK = display.begin(
    SSD1306_SWITCHCAPVCC,
    0x3C
  );

  // Recuperacao da temperatura salva
  memoriaOK = memoria.begin("chocadeira", false);
  if (!memoriaOK) Serial.println("AVISO: memoria indisponivel");

  // Chave V5 separada para evitar recuperar o setpoint de versões anteriores.
  int recuperada = memoriaOK ?
    memoria.getInt("temp_v5", TEMP_PADRAO) : TEMP_PADRAO;
  setpoint = (recuperada >= TEMP_MIN && recuperada <= TEMP_MAX)
    ? recuperada : TEMP_PADRAO;

  setpointSalvo = setpoint;

  // Primeira leitura
  lerNTC();

  controlarTemperatura();

  controlarAlarmeVisual();

  ultimaRolagem = millis();

  atualizarDisplay();

  Serial.println("SISTEMA INICIALIZADO");
  Serial.println("CIRCULACAO DE AR: ON");
}

void loop() {
  bool novaLeitura = false;

  // Leitura do sensor a cada 500 ms
  if (millis() - ultimaLeitura >= 500) {
    ultimaLeitura = millis();

    lerNTC();

    controlarTemperatura();

    novaLeitura = true;
  }

  // Interface e atuadores
  lerBotoes();

  controlarRolagem();

  controlarOvoscopia();

  controlarAlarmeVisual();

  // Monitor Serial
  if (novaLeitura) {
    mostrarSerial();
  }

  // Atualizacao do display
  if (millis() - ultimaTela >= 150) {
    ultimaTela = millis();

    atualizarDisplay();
  }
}

#include <SPI.h>
#include <ELECHOUSE_CC1101_SRC_DRV.h>

// Піни підключення CC1101 V2.0 -> ESP32
#define SCK_PIN  18
#define MISO_PIN 19
#define MOSI_PIN 23
#define CSN_PIN  5
#define GDO0_PIN 4

// Поріг чутливості (dBm). Якщо забагато шумів — підніміть до -70 або -65
const int RSSI_THRESHOLD = -75;

// Крок у МГц (широка смуга 540 кГц дозволяє робити великий крок 0.40 МГц без пропусків)
const float STEP_FREQ = 0.40;

struct Band {
  float startFreq;
  float endFreq;
};

// Усі 3 робочі піддіапазони чипа CC1101
Band bands[] = {
  {300.0, 348.0},
  {387.0, 464.0},
  {779.0, 928.0}
};

void setup() {
  Serial.begin(115200);
  delay(1000);

  ELECHOUSE_cc1101.setSpiPin(SCK_PIN, MISO_PIN, MOSI_PIN, CSN_PIN);
  ELECHOUSE_cc1101.setGDO0(GDO0_PIN);

  if (ELECHOUSE_cc1101.getCC1101()) {
    Serial.println("OK: CC1101 підключено!");
  } else {
    Serial.println("УВАГА: getCC1101() повернув false, продовжуємо...");
  }

  ELECHOUSE_cc1101.Init();
  ELECHOUSE_cc1101.setRxBW(540.0); // максимальна смуга прийому для швидкого огляду
  ELECHOUSE_cc1101.SetRx();

  Serial.println("Сканування 300-348, 387-464 та 779-928 МГц...");
  Serial.println("Натисніть і потримайте кнопку на ключі (2-3 секунди)...");
}

void loop() {
  int maxRssi = -120;
  float peakFreq = 0.0;

  for (int b = 0; b < 3; b++) {
    for (float freq = bands[b].startFreq; freq <= bands[b].endFreq; freq += STEP_FREQ) {
      ELECHOUSE_cc1101.setMHZ(freq);
      ELECHOUSE_cc1101.SetRx();
      delayMicroseconds(800); // пауза для стабілізації синтезатора та RSSI

      int rssi = ELECHOUSE_cc1101.getRssi();
      if (rssi > maxRssi) {
        maxRssi = rssi;
        peakFreq = freq;
      }
    }
  }

  if (maxRssi > RSSI_THRESHOLD) {
    Serial.print("ПІК | Частота: ");
    Serial.print(peakFreq, 2);
    Serial.print(" МГц | RSSI: ");
    Serial.print(maxRssi);
    Serial.println(" dBm");
  }
}

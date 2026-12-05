#include <SPI.h>
#include <ELECHOUSE_CC1101_SRC_DRV.h>

#define SCK_PIN  18
#define MISO_PIN 19
#define MOSI_PIN 23
#define CSN_PIN  5
#define GDO0_PIN 4

const float TARGET_FREQ = 433.92;
const int NOISE_MARGIN_DB = 6; // виводити, якщо RSSI вище середнього фону на 6+ dBm

int noiseFloor = -95;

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
  ELECHOUSE_cc1101.setRxBW(270.0);
  ELECHOUSE_cc1101.setFrequency(TARGET_FREQ);
  ELECHOUSE_cc1101.SetRx();

  // Вимірюємо початковий шумовий фон у спокої
  long sum = 0;
  for (int i = 0; i < 50; i++) {
    sum += ELECHOUSE_cc1101.getRssi();
    delay(10);
  }
  noiseFloor = sum / 50;

  Serial.print("Фіксована частота: ");
  Serial.print(TARGET_FREQ, 2);
  Serial.print(" МГц | Шум фону: ");
  Serial.print(noiseFloor);
  Serial.println(" dBm");
  Serial.println("Натисніть і потримайте кнопку на ключі...");
}

void loop() {
  ELECHOUSE_cc1101.SetRx();
  int rssi = ELECHOUSE_cc1101.getRssi();

  if (rssi > noiseFloor + NOISE_MARGIN_DB) {
    Serial.print("Сигнал на ");
    Serial.print(TARGET_FREQ, 2);
    Serial.print(" МГц | RSSI: ");
    Serial.print(rssi);
    Serial.print(" dBm (фон: ");
    Serial.print(noiseFloor);
    Serial.println(" dBm)");
  }

  delay(15);
}

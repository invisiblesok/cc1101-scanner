#include <SPI.h>
#include <ELECHOUSE_CC1101_SRC_DRV.h>

// Піни підключення CC1101 V2.0 -> ESP32
#define SCK_PIN  18
#define MISO_PIN 19
#define MOSI_PIN 23
#define CSN_PIN  5
#define GDO0_PIN 4

const float TARGET_FREQ = 433.92;
const int TRIGGER_DELTA = 4; // чутливий поріг: спрацює при підйомі сигналу навіть на +4 dBm від фону

int noiseFloor = -95;

void setup() {
  Serial.begin(115200);
  delay(1000);

  ELECHOUSE_cc1101.setSpiPin(SCK_PIN, MISO_PIN, MOSI_PIN, CSN_PIN);
  ELECHOUSE_cc1101.setGDO0(GDO0_PIN);

  if (ELECHOUSE_cc1101.getCC1101()) {
    Serial.println("OK: CC1101 підключено!");
  } else {
    Serial.println("УВАГА: getCC1101() повернув false, перевірте SPI/3.3V");
  }

  ELECHOUSE_cc1101.Init();
  ELECHOUSE_cc1101.setRxBW(270.0); // перекриває будь-який можливий зсув частоти навколо 433.92 МГц
  ELECHOUSE_cc1101.setMHZ(TARGET_FREQ);
  ELECHOUSE_cc1101.SetRx();
  delay(50);

  // Калібруємо середній рівень фону в кімнаті
  long sum = 0;
  for (int i = 0; i < 60; i++) {
    sum += ELECHOUSE_cc1101.getRssi();
    delay(10);
  }
  noiseFloor = sum / 60;

  Serial.print("Частота: ");
  Serial.print(TARGET_FREQ, 2);
  Serial.print(" МГц | Фон: ");
  Serial.print(noiseFloor);
  Serial.println(" dBm");
  Serial.println("Піднесіть плату/ключ впритул до антени і натисніть кнопку...");
}

void loop() {
  int rssi = ELECHOUSE_cc1101.getRssi();

  // Виводимо будь-який сплеск вище фону на 4+ dBm
  if (rssi >= noiseFloor + TRIGGER_DELTA) {
    Serial.print("СИГНАЛ | RSSI: ");
    Serial.print(rssi);
    Serial.print(" dBm (приріст: +");
    Serial.print(rssi - noiseFloor);
    Serial.println(" dBm)");
  }

  delay(20);
}

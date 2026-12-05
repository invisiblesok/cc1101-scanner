#include <SPI.h>
#include <ELECHOUSE_CC1101_SRC_DRV.h>

// Піни CC1101 V2.0 -> ESP32 (P4, P5, P18, P19, P23)
#define SCK_PIN  18
#define MISO_PIN 19
#define MOSI_PIN 23
#define CSN_PIN  5
#define GDO0_PIN 4

// Адреса регістру VERSION у CC1101 (з burst-бітом 0x40 для читання статусного регістру: 0x31 | 0x40 = 0x71)
#define CC1101_VERSION_READ 0x71

// Діапазон сканування навколо 433.92 МГц
const float START_FREQ = 433.00;
const float END_FREQ   = 435.00;
const float STEP_FREQ  = 0.05; // крок 50 кГц

bool cc1101Ready = false;

uint8_t readCc1101VersionDirect() {
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CSN_PIN);
  digitalWrite(CSN_PIN, LOW);
  delayMicroseconds(5);
  SPI.transfer(CC1101_VERSION_READ);
  uint8_t ver = SPI.transfer(0x00);
  delayMicroseconds(5);
  digitalWrite(CSN_PIN, HIGH);
  return ver;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(CSN_PIN, OUTPUT);
  digitalWrite(CSN_PIN, HIGH);

  ELECHOUSE_cc1101.setSpiPin(SCK_PIN, MISO_PIN, MOSI_PIN, CSN_PIN);
  ELECHOUSE_cc1101.setGDO0(GDO0_PIN);

  uint8_t rawVer = readCc1101VersionDirect();
  Serial.print("Пряме читання VERSION по SPI: 0x");
  Serial.println(rawVer, HEX);

  if (ELECHOUSE_cc1101.getCC1101()) {
    Serial.println("OK: CC1101 підключено!");
    cc1101Ready = true;
  } else {
    Serial.println("УВАГА: getCC1101() повернув false. Пробуємо ініціалізацію без зупинки...");
    cc1101Ready = false;
  }

  ELECHOUSE_cc1101.Init();
  ELECHOUSE_cc1101.setRxBW(58.0);
  ELECHOUSE_cc1101.SetRx();
  Serial.println("Готово. Натисніть і потримайте кнопку на ключі...");
}

void loop() {
  int maxRssi = -120;
  float peakFreq = 0;

  for (float freq = START_FREQ; freq <= END_FREQ; freq += STEP_FREQ) {
    ELECHOUSE_cc1101.setMHZ(freq);
    ELECHOUSE_cc1101.SetRx();
    delayMicroseconds(600);

    int rssi = ELECHOUSE_cc1101.getRssi();
    if (rssi > maxRssi) {
      maxRssi = rssi;
      peakFreq = freq;
    }
  }

  if (maxRssi > -75) {
    Serial.print("Частота: ");
    Serial.print(peakFreq, 2);
    Serial.print(" МГц | RSSI: ");
    Serial.print(maxRssi);
    Serial.println(" dBm");
  }

  delay(50);
}

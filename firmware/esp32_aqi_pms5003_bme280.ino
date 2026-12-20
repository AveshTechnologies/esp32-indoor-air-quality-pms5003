/*
 * ESP32 Smart Indoor Air Quality Monitor (PMS5003 + BME280 + MQ-135 + OLED)
 * Open-Source Starter Firmware by Avesh Technologies (https://aveshtech.in)
 * Hardware Kit: https://aveshtech.in/projects/smart-indoor-air-quality-monitor-co2-voc-pm25/
 */

#include <Wire.h>
#include <Adafruit_BME280.h>
#include <Adafruit_SSD1306.h>

#define PMS_RX 16
#define PMS_TX 17
#define MQ135_PIN 34

Adafruit_BME280 bme;
Adafruit_SSD1306 display(128, 64, &Wire, -1);

struct PMSData {
  uint16_t pm1_0;
  uint16_t pm2_5;
  uint16_t pm10;
};

bool readPMS5003(Stream &s, PMSData &data) {
  if (s.available() < 32) return false;
  while (s.available() >= 32) {
    if (s.read() == 0x42 && s.peek() == 0x4D) {
      s.read(); // consume 0x4D
      uint8_t buf[30];
      s.readBytes(buf, 30);
      uint16_t sum = 0x42 + 0x4D;
      for (int i = 0; i < 28; i++) sum += buf[i];
      uint16_t checksum = (buf[28] << 8) | buf[29];
      if (sum == checksum) {
        data.pm1_0 = (buf[8] << 8) | buf[9];
        data.pm2_5 = (buf[10] << 8) | buf[11];
        data.pm10  = (buf[12] << 8) | buf[13];
        return true;
      }
    }
  }
  return false;
}

const char* cpcbCategory(uint16_t pm25) {
  if (pm25 <= 30)  return "GOOD";
  if (pm25 <= 60)  return "SATISFACTORY";
  if (pm25 <= 90)  return "MODERATE";
  if (pm25 <= 120) return "POOR";
  if (pm25 <= 250) return "VERY POOR";
  return "SEVERE";
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, PMS_RX, PMS_TX);
  Wire.begin(21, 22);

  bme.begin(0x76);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 12);
  display.println("Avesh Tech AQI Node");
  display.println("Warming sensors...");
  display.display();
  delay(2000);
}

void loop() {
  PMSData pms;
  if (readPMS5003(Serial2, pms)) {
    float tempC = bme.readTemperature();
    float hum   = bme.readHumidity();
    int mqRaw   = analogRead(MQ135_PIN);

    Serial.printf("PM2.5: %u ug/m3 (%s) | PM10: %u | T: %.1fC | H: %.1f%% | MQ135: %d\n",
                  pms.pm2_5, cpcbCategory(pms.pm2_5), pms.pm10, tempC, hum, mqRaw);

    display.clearDisplay();
    display.setCursor(0, 0);
    display.printf("PM2.5: %u ug/m3\n", pms.pm2_5);
    display.printf("AQI: %s\n", cpcbCategory(pms.pm2_5));
    display.printf("PM10: %u | VOC:%d\n", pms.pm10, mqRaw);
    display.printf("T:%.1fC  RH:%.0f%%\n", tempC, hum);
    display.display();
  }
  delay(1000);
}

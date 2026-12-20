# ESP32 Smart Indoor Air Quality Monitor (PMS5003 PM2.5 + BME280 + MQ-135)

Starter firmware, UART/I2C wiring table, Indian CPCB AQI mapping, and sensor burn-in guide for a **laser-scattering PM2.5 / PM10, VOC/CO2-proxy, temperature, and humidity air quality station** built on ESP32.

- **Full Hardware Kit & Viva Pack:** https://aveshtech.in/projects/smart-indoor-air-quality-monitor-co2-voc-pm25/
- **Kit Options:** Complete DIY Kit (₹6,399) or Fully Assembled & Bench-Tested (+₹899 → ₹7,298)

---

## Verified Bill of Materials (BOM)

| Qty | Component | Specification |
| :---: | :--- | :--- |
| 1 | ESP32 DevKit v1 | Wi-Fi + BLE dual-core controller |
| 1 | Plantower PMS5003 | Laser scattering PM1.0 / PM2.5 / PM10 particle sensor (5V fan, 3.3V UART) |
| 1 | BME280 Sensor Module | I2C Temperature, Relative Humidity & Barometric Pressure |
| 1 | MQ-135 Gas Sensor Module | VOC / NH3 / CO2-proxy analog gas sensor |
| 1 | 0.96" I2C OLED + WS2812B LED Ring | Live AQI display & color-coded ring indicator |
| 1 | 5V 2A USB-C Power Supply | Clean power for PMS5003 fan + MQ-135 heater |

## Pinout Map

| Module Pin | ESP32 Pin | Protocol |
| :--- | :--- | :--- |
| PMS5003 `VCC` / `GND` | `5V` / `GND` | Power (5V fan; logic is 3.3V native) |
| PMS5003 `TXD` | `GPIO 16` (`RX2`) | UART2 (9600 baud) |
| PMS5003 `RXD` | `GPIO 17` (`TX2`) | UART2 (9600 baud) |
| BME280 & OLED `SDA` / `SCL` | `GPIO 21` / `GPIO 22` | Shared I2C Bus (`0x76` + `0x3C`) |
| MQ-135 `A0` | `GPIO 34` | ADC1 (Wi-Fi safe input-only pin) |
| WS2812B `DIN` | `GPIO 25` | 330Ω series resistor recommended |

> **Important ESP32 ADC Rule:** Always connect analog sensors like MQ-135 to **ADC1 pins** (`GPIO 32–39`), never ADC2, because ESP32 Wi-Fi locks ADC2 channels.

---

## About Avesh Technologies

Built and bench-tested at **Avesh Technologies** (Mohali / Chandigarh, India) — maker workshop & engineering lab crafting 3D shadow projection lamps, custom 3D printed enclosures & decor, and 173+ ESP32, Arduino, ESP8266 & Raspberry Pi IoT hardware kits.

- **Official Store:** https://aveshtech.in
- **173+ IoT & Robotics Projects Hub:** https://aveshtech.in/projects/
- **Custom 3D Printing Quote Engine:** https://aveshtech.in/custom-3d-printing
- **YouTube Demos & Bench Tests:** https://www.youtube.com/@AveshTechnologies
- **LinkedIn:** https://www.linkedin.com/company/aveshtech-in/
- **Instagram:** https://www.instagram.com/aveshtech.in_/
- **Engineering Support:** support@aveshtech.in | WhatsApp: https://wa.me/917988456595

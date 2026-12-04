# ESP32 Smart Irrigation System | Sistem Irigasi Pintar Berbasis ESP32

An automated soil moisture and microclimate irrigation controller built on ESP32, featuring ADC noise filtering, DHT22 sensor fusion, adaptive hysteresis pump control, OLED status display, and manual override.  
Sistem kendali irigasi otomatis berbasis ESP32 dengan penyaringan derau ADC, fusi sensor DHT22, kontrol pompa histeresis adaptif, layar status OLED, dan tombol kendali manual.

---

## Live Simulations (Wokwi) | Simulasi Langsung
* **Version 2.0 (Sensor Fusion + OLED + Manual Override):** [Open Wokwi Simulation v2.0](https://wokwi.com/projects/482219532736918529)
* **Version 1.0 (Core Soil Moisture + Hysteresis):** [Open Wokwi Simulation v1.0](https://wokwi.com/projects/481939139372676097)

---

## Circuit Schematics | Skema Rangkaian

### Version 2.0 (`v2.0/`)
![Smart Irrigation v2.0 Circuit](https://raw.githubusercontent.com/haninnaja/esp32-smart-irrigation-system/main/v2.0/circuit.png)

### Version 1.0 (`v1.0/`)
![Smart Irrigation v1.0 Circuit](https://raw.githubusercontent.com/haninnaja/esp32-smart-irrigation-system/main/v1.0/circuit.png)

---

## Key Features & Evolution | Fitur Utama & Perkembangan Versi

| Feature / Fitur | `v1.0` (Core) | `v2.0` (Current) |
| :--- | :---: | :---: |
| **10-Sample ADC Noise Filtering** | Yes | Yes |
| **Non-Blocking `millis()` Scheduler** | Yes | Yes |
| **Hysteresis Relay Pump Control** | Fixed (`35%–65%`) | **Adaptive (`35%` / `42%` Heat Boost)** |
| **DHT22 Temp & Humidity Fusion** | - | **Yes (`GPIO 15`)** |
| **Local OLED 128x64 Status Display** | - | **Yes (I2C `GPIO 21/22`)** |
| **Physical Manual Override Button** | - | **Yes (`GPIO 33`, `INPUT_PULLUP`)** |
| **Structured JSON Serial Telemetry** | Basic | **Extended (`soil`, `trig`, `temp`, `rh`, `mode`, `pump`)** |

---

## Hardware Pinout (`v2.0`) | Pemetaan Pin Perangkat Keras

| Component / Komponen | ESP32 Pin | Interface / Antarmuka | Function / Fungsi |
| :--- | :---: | :---: | :--- |
| Soil Moisture Sensor (Potentiometer) | `GPIO 34` | Analog (`ADC1`) | Measures soil moisture level (`0%–100%`) |
| DHT22 Sensor | `GPIO 15` | Digital (1-Wire) | Measures air temperature (`°C`) & humidity (`% RH`) |
| OLED SSD1306 (128x64) | `GPIO 21` (SDA), `GPIO 22` (SCL) | I2C | Displays real-time sensor readings & system mode |
| Manual Override Pushbutton | `GPIO 33` | Digital (`INPUT_PULLUP`) | Toggles `AUTO` and `MANUAL` pump override |
| Water Pump Relay Module | `GPIO 25` | Digital Output | Switches water pump power (`Active-High`) |
| Dry / Ideal / Wet Indicator LEDs | `GPIO 26`, `27`, `14` | Digital Output | Local visual zone indicators |

---

## Development Roadmap | Rencana Pengembangan
- [x] **v1.0:** Core soil moisture sensing, 10-sample ADC averaging, hysteresis relay control, and JSON serial logging.
- [x] **v2.0:** Multi-sensor fusion with DHT22 (`Heat Boost` adaptive threshold), I2C OLED status screen, and debounced manual override button.
- [ ] **v3.0:** Wi-Fi telemetry integration via HTTP/MQTT to a real-time web dashboard and database.

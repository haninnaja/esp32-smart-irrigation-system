# ESP32 Smart Irrigation System

Automated soil moisture monitoring and pump controller built on ESP32 using ADC noise filtering and hysteresis logic.  
Sistem pemantauan kelembapan tanah dan kendali pompa otomatis berbasis ESP32 dengan penyaringan derau ADC serta logika histeresis.

🔗 **Live Simulation / Coba Langsung:** [Run on Wokwi](https://wokwi.com/projects/481939139372676097)

## Circuit / Rangkaian
![ESP32 Smart Irrigation Circuit](circuit.png)

## Components & Pinout / Komponen & Pin
| Component / Komponen | ESP32 Pin | Notes / Keterangan |
| :--- | :--- | :--- |
| Soil Sensor (Potentiometer) | `GPIO 34` | Analog Input (`ADC1`) + `3V3` |
| Water Pump (Relay Module) | `GPIO 25` | Active-High Control + `5V` |
| Red LED (Dry Zone) | `GPIO 26` | Via 220Ω Resistor (`< 35%`) |
| Yellow LED (Ideal Zone) | `GPIO 27` | Via 220Ω Resistor (`35% - 65%`) |
| Green LED (Wet Zone) | `GPIO 14` | Via 220Ω Resistor (`> 65%`) |
| Ground | `GND` | Common ground for all components |

## Key Features / Fitur Utama
* **ADC Multi-Sampling:** Averages 10 consecutive analog readings to stabilize sensor values.  
  *Mengambil rata-rata dari 10 pembacaan analog berturut-turut agar nilai sensor lebih stabil.*
* **Hysteresis Pump Control:** Turns the relay `ON` when moisture drops below `35%` and keeps it active until moisture reaches `65%` to prevent rapid relay switching.  
  *Menyalakan relay saat kelembapan di bawah `35%` dan menahannya tetap aktif hingga mencapai `65%` untuk mencegah relay menyala-mati terlalu cepat.*
* **Non-Blocking Timing:** Uses `millis()` instead of `delay()` so the controller remains responsive.  
  *Menggunakan pewaktu `millis()` tanpa `delay()` agar sistem tetap responsif.*

## Sample Serial Output / Contoh Output Monitor
```json
{"raw":2017, "moisture":49, "pump":"OFF"}
{"raw":1789, "moisture":43, "pump":"OFF"}
{"raw":1349, "moisture":32, "pump":"ON"}
```

## Development Roadmap / List Rencana Pengembangan 
- [x] **v1.0:** Soil moisture sensing, hysteresis relay control, & 3-zone LED indicators
- [ ] **v2.0:** Local OLED SSD1306 status display & manual override button
- [ ] **v3.0:** Cloud telemetry via Wi-Fi & MQTT

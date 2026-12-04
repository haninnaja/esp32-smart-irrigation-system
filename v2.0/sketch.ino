#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHTesp.h>

//OLED 128x64 Display Configuration | Konfigurasi Layar OLED 128x64 ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

//ESP32 Pin Mapping | Pemetaan Pin ESP32
const int SOIL_PIN   = 34;  
const int DHT_PIN    = 15;  
const int BTN_PIN    = 33;  
const int RELAY_PIN  = 25;  
const int LED_RED    = 26;  
const int LED_YELLOW = 27;  
const int LED_GREEN  = 14;  

//Control & Sensor Fusion Parameters | Parameter Kontrol & Sensor Fusion 
const int BASE_DRY_THRESHOLD = 35;    
const int HEAT_DRY_THRESHOLD = 42;    
const int WET_THRESHOLD      = 65;    
const float TEMP_HIGH_LIMIT  = 32.0;  
const float HUM_LOW_LIMIT    = 50.0;  

//System State Variables | Variabel Status Sistem 
DHTesp dht;
bool pumpState          = false;
bool manualMode         = false;
bool heatBoostActive    = false;
bool dhtValid           = false;
int activeDryThreshold  = BASE_DRY_THRESHOLD;
int currentSoilPct      = 0;
float airTemp           = NAN;
float airHum            = NAN;

//Non-Blocking Timers (millis) | Pewaktu Non-Blocking (millis) 
unsigned long lastSoilMillis = 0;
unsigned long lastDhtMillis  = 0;
unsigned long lastBtnMillis  = 0;
bool firstDhtRead            = true;
int lastBtnReading           = HIGH;

// Averages 10 consecutive ADC readings to reduce signal noise | Mengambil rata-rata 10 pembacaan ADC berturut-turut untuk meredam derau sinyal
int readFilteredSoil() {
  long total = 0;
  for (int i = 0; i < 10; i++) {
    total += analogRead(SOIL_PIN);
  }
  int avgRaw = total / 10;
  return constrain(map(avgRaw, 0, 4095, 0, 100), 0, 100);
}

// Updates physical relay and 3 indicator LED states | Memperbarui status fisik relay dan 3 LED indikator
void updateOutputs() {
  digitalWrite(RELAY_PIN, pumpState ? HIGH : LOW);

  digitalWrite(LED_RED,    currentSoilPct < activeDryThreshold ? HIGH : LOW);
  digitalWrite(LED_YELLOW, (currentSoilPct >= activeDryThreshold && currentSoilPct <= WET_THRESHOLD) ? HIGH : LOW);
  digitalWrite(LED_GREEN,  currentSoilPct > WET_THRESHOLD ? HIGH : LOW);
}

// Renders real-time system status on the OLED display | Menampilkan status sistem secara real-time pada layar OLED
void updateOLED() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // Header row | Baris header
  display.setCursor(0, 0);
  display.print("IRRIGATE v2.0 ");
  display.print(manualMode ? "[MAN]" : "[AUTO]");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  // Soil moisture & active trigger threshold | Kelembapan tanah & ambang pemicu aktif
  display.setCursor(0, 15);
  display.printf("Soil : %d%% (Trig:%d%%)", currentSoilPct, activeDryThreshold);

  // Air temperature & relative humidity | Suhu & kelembapan relatif udara
  display.setCursor(0, 28);
  if (dhtValid) {
    display.printf("Air  : %.1fC  RH:%.0f%%", airTemp, airHum);
  } else {
    display.print("Air  : Sensor Error");
  }

  // Water pump state | Status pompa air
  display.setCursor(0, 41);
  display.printf("Pump : %s", pumpState ? "ON" : "OFF");

  // Active control mode indicator | Keterangan mode logika aktif
  display.setCursor(0, 54);
  if (manualMode) {
    display.print(">> MANUAL OVERRIDE <<");
  } else if (heatBoostActive) {
    display.print(">> HEAT BOOST ON <<");
  } else {
    display.print(">> NORMAL HYSTERESIS");
  }

  display.display();
}

void setup() {
  Serial.begin(115200);

  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  digitalWrite(RELAY_PIN, LOW);

  dht.setup(DHT_PIN, DHTesp::DHT22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("{\"error\":\"OLED initialization failed\"}");
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(10, 28);
    display.println("System Booting...");
    display.display();
  }
}

void loop() {
  unsigned long now = millis();

  // 1. Manual Override Button Handling (50 ms debounce) | 1. Pembacaan Tombol Manual Override (debounce 50 ms)
  int btnReading = digitalRead(BTN_PIN);
  if (btnReading == LOW && lastBtnReading == HIGH && (now - lastBtnMillis > 50)) {
    lastBtnMillis = now;
    if (!manualMode) {
      manualMode = true;
      pumpState = true;  
    } else {
      manualMode = false;
      pumpState = false;  
    }
    updateOutputs();
    updateOLED();
  }
  lastBtnReading = btnReading;

  // 2. DHT22 Reading & Sensor Fusion Evaluation (Every 2000 ms) | 2. Pembacaan DHT22 & Evaluasi Sensor Fusion (Setiap 2000 ms)
  if (firstDhtRead || (now - lastDhtMillis >= 2000)) {
    firstDhtRead = false;
    lastDhtMillis = now;

    TempAndHumidity env = dht.getTempAndHumidity();
    if (!isnan(env.temperature) && !isnan(env.humidity)) {
      dhtValid = true;
      airTemp = env.temperature;
      airHum  = env.humidity;

      // Raise watering threshold under hot and dry air conditions | Naikkan ambang penyiraman saat udara panas dan kering
      if (airTemp > TEMP_HIGH_LIMIT && airHum < HUM_LOW_LIMIT) {
        heatBoostActive = true;
        activeDryThreshold = HEAT_DRY_THRESHOLD;
      } else {
        heatBoostActive = false;
        activeDryThreshold = BASE_DRY_THRESHOLD;
      }
    } else {
      // Fail-safe fallback to standard threshold if DHT22 fails | Pengaman kembali ke ambang standar jika pembacaan DHT22 gagal
      dhtValid = false;
      heatBoostActive = false;
      activeDryThreshold = BASE_DRY_THRESHOLD;
    }

    // Print structured JSON telemetry to Serial Monitor | Cetak telemetri JSON terstruktur ke Serial Monitor
    Serial.printf(
      "{\"soil\":%d,\"trig\":%d,\"temp\":%.1f,\"rh\":%.1f,\"mode\":\"%s\",\"pump\":\"%s\"}\n",
      currentSoilPct,
      activeDryThreshold,
      dhtValid ? airTemp : -1.0,
      dhtValid ? airHum : -1.0,
      manualMode ? "MANUAL" : "AUTO",
      pumpState ? "ON" : "OFF"
    );
  }

  // 3. Soil Moisture Reading, Hysteresis Logic & OLED Refresh (Every 500 ms) | 3. Pembacaan Sensor Tanah, Logika Histeresis & Pembaruan OLED (Setiap 500 ms)
  if (now - lastSoilMillis >= 500) {
    lastSoilMillis = now;
    currentSoilPct = readFilteredSoil();

    if (!manualMode) {
      if (currentSoilPct <= activeDryThreshold) {
        pumpState = true;
      } else if (currentSoilPct >= WET_THRESHOLD) {
        pumpState = false;
      }
    }

    updateOutputs();
    updateOLED();
  }
}

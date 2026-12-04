constexpr uint8_t SOIL_PIN   = 34; 
constexpr uint8_t RELAY_PIN  = 25; // Simulasi Pompa Air (Active-High)
constexpr uint8_t LED_DRY    = 26; // Merah: Kering (< 35%)
constexpr uint8_t LED_MOIST  = 27; // Kuning: Lembap Ideal (35% - 65%)
constexpr uint8_t LED_WET    = 14; // Hijau: Basah (> 65%)

constexpr int THRESHOLD_PUMP_ON  = 35;
constexpr int THRESHOLD_PUMP_OFF = 65;

constexpr unsigned long READ_INTERVAL_MS = 500;
unsigned long lastReadTime = 0;
bool isPumpActive = false;

int readFilteredADC(uint8_t pin, uint8_t samples = 10) {
  long total = 0;
  for (uint8_t i = 0; i < samples; i++) {
    total += analogRead(pin);
  }
  return total / samples;
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_DRY, OUTPUT);
  pinMode(LED_MOIST, OUTPUT);
  pinMode(LED_WET, OUTPUT);

  digitalWrite(RELAY_PIN, LOW);
  Serial.println("System Ready: Smart Irrigation Controller");
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - lastReadTime >= READ_INTERVAL_MS) {
    lastReadTime = currentMillis;

    int rawValue = readFilteredADC(SOIL_PIN);
    int moisture = constrain(map(rawValue, 0, 4095, 0, 100), 0, 100);

    if (!isPumpActive && moisture < THRESHOLD_PUMP_ON) {
      isPumpActive = true;
    } else if (isPumpActive && moisture >= THRESHOLD_PUMP_OFF) {
      isPumpActive = false;
    }
    digitalWrite(RELAY_PIN, isPumpActive ? HIGH : LOW);

    digitalWrite(LED_DRY,   moisture < THRESHOLD_PUMP_ON);
    digitalWrite(LED_MOIST, moisture >= THRESHOLD_PUMP_ON && moisture <= THRESHOLD_PUMP_OFF);
    digitalWrite(LED_WET,   moisture > THRESHOLD_PUMP_OFF);

    Serial.printf("{\"raw\":%d, \"moisture\":%d, \"pump\":\"%s\"}\n",
                  rawValue, moisture, isPumpActive ? "ON" : "OFF");
  }
}

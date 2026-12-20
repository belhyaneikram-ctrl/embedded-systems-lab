// ESP32 + DHT11 temperature and humidity monitor
// DHT11 DATA -> GPIO 4, VCC -> 3V3, GND -> GND.
#include <DHT.h>

constexpr int DHT_PIN = 4;
constexpr unsigned long INTERVAL_MS = 3000;
DHT dht(DHT_PIN, DHT11);
unsigned long lastRead = 0;

void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("temperature_c,humidity_percent");
}

void loop() {
  unsigned long now = millis();
  if (now - lastRead < INTERVAL_MS) return;
  lastRead = now;
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("# Sensor read failed");
    return;
  }
  Serial.print(temperature, 1);
  Serial.print(',');
  Serial.println(humidity, 1);
}

// Educational Arduino bench: DHT11, LCD, LED, button, potentiometer, buzzer.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

const int DHT_PIN = 3, LED_PIN = 9, BUTTON_PIN = 2, BUZZER_PIN = 8, POT_PIN = A0;
LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(DHT_PIN, DHT11);
bool alarmEnabled = true;
int lastRaw = HIGH, stableButton = HIGH;
unsigned long lastChange = 0, lastRead = 0;
float temperature = NAN, humidity = NAN;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  lcd.init();
  lcd.backlight();
  dht.begin();
}

void loop() {
  unsigned long now = millis();
  int raw = digitalRead(BUTTON_PIN);
  if (raw != lastRaw) { lastChange = now; lastRaw = raw; }
  if (now - lastChange >= 35 && raw != stableButton) {
    stableButton = raw;
    if (stableButton == LOW) alarmEnabled = !alarmEnabled;
  }
  int brightness = analogRead(POT_PIN) / 4;
  analogWrite(LED_PIN, brightness);
  if (now - lastRead >= 2000) {
    lastRead = now;
    humidity = dht.readHumidity();
    temperature = dht.readTemperature();
    lcd.clear();
    if (isnan(temperature) || isnan(humidity)) {
      lcd.print("DHT read error");
    } else {
      lcd.setCursor(0, 0); lcd.print("Temp: "); lcd.print(temperature, 1); lcd.print(" C");
      lcd.setCursor(0, 1); lcd.print("Hum: "); lcd.print(humidity, 0); lcd.print(" %");
    }
  }
  if (alarmEnabled && !isnan(temperature) && temperature >= 30.0) {
    tone(BUZZER_PIN, 1000);
  } else {
    noTone(BUZZER_PIN);
  }
}

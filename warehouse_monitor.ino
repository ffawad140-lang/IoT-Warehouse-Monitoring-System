#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---- LDR ----
const int analogInPin = A0;
int sensorValue = 0;
String lightState = "";

// ---- DHT11 ----
#define DHTPIN 7        // FIXED (sensor wired to D7)
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);
float temperature = 0;
float humidity = 0;

// ---- Water Sensor ----
const int waterPin = A1;
int waterValue = 0;
int waterPercent = 0;

// ---- BUZZER ----
const int buzzerPin = 8;

void setup() {
  Serial.begin(9600);

  lcd.begin(16, 2);
  lcd.backlight();

  dht.begin();

  pinMode(buzzerPin, OUTPUT);
}

void loop() {

  bool alertActive = false;

  // -------- LDR --------
  sensorValue = analogRead(analogInPin);

  if (sensorValue > 900) {
    lightState = "Bright";
  } else if (sensorValue < 400) {
    lightState = "Dark";
    alertActive = true;
  } else {
    lightState = "Normal";
  }

  // -------- DHT11 --------
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  if (isnan(temperature)) temperature = 25;
  if (isnan(humidity)) humidity = 50;

  if (temperature > 30) {
    alertActive = true;
  }

  // -------- WATER SENSOR --------
  waterValue = analogRead(waterPin);

  int maxWaterReading = 624;

  if (waterValue > maxWaterReading) waterValue = maxWaterReading;

  waterPercent = map(waterValue, 0, maxWaterReading, 0, 100);

  if (waterPercent > 20) {
    alertActive = true;
  }

  // -------- LCD --------
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("L:");
  lcd.print(lightState);

  lcd.setCursor(9, 0);
  lcd.print("W:");
  lcd.print(waterPercent);
  lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("T:");
  lcd.print(temperature);
  lcd.print(" H:");
  lcd.print(humidity);

  // -------- BUZZER --------
  if (alertActive) {
    tone(buzzerPin, 1000);
    delay(400);
    noTone(buzzerPin);
  } else {
    noTone(buzzerPin);
  }

  // -------- SERIAL OUTPUT FOR THINGSPEAK --------
  Serial.print("T:");
  Serial.println(temperature);

  Serial.print("H:");
  Serial.println(humidity);

  Serial.print("L:");
  Serial.println(sensorValue);

  Serial.print("W:");
  Serial.println(waterPercent);

  delay(200);
}



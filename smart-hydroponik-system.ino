#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL64P1e0hyR"
#define BLYNK_TEMPLATE_NAME "IoT Hydroponik"
#define BLYNK_AUTH_TOKEN "k2H5FWvzrwPtJ67LUBKOE36mM9-pHu7F"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>

char ssid[] = "coldspot";
char pass[] = "angka1sampai8";

#define ONE_WIRE_BUS 2
#define TDS_PIN 34

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

LiquidCrystal_I2C lcd(0x27, 16, 2);
BlynkTimer timer;

void sendSensorData() {
  sensors.requestTemperatures(); 
  float tempC = sensors.getTempCByIndex(0);
  int tds = analogRead(TDS_PIN);

  if (tempC == DEVICE_DISCONNECTED_C) {
    Serial.println("Gagal membaca dari sensor DS18B20!");
    lcd.setCursor(0, 0);
    lcd.print("Gagal baca Suhu!");
    return;
  }

  Serial.print("Suhu: ");
  Serial.print(tempC);
  Serial.print(" °C | TDS: ");
  Serial.println(tds);

  lcd.setCursor(0, 0);
  lcd.print("Suhu: ");
  lcd.print(tempC, 1);
  lcd.print((char)223);
  lcd.print("C    ");

  lcd.setCursor(0, 1);
  lcd.print("TDS : ");
  lcd.print(tds);
  lcd.print("        "); 

  Blynk.virtualWrite(V0, tempC);
  Blynk.virtualWrite(V1, tds);
}

void setup() {
  Serial.begin(9600);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Koneksi WiFi...");
  
  sensors.begin();
  pinMode(TDS_PIN, INPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Terkoneksi!");
  delay(1500);
  lcd.clear();

  timer.setInterval(2000L, sendSensorData);
}

void loop() {
  Blynk.run();
  timer.run();
}
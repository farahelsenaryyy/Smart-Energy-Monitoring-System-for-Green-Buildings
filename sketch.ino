#include "DHT.h"

// -------- PIN MAP --------
#define DHTPIN 32
#define DHTTYPE DHT22

#define LDR_A 34
#define LDR_D 26

#define POT_PIN 35

#define PIR_PIN 27

#define LED_PIN 18

#define RGB_R 23
#define RGB_G 22
#define RGB_B 21

#define VOLT_PIN 36
#define CURR_PIN 39

// -------- SENSOR SETUP --------
DHT dht(DHTPIN, DHTTYPE);

// -------- VARIABLES --------
float voltage = 0;
float current = 0;
float power = 0;

void setup() {

  Serial.begin(115200);

  dht.begin();

  pinMode(LDR_D, INPUT);
  pinMode(PIR_PIN, INPUT);

  pinMode(LED_PIN, OUTPUT);

  pinMode(RGB_R, OUTPUT);
  pinMode(RGB_G, OUTPUT);
  pinMode(RGB_B, OUTPUT);

  Serial.println("SMART ENERGY MONITORING SYSTEM STARTED");
}

void loop() {

  // ---------- TEMPERATURE ----------
  float temperature = dht.readTemperature();

  if (!isnan(temperature)) {
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");
  }

  // ---------- LDR ----------
  int lightAnalog = analogRead(LDR_A);
  int lightDigital = digitalRead(LDR_D);

  Serial.print("Light Analog: ");
  Serial.println(lightAnalog);

  // ---------- POTENTIOMETER ----------
  int potValue = analogRead(POT_PIN);
  int brightness = map(potValue, 0, 4095, 0, 255);

  Serial.print("Potentiometer: ");
  Serial.println(potValue);

  // ---------- LED CONTROL ----------
  if (lightDigital == LOW) {

    // Room is dark → control brightness
    analogWrite(LED_PIN, brightness);
    Serial.println("Room Dark -> LED brightness controlled");

  } else {

    // Room is bright → LED OFF
    analogWrite(LED_PIN, 0);
    Serial.println("Room Bright -> LED OFF");

  }

  // ---------- PIR MOTION ----------
  int motion = digitalRead(PIR_PIN);

  if (motion == HIGH) {

    Serial.println("Motion Detected!");

    // RED
    digitalWrite(RGB_R, LOW);
    digitalWrite(RGB_G, HIGH);
    digitalWrite(RGB_B, HIGH);
    delay(1000);

    //Green
    digitalWrite(RGB_R, HIGH);
    digitalWrite(RGB_G, LOW);
    digitalWrite(RGB_B, HIGH);
    delay(1000);
    //BLUE
    digitalWrite(RGB_R, HIGH);
    digitalWrite(RGB_G, HIGH);
    digitalWrite(RGB_B, LOW);
    delay(1000);
    // TURN OFF
    digitalWrite(RGB_R, HIGH);
    digitalWrite(RGB_G, HIGH);
    digitalWrite(RGB_B, HIGH);
  }

  // ---------- VOLTAGE SENSOR ----------
  int voltRaw = analogRead(VOLT_PIN);

  voltage = voltRaw * (3.3 / 4095.0) * 5;

  Serial.print("Voltage: ");
  Serial.print(voltage);
  Serial.println(" V");

  // ---------- CURRENT SENSOR ----------
  int currRaw = analogRead(CURR_PIN);

  current = currRaw * (3.3 / 4095.0);

  Serial.print("Current: ");
  Serial.print(current);
  Serial.println(" A");

  // ---------- POWER ----------
  power = voltage * current;

  Serial.print("Power: ");
  Serial.print(power);
  Serial.println(" W");

  Serial.println("---------------------------");

  delay(2000);
}

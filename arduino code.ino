#include <DHT.h>
#include <LiquidCrystal.h>

// LCD connections: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Pin Definitions
#define DHTPIN A4
#define DHTTYPE DHT11
#define GAS_PIN A0
#define SOIL_PIN A1
#define SOUND_PIN A2
#define LDR_PIN A3
#define IR_PIN 6
#define BUZZER 7
#define RED_LED 8
#define GREEN_LED 9

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  lcd.begin(16, 2);

  pinMode(IR_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  lcd.print("System Starting...");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Read sensor values
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  int gasVal = analogRead(GAS_PIN);
  int soilVal = analogRead(SOIL_PIN);
  int soundVal = analogRead(SOUND_PIN);
  int ldrVal = analogRead(LDR_PIN);
  bool motion = digitalRead(IR_PIN);

  // LCD Row 1: Temperature and Humidity
  lcd.setCursor(0, 0);
  lcd.print("T:"); lcd.print(temp); lcd.print((char)223); lcd.print("C");
  lcd.print(" H:"); lcd.print(hum); lcd.print("%");

  // === Green LED Logic ===
  if (ldrVal > 700) {
    digitalWrite(GREEN_LED, LOW);  // It's dark
  } else {
    digitalWrite(GREEN_LED, HIGH);   // It's bright
  }

  // === Intruder Detection (Only in dark) ===
  if ((motion && ldrVal > 700) || (soundVal > 500 && ldrVal > 700)) {
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, HIGH);
    
  } else {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, LOW);
    lcd.setCursor(0, 1);
    lcd.print("INTRUDER ALERT!");
    Serial.println("ALERT:INTRUDER");
  }

  // === Soil Dryness Alert ===
  if (soilVal > 600) {
    lcd.setCursor(0, 1);
    lcd.print("Soil Dry - Water!");
    Serial.println("SEND:SOIL");
  }

  // === Gas Leak Detection ===
  if (gasVal > 250) {
    lcd.setCursor(0, 1);
    lcd.print("GAS DETECTED!     ");
    Serial.println("SEND:GAS");
  }

  delay(2000); // Delay for display visibility
  lcd.clear();
}

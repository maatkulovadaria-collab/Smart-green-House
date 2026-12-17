#include "DHT.h"

#define SOIL_PIN A0
#define DHT_PIN 2
#define PUMP_LED 3
#define GREEN_LED 4

DHT dht(DHT_PIN, DHT22);

void setup() {
  Serial.begin(9600);

  pinMode(PUMP_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  dht.begin();
}

void loop() {
  int soilDryness = analogRead(SOIL_PIN);
  float temperature = dht.readTemperature();

  Serial.print("Soil Dryness: ");
  Serial.println(soilDryness);

  if (isnan(temperature)) {
    digitalWrite(PUMP_LED, LOW);
    digitalWrite(GREEN_LED, LOW);
    Serial.println("DHT22 sensor error!");
  } else {
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    if (soilDryness > 512 || temperature > 30) {
      digitalWrite(PUMP_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);
      Serial.println("Pump: ON");
    } else {
 digitalWrite(PUMP_LED, LOW);
      digitalWrite(GREEN_LED, HIGH);
      Serial.println("Pump: OFF");
    }
  }

  Serial.println("----------------");
  delay(1500);
}

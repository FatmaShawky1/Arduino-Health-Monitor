#include <OneWire.h>
#include <DallasTemperature.h>

#define pulsePin A0
#define tempPin 2
#define redLED 8
#define buzzer 9

OneWire oneWire(tempPin);
DallasTemperature sensors(&oneWire);

int pulseValue = 0;
int threshold = 300;

void setup() {
  Serial.begin(9600);

  sensors.begin();

  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  digitalWrite(redLED, LOW);
  digitalWrite(buzzer, LOW);
}

void loop() {
  pulseValue = analogRead(pulsePin);

  sensors.requestTemperatures();

  float temperature =
    sensors.getTempCByIndex(0);

  Serial.print("Pulse Sensor: ");
  Serial.println(pulseValue);

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  if (pulseValue > threshold ||
      temperature >= 38.0) {

    digitalWrite(redLED, HIGH);
    digitalWrite(buzzer, HIGH);

    Serial.println("WARNING!");

  } else {

    digitalWrite(redLED, LOW);
    digitalWrite(buzzer, LOW);

    Serial.println("Normal");
  }

  Serial.println("----------------");

  delay(1000);
}
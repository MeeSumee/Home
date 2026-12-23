#include <SoftwareSerial.h>
#include <DHT.h>
// DHT11 data on D2
DHT dht(2, DHT11);
// RX, TX: shield jumpers on D4/D5
SoftwareSerial esp(4, 5);

void setup() { 
  dht.begin();
  esp.begin(9600);
  Serial.begin(9600);
}

// Send data from arduino to esp via serial data pins
void loop() {
  float t = dht.readTemperature(), h = dht.readHumidity();
  Serial.print("T:"); Serial.print(t); Serial.print("H:"); Serial.print(h);
  if (!isnan(t) && !isnan(h)) {
    esp.print("T:"); esp.print(t, 0);
    esp.print(",H:"); esp.println(h, 0);
  }
  delay(5000);
}
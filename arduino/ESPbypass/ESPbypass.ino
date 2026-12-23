#include <SoftwareSerial.h>
SoftwareSerial esp(4, 5);

# This is sadly the fastest speed with stable flashing
void setup() {
    Serial.begin(19200);
    esp.begin(19200);
}

void loop() {
    while (Serial.available()) esp.write(Serial.read());
    while (esp.available()) Serial.write(esp.read());
}

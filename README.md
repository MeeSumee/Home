# Home Configuration
This repository consists of Home Assistant OS (HAOS) base configuration files, Arduino sketches, and ESPhome configuration files.

There are also some guides on how I got to this point.

## Motivation
Formerly I ran Home Assistant via Docker on NixOS as Verdure. It created complications when integrating Matter-over-Thread as a separate Matter Docker Container must be run, Zigbee needed to be passed through, a separate OpenThread Border Router had to be running alongside, and overall my dependency on running multiple services on Verdure grew less as I can easily migrate Vaultwarden & 2FAuth to Greenery. This meant setting up HAOS on Verdure is trivial.

HAOS is currently setup mostly via the UI, however, I am meaning to bring more of it to configurable YAML that can be placed on this repository. I also intend to keep configuration files for any microcontrollers used in my smart home.

## Hardware
- HAOS: Raspberry Pi 4 Model B (Verdure)
- ESPHome: ESP12-S on an OSOYOO UART WiFi Shield V1.3
- Sensor Loggers: Arduino Uno (ATMega328P)
- Zigbee Router: Sonoff Dongle Lite MG21
- Thread Router: Seeed Studio XIAO-ESP32-C6
- Smart Plugs: Shelly Plug Gen 4, Third Reality Gen 3, IKEA Inspelning
- Smart Lights: IKEA Tradfri E26
- Air Quality Monitor: IKEA Alpstuga
- More to come as I advance to being a more civilized person.

## Setting up ESPs
For using the ESP32-C6 (or any Thread-compatible microcontroller really) as a OpenThread Border Router, I followed this [amazing Home Assistant thread](https://community.home-assistant.io/t/make-your-own-thread-border-router-for-just-5/962780) with a lot of people providing their experience in the setup process.
- Note that when you use [ESPhome flasher](https://web.esphome.io/), it'd hang when the flash is complete as it expects the device to be "booted" to ESPhome when in reality its running its OpenThread firmware.
- If you're flashing on linux and it throws a write access error, run the following command:
```bash
sudo setfacl -m u:$USER:rw /dev/ttyACM0 # Or whatever serial device path it is (ls -la /dev/serial/by-id)
```

For flashing an ESP-12S in my wild circumstance of having them on a UART board integrated to an Arduino, below is a dropdown for the full guide:
<details>
<summary>Guide</summary>
<br>

- Setup your ESP HAT with the following jumpers installed as shown

<p align="center">
    <img src="assets/ESPJumpers.png" alt="ESPJumperLayout" width="400">
</p>

- Attach the HAT on the Arduino and connect to your PC via a USB Cable.
- Flash the Arduino with the `arduino/ESPbypass/ESPbypass.ino` sketch:
```cpp
// Remember to install the core arduino library
#include <SoftwareSerial.h>
SoftwareSerial esp(4, 5);

// You might be able to flash at a faster baud rate if it doesn't throw errors
void setup() {
    Serial.begin(19200);
    esp.begin(19200);
}

void loop() {
    while (Serial.available()) esp.write(Serial.read());
    while (esp.available()) Serial.write(esp.read());
}
```

- Once flashed, hold KEY and tap RST on the HAT, a blue LED should blink briefly.
- Run esptool to flash the firmware of your choice:
```bash
# Replace ACM0 with where the serial device communicates
# baud rate is the same as the arduino program!
esptool --port /dev/ttyACM0 --baud 19200 --before no-reset --after no-reset --no-stub write-flash --no-compress 0x0 /path/to/firmware.bin
```

- Once esptool reports that the flash is complete, press RST to restart the ESP module and it should run your ESPHome firmware.
- You can load your own Arduino program afterwards that communicates with ESPHome. An example would be a DHT11 sensor in this repository.
</details>

## Licensing
MIT unless explicitly mentioned.
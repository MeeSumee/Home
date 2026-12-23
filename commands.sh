# THIS IS NOT A SCRIPT, JUST A NICE PLACE TO PUT COMMANDS FOR FLASHING ESP-12S IN A STUPID WAY, ARRRGGHH

# LEARN WHERE YOUR SERIAL DEVICE IS
ls -la /dev/serial/by-id

# PUT THE DAMNED SERIAL DEVICE
sudo setfacl -m u:$USER:rw /dev/ttyACM0

# COMPILE AND UPLOAD TO THE ARDUINO USING ARDUINO-CLI
arduino-cli compile --fqbn arduino:avr:uno -u -p /dev/ttyACM0 DHT11.ino

# OBSERVE THE SERIAL BUS
screen /dev/ttyACM0 19200

# FLASH THE ESP-12S USING ESPTOOL WITH NO STUB, NO COMPRESSION
esptool --port /dev/ttyACM0 --baud 19200 --before no-reset --after no-reset --no-stub write-flash --no-compress 0x0 firmware.bin

## Transmitter

```
arduino-cli compile --upload -p /dev/cu.usbserialXXXX --fqbn arduino:avr:nano:cpu=atmega328old Transmitter
```

## Receiver

```
arduino-cli compile --upload -p /dev/cu.usbserialXXXX --fqbn arduino:avr:nano:cpu=atmega328old --library ~/Library/Arduino15/libraries/Servo Receiver
```
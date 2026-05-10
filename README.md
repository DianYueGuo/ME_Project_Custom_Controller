## Transmitter

```
arduino-cli compile --upload -p /dev/cu.usbserialXXXX --fqbn arduino:avr:nano:cpu=atmega328old --libraries libraries Transmitter
```

## Receiver

```
arduino-cli compile --upload -p /dev/cu.usbserialXXXX --fqbn arduino:avr:nano:cpu=atmega328old --libraries libraries --library ~/Library/Arduino15/libraries/Servo Receiver
```
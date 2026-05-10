const int gate_toggle_pin = 3;
const int hc05_enable_pin = 2;

void setup() {
    pinMode(gate_toggle_pin, INPUT);
    pinMode(hc05_enable_pin, OUTPUT);

    digitalWrite(hc05_enable_pin, LOW);

    Serial.begin(9600);
}

void loop() {
    if(digitalRead(gate_toggle_pin) == HIGH) {
        Serial.write(1);
    }

    if(digitalRead(gate_toggle_pin) == LOW) {
        Serial.write(0);
    }

    delay(100);
}

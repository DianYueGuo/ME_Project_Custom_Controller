#include <Servo.h>
#include <ControlMsg.h>

const int gate_servo_pin = 12;
const int stricker_servo_pin = 3;
const int pitch_servo_pin = 4;
const int picker_servo_pin = 2;
const int hc05_enable_pin = A0;

Servo gateServo;

const int gate_servo_down_angle = 40;
const int gate_servo_back_angle = 80;

Servo strickerServo;

const int stricker_servo_neutral_angle = 90;
const int stricker_servo_strike_angle = 0;

Servo pitchServo;
Servo pickerServo;

const int STICK_CENTER_VALUE = 512;
const int STICK_DEADBAND = 20;
const int STICK_AXIS_MAX = 511;
const int MOTOR_COMMAND_MAX = 200;
const float MOTOR_PROFILE_CORNER_INPUT_RATIO = 0.95f;
const float MOTOR_PROFILE_CORNER_OUTPUT_RATIO = 0.6f;
const unsigned long CONTROL_PACKET_TIMEOUT_MS = 300;

const byte MOTOR_LEFT_PWM_PIN = 5;
const byte MOTOR_LEFT_IN2_PIN = 6;
const byte MOTOR_LEFT_IN1_PIN = 7;
const byte MOTOR_STBY_PIN = 8;
const byte MOTOR_RIGHT_IN1_PIN = 9;
const byte MOTOR_RIGHT_IN2_PIN = 10;
const byte MOTOR_RIGHT_PWM_PIN = 11;

void driveMotor(byte pwmPin, byte in1Pin, byte in2Pin, int command) {
    const int speed = constrain(abs(command), 0, MOTOR_COMMAND_MAX);

    if (command > 0) {
    digitalWrite(in1Pin, HIGH);
    digitalWrite(in2Pin, LOW);
    } else if (command < 0) {
    digitalWrite(in1Pin, LOW);
    digitalWrite(in2Pin, HIGH);
    } else {
    digitalWrite(in1Pin, LOW);
    digitalWrite(in2Pin, LOW);
    }

    analogWrite(pwmPin, speed);
}

int applyStickDeadband(int value) {
    if (abs(value) <= STICK_DEADBAND) {
        return 0;
    }

    return value;
}

int applyMotorProfile(int value) {
    const int centeredValue = applyStickDeadband(value);

    if (centeredValue == 0) {
        return 0;
    }

    const int direction = centeredValue > 0 ? 1 : -1;
    const int inputMagnitude = constrain(abs(centeredValue), 0, STICK_AXIS_MAX);
    const int cornerInput = constrain(
        (int)(STICK_AXIS_MAX * MOTOR_PROFILE_CORNER_INPUT_RATIO + 0.5f),
        1,
        STICK_AXIS_MAX - 1
    );
    const int cornerOutput = constrain(
        (int)(MOTOR_COMMAND_MAX * MOTOR_PROFILE_CORNER_OUTPUT_RATIO + 0.5f),
        0,
        MOTOR_COMMAND_MAX
    );
    int profiledSpeed;

    if (inputMagnitude <= cornerInput) {
        profiledSpeed = (long)inputMagnitude * cornerOutput / cornerInput;
    } else {
        profiledSpeed = cornerOutput +
            (long)(inputMagnitude - cornerInput) * (MOTOR_COMMAND_MAX - cornerOutput) /
            (STICK_AXIS_MAX - cornerInput);
    }

    return direction * profiledSpeed;
}

void applyMotorControl(uint16_t stickX, uint16_t stickY) {
    const int turn = applyMotorProfile(stickX - STICK_CENTER_VALUE);
    const int throttle = applyMotorProfile(stickY - STICK_CENTER_VALUE);
    const int leftCommand = throttle + turn;
    const int rightCommand = throttle - turn;

    driveMotor(MOTOR_LEFT_PWM_PIN, MOTOR_LEFT_IN1_PIN, MOTOR_LEFT_IN2_PIN, leftCommand);
    driveMotor(MOTOR_RIGHT_PWM_PIN, MOTOR_RIGHT_IN1_PIN, MOTOR_RIGHT_IN2_PIN, rightCommand);
}

void attachServos() {
    if (!gateServo.attached()) {
        gateServo.attach(gate_servo_pin);
    }

    if (!strickerServo.attached()) {
        strickerServo.attach(stricker_servo_pin);
    }

    if (!pitchServo.attached()) {
        pitchServo.attach(pitch_servo_pin);
    }

    if (!pickerServo.attached()) {
        pickerServo.attach(picker_servo_pin);
    }
}

void applyControlPacket(const ControlPacket& packet) {
    byte control_byte = packet.binary_states;

    if (control_byte & CONTROL_MSG_GATE_TOGGLE) {
        gateServo.write(gate_servo_down_angle);
    } else {
        gateServo.write(gate_servo_back_angle);
    }

    if (control_byte & CONTROL_MSG_GATE_STRICKER) {
        strickerServo.write(stricker_servo_strike_angle);
    } else {
        strickerServo.write(stricker_servo_neutral_angle);
    }

    byte pitch_angle = packet.pitch_angle;
    pitchServo.write(pitch_angle);

    byte picker_angle = packet.picker_angle;
    pickerServo.write(picker_angle);

    uint16_t stickX = packet.stickX;
    uint16_t stickY = packet.stickY;
    applyMotorControl(stickX, stickY);
}

void stopMotors() {
    driveMotor(MOTOR_LEFT_PWM_PIN, MOTOR_LEFT_IN1_PIN, MOTOR_LEFT_IN2_PIN, 0);
    driveMotor(MOTOR_RIGHT_PWM_PIN, MOTOR_RIGHT_IN1_PIN, MOTOR_RIGHT_IN2_PIN, 0);
}

void setupMotorDriver() {
    pinMode(MOTOR_LEFT_PWM_PIN, OUTPUT);
    pinMode(MOTOR_LEFT_IN2_PIN, OUTPUT);
    pinMode(MOTOR_LEFT_IN1_PIN, OUTPUT);
    pinMode(MOTOR_STBY_PIN, OUTPUT);
    pinMode(MOTOR_RIGHT_IN1_PIN, OUTPUT);
    pinMode(MOTOR_RIGHT_IN2_PIN, OUTPUT);
    pinMode(MOTOR_RIGHT_PWM_PIN, OUTPUT);

    digitalWrite(MOTOR_STBY_PIN, HIGH);
    stopMotors();
}

void setup() {
    Serial.begin(9600);

    pinMode(hc05_enable_pin, OUTPUT);
    digitalWrite(hc05_enable_pin, LOW);

    setupMotorDriver();
}

void loop() {
    static ControlPacket packet = { 0x00 };
    static byte packet_index = 0;
    static bool receiving_packet = false;
    static unsigned long last_valid_packet_millis = 0;
    static bool motors_failsafe_stopped = true;
    byte* packet_bytes = (byte*)&packet;

    if (!motors_failsafe_stopped && millis() - last_valid_packet_millis > CONTROL_PACKET_TIMEOUT_MS) {
        stopMotors();
        motors_failsafe_stopped = true;
    }

    if (Serial.available() > 0) {
        byte incoming_byte = (byte)Serial.read();

        if (!receiving_packet) {
            if (incoming_byte == CONTROL_MSG_START_BYTE) {
                receiving_packet = true;
                packet_index = 0;
            }

            return;
        }

        packet_bytes[packet_index] = incoming_byte;
        packet_index++;

        if (packet_index >= sizeof(ControlPacket)) {
            receiving_packet = false;
            packet_index = 0;

            if (!isControlPacketValid(packet)) {
                return;
            }

            attachServos();
            applyControlPacket(packet);
            last_valid_packet_millis = millis();
            motors_failsafe_stopped = false;
        }
    }
}

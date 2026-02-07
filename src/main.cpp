#include <Arduino.h>
#include <gripper.h>
#include <avr/wdt.h>

#define PWM_PIN 2
#define DIR_PIN 3

Gripper gripper;
void reset_peripherals() {
    digitalWrite(PWM_PIN,LOW);
    digitalWrite(DIR_PIN,LOW);
}

void reset_arduino() {
    wdt_disable();
    wdt_enable(WDTO_15MS);
    while (1) {}
}

void setup() {
    pinMode(PWM_PIN,OUTPUT);
    pinMode(DIR_PIN,OUTPUT);



    reset_peripherals();

    Serial.begin(115200);
    while (!Serial)
        ;
}

void loop() {
    if (Serial.available() <= 0) {
        return;
    }

    int command = Serial.readStringUntil('\n').toInt();
    switch (command) {
    case 1:
        gripper.openJaws();
        break;
    case -1:
        gripper.closeJaws();
        break;
    case 100:
        // RESET motors
        reset_peripherals();
        break;
    case 1000:
        reset_arduino();
        break;
    default:
        break;
    }
}
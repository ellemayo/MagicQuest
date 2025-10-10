#ifndef SERVO_CONTROL_H
#define SERVO_CONTROL_H

#include <ESP32Servo.h>
#define SERVO_PIN 18

extern Servo myservo;  // create servo object to control a servo
extern int servo_pos;    // variable to store the servo position

void setup_servo();
bool toggle_lid();

#endif
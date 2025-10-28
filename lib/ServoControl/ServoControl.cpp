

#include <ServoControl.h>

int servo_pos = 180;
Servo myservo;  // create servo object to control a servo

void setup_servo() {
  // Connect Servo
	// Allow allocation of all timers
	ESP32PWM::allocateTimer(0);
	ESP32PWM::allocateTimer(1);
	ESP32PWM::allocateTimer(2);
	ESP32PWM::allocateTimer(3);
  myservo.setPeriodHertz(50);    // standard 50 hz servo
  myservo.attach(SERVO_PIN);  // attaches the servo on pin 18 to the servo object
  myservo.write(servo_pos);
}

bool toggle_lid() {
  if (servo_pos == 0) {
    // Lid is closed, open it
    for (servo_pos = 0; servo_pos < 180; servo_pos += 1) { // goes from 0 degrees to 180 degrees
      // in steps of 1 degree
      Serial.println(servo_pos);
      myservo.write(servo_pos);              // tell servo to go to position in variable 'pos'
      delay(15);                       // waits 15 ms for the servo to reach the position
    }
    servo_pos = 180; // Ensure we end at exactly 180
  } else {
    // Lid is open, close it
    for (servo_pos = 180; servo_pos > 0; servo_pos -= 1) { // goes from 180 degrees to 0 degrees
      Serial.println(servo_pos);
      myservo.write(servo_pos);              // tell servo to go to position in variable 'pos'
      delay(15);                       // waits 15 ms for the servo to reach the position
    }
    servo_pos = 0; // Ensure we end at exactly 0
  }
  
  return false;
}
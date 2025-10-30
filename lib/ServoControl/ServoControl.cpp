

#include <ServoControl.h>
#include <LEDControl.h>

int servo_pos = 180;
Servo myservo;  // create servo object to control a servo
bool lid_is_open = false; // track lid state (starts closed at position 180)
unsigned long last_lid_open_time = 0; // track when lid was opened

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
    lid_is_open = false; // Position 180 is closed
  } else {
    // Lid is open (or at position 180), close it (move to 0)
    for (servo_pos = 180; servo_pos > 0; servo_pos -= 1) { // goes from 180 degrees to 0 degrees
      Serial.println(servo_pos);
      myservo.write(servo_pos);              // tell servo to go to position in variable 'pos'
      delay(15);                       // waits 15 ms for the servo to reach the position
    }
    servo_pos = 0; // Ensure we end at exactly 0
    lid_is_open = true; // Position 0 is open
    last_lid_open_time = millis(); // Record when we opened the lid
  }
  
  return lid_is_open;
}

// Check if lid should auto-close and turn off lights
void check_auto_close() {
  if (lid_is_open && (millis() - last_lid_open_time >= AUTO_CLOSE_TIMEOUT)) {
    Serial.println("Auto-closing lid after inactivity timeout");
    // Close the lid first (move from 0 to 180)
    for (servo_pos = 0; servo_pos < 180; servo_pos += 1) {
      Serial.println(servo_pos);
      myservo.write(servo_pos);
      delay(15);
    }
    servo_pos = 180;
    lid_is_open = false;
    
    // Now fade out the LEDs after lid is closed
    delay(100); // Small pause after lid closes
    fade_out_leds();
  }
}
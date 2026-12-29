// Arduino IDE Code: uploaded to an Arduino Uno
// This code rotates a TowerPro MG996R Servo Motor in a 120 degree arc from 150 to 30 degree thereby controlling the position of a 3W spotlight.
// A Python Streamlit interface sends the total time of traversal under "A" for Automated Control. It also allows sending "M" for Manually controlling the motor and hence the spotlight using a potentiometer knob

#include <Servo.h>

// Create a servo object to control the MG996R
Servo myServo;  

// Define hardware pin allocations
const int potPin = A0;   // Potentiometer signal connected to Analog Pin 0
const int servoPin = 9;  // Servo PWM control wire connected to Digital Pin 9

int potValue = 0;        // Variable to store the raw value from the potentiometer
int servoAngle = 0;      // Variable to store the scaled angle for the servo

int lastAngle = -1;

String option = "";
int i = 150;

void resetToStartAngle() {
  Serial.println("Resetting servo to start angle");

  // Step smoothly toward 150 from either direction without overshooting
  while (i < 150) {
    i = min(i + 5, 150);
    myServo.write(i);
    delay(100);
  }
  while (i > 150) {
    i = max(i - 5, 150);
    myServo.write(i);
    delay(100);
  }

  i = 150;
  myServo.write(i);
  Serial.println("Servo reset to start angle");
}

void setup() {
  // Attach the servo object to its physical control pin
  Serial.begin(9600);
  myServo.attach(servoPin);
  i = 150;
  myServo.write(i);
}

void loop() {
  Serial.println("Enter traversal option");
  
  // handles Serial timeout concerns
  while (Serial.available() == 0) {}
  // don't proceed below till no bytes arrives
  
  // accept 'A'/'M' from serial monitor
  option = Serial.readStringUntil('\n');
  option.trim();


  while ((option == "A") || (option == "M")) {
    if (option == "A") {
      Serial.println("You are in Automated Traversal block");
      while (true) {
        Serial.println("Enter traversal time:");
        while (Serial.available() == 0) {}

        int total_time_secs = Serial.readStringUntil('\n').toInt();

        if (total_time_secs < 1) total_time_secs = 1;
        // for values negative & 0(<=0)

        // 150 -> 30 is 120 degrees of traversal
        float custom_delay = (total_time_secs * 1000.0f) / 120.0f;
        Serial.print("Total traversal time: ");
        Serial.println(total_time_secs);

        // resetting servo back to 150
        resetToStartAngle();

        // adding delay of 2s before actual spot light rotation
        delay(2000);

        // actual spot light rot. (150 down to 30)
        for (int angle = 150; angle >= 30; angle--) {
          myServo.write(angle);
          delay(custom_delay);
        }
        i = 30;
        Serial.println("Traversal done");

        Serial.println("------------------");
        Serial.println("Enter your traversal option");
        while (Serial.available() == 0) {}
          
        option = Serial.readStringUntil('\n');
        option.trim();

        if (option == "M" || option == "A") {
          break;
        }
      } // end of while
    } // end of Automated Traversal (if)

    // ensures any non-"A" text like newlines or an empty space = 1 char doesn't execute below block
    else if (option == "M") {
      Serial.println("You are in Manual Traversal block");

      // resetting servo back to 150
      resetToStartAngle();

      // adding delay of 2s before you manually control the servo through the pot.
      delay(2000);

      while (true) {
        potValue = analogRead(potPin);
        servoAngle = map(potValue, 0, 1023, 30, 150);
        // 150 is left, 30 is right
        // 1023 is left, 0 is right
        
        if (servoAngle != lastAngle) {
          myServo.write(servoAngle);
          lastAngle = servoAngle;
          i = servoAngle; // Keep 'i' synced with current position

          // a better option would be to reset the potentiometer to 150 to ensure servo doesn't sweep at all
          // as it would be at it's intended position
        }
        // Serial.println(servoAngle);
        if (Serial.available() > 0) {
          option = Serial.readStringUntil('\n');
          option.trim();

          if (option == "A")
            break;
        }
        
        delay(20);
      } // end of while block
    } // end of else Manual Traversal block
  }
}


#include <Servo.h>

Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;

String inputString = "";

void setup() {
  Serial.begin(115200);

  servo1.attach(9);
  servo2.attach(10);
  servo3.attach(5);
  servo4.attach(6);

  servo1.write(90);
  servo2.write(90);
  servo3.write(90);
  servo4.write(90);

  inputString.reserve(50);

  Serial.println("Kinetix Arduino Ready");
}

void loop() {
  while (Serial.available()) {
    char incomingChar = Serial.read();

    if (incomingChar == '\n') {
      int angles[4];
      int startIndex = 0;
      bool valid = true;

      for (int i = 0; i < 4; i++) {
        int commaIndex = inputString.indexOf(',', startIndex);

        if (i < 3 && commaIndex == -1) {
          valid = false;
          break;
        }

        if (i == 3 && commaIndex != -1) {
          valid = false;
          break;
        }

        String value;

        if (i < 3) {
          value = inputString.substring(startIndex, commaIndex);
          startIndex = commaIndex + 1;
        } else {
          value = inputString.substring(startIndex);
        }

        if (value.length() == 0) {
          valid = false;
          break;
        }

        angles[i] = constrain(value.toInt(), 0, 180);
      }

      if (valid) {
        servo1.write(angles[0]);
        servo2.write(angles[1]);
        servo3.write(angles[2]);
        servo4.write(angles[3]);
      }

      inputString = "";
    }
    else if (incomingChar != '\r') {
      inputString += incomingChar;
    }
  }
}

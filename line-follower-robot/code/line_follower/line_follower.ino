#define IR_SENSOR_RIGHT 11
#define IR_SENSOR_LEFT 12
#define MOTOR_SPEED 180

// Right motor
int enableRightMotor = 6;
int rightMotorPin1 = 7;
int rightMotorPin2 = 8;

// Left motor
int enableLeftMotor = 5;
int leftMotorPin1 = 9;
int leftMotorPin2 = 10;

void setup() {
  // TT gear motors do not turn at very low PWM and are too fast to control at high PWM.
  // Raising the PWM frequency on D5/D6 (Timer0) to 7812.5 Hz gives controlled, slower motion.
  // Side effect: millis() and delay() run 8x fast (not used in this sketch).
  TCCR0B = TCCR0B & B11111000 | B00000010;

  pinMode(enableRightMotor, OUTPUT);
  pinMode(rightMotorPin1, OUTPUT);
  pinMode(rightMotorPin2, OUTPUT);
  pinMode(enableLeftMotor, OUTPUT);
  pinMode(leftMotorPin1, OUTPUT);
  pinMode(leftMotorPin2, OUTPUT);
  pinMode(IR_SENSOR_RIGHT, INPUT);
  pinMode(IR_SENSOR_LEFT, INPUT);

  rotateMotor(0, 0);
}

void loop() {
  int right = digitalRead(IR_SENSOR_RIGHT);  // HIGH = black line
  int left = digitalRead(IR_SENSOR_LEFT);

  if (right == LOW && left == LOW) {
    rotateMotor(MOTOR_SPEED, MOTOR_SPEED);    // straight
  } else if (right == HIGH && left == LOW) {
    rotateMotor(-MOTOR_SPEED, MOTOR_SPEED);   // turn right
  } else if (right == LOW && left == HIGH) {
    rotateMotor(MOTOR_SPEED, -MOTOR_SPEED);   // turn left
  } else {
    rotateMotor(0, 0);                        // both on black: stop
  }
}

void setMotor(int pin1, int pin2, int enablePin, int speed) {
  digitalWrite(pin1, speed > 0 ? HIGH : LOW);
  digitalWrite(pin2, speed < 0 ? HIGH : LOW);
  analogWrite(enablePin, abs(speed));
}

void rotateMotor(int rightSpeed, int leftSpeed) {
  setMotor(rightMotorPin1, rightMotorPin2, enableRightMotor, rightSpeed);
  setMotor(leftMotorPin1, leftMotorPin2, enableLeftMotor, leftSpeed);
}

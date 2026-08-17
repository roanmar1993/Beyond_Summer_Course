/*
 ============================================================
 AUTONOMOUS OBSTACLE AVOIDING ROBOT CAR
 SENSOR SHIELD V5.0 + L298N
 ============================================================

 Hardware:
 - Arduino UNO
 - Sensor Shield V5.0
 - L298N Motor Driver
 - 2 DC Motors
 - HC-SR04 Ultrasonic Sensor
 - Servo Motor
 - Optional 16x2 I2C LCD

 ------------------------------------------------------------
 HOW THE ROBOT WORKS
 ------------------------------------------------------------

 1. The robot drives forward.
 2. The ultrasonic sensor measures the distance ahead.
 3. If an obstacle is detected:
      - The robot stops.
      - The robot moves backward.
      - The servo looks left.
      - The ultrasonic sensor measures the left side.
      - The servo returns to center.
      - The servo looks right.
      - The ultrasonic sensor measures the right side.
      - The servo returns to center.
      - The robot compares both distances.
      - The robot turns toward the side with more free space.
 4. The robot continues moving forward.

 ------------------------------------------------------------
 SENSOR SHIELD PIN MAP
 ------------------------------------------------------------

 HC-SR04:
 TRIG  -> D2
 ECHO  -> D7

 Servo:
 Signal -> D9

 L298N:
 Left_A  -> D10
 Left_B  -> D11
 SpeedA  -> D6

 Right_A -> D12
 Right_B -> D13
 SpeedB  -> D5

 LCD I2C:
 SDA -> A4
 SCL -> A5

 IMPORTANT:
 L298N GND and Arduino/Sensor Shield GND must be common.

 ============================================================
*/


#include <Servo.h>
#include <Wire.h>
#include <Adafruit_LiquidCrystal.h>


// ============================================================
//                    STUDENT SETTINGS
// ============================================================


// ------------------------------------------------------------
// LCD DISPLAY
// ------------------------------------------------------------
//
// true  = LCD enabled
// false = LCD disabled
//
const bool USE_LCD = true;


// ------------------------------------------------------------
// MOTOR SPEED
// ------------------------------------------------------------
//
// Range:
// 0 - 255
//
// Recommended:
// 100 - 255
//
// 0   = stopped
// 100 = slow
// 180 = medium
// 255 = maximum PWM output
//
const int MOTOR_SPEED = 200;


// ------------------------------------------------------------
// OBSTACLE DETECTION DISTANCE
// ------------------------------------------------------------
//
// Unit:
// centimeters
//
// HC-SR04 typical range:
// approximately 2 - 400 cm
//
// Recommended robot range:
// 15 - 100 cm
//
// Examples:
// 20 cm = reacts very close
// 40 cm = normal
// 70 cm = reacts earlier
//
const int OBSTACLE_DISTANCE = 40;


// ------------------------------------------------------------
// SERVO CENTER
// ------------------------------------------------------------
//
// Range:
// 0 - 180 degrees
//
// Recommended:
// 80 - 100 degrees
//
const int SERVO_CENTER = 90;


// ------------------------------------------------------------
// SERVO LEFT
// ------------------------------------------------------------
//
// Range:
// 0 - 180 degrees
//
// Recommended:
// 110 - 180 degrees
//
const int SERVO_LEFT = 180;


// ------------------------------------------------------------
// SERVO RIGHT
// ------------------------------------------------------------
//
// Range:
// 0 - 180 degrees
//
// Recommended:
// 0 - 70 degrees
//
const int SERVO_RIGHT = 0;


// ------------------------------------------------------------
// BACKWARD TIME
// ------------------------------------------------------------
//
// Unit:
// milliseconds
//
// Recommended:
// 200 - 1500 ms
//
const int BACK_TIME = 500;


// ------------------------------------------------------------
// TURN TIME
// ------------------------------------------------------------
//
// Unit:
// milliseconds
//
// Recommended:
// 200 - 1500 ms
//
const int TURN_TIME = 700;


// ------------------------------------------------------------
// SERVO WAIT TIME
// ------------------------------------------------------------
//
// Unit:
// milliseconds
//
// Recommended:
// 200 - 1000 ms
//
const int SERVO_WAIT_TIME = 500;


// ------------------------------------------------------------
// SENSOR UPDATE TIME
// ------------------------------------------------------------
//
// Unit:
// milliseconds
//
// Recommended:
// 100 - 500 ms
//
const int SENSOR_UPDATE_TIME = 150;


// ============================================================
//                    PIN CONNECTIONS
// ============================================================


// ------------------------------------------------------------
// HC-SR04 ULTRASONIC SENSOR
// ------------------------------------------------------------
//
// Sensor Shield:
//
// TRIG -> D2 Signal
// ECHO -> D7 Signal
//
const int trigPin = 2;
const int echoPin = 7;


// ------------------------------------------------------------
// LEFT MOTOR / L298N
// ------------------------------------------------------------
//
// Sensor Shield:
//
// D10 -> Left_A
// D11 -> Left_B
// D6  -> SpeedA
//
const int Left_A = 10;
const int Left_B = 11;
const int SpeedA = 6;


// ------------------------------------------------------------
// RIGHT MOTOR / L298N
// ------------------------------------------------------------
//
// Sensor Shield:
//
// D12 -> Right_A
// D13 -> Right_B
// D5  -> SpeedB
//
const int Right_A = 12;
const int Right_B = 13;
const int SpeedB = 5;


// ------------------------------------------------------------
// SERVO
// ------------------------------------------------------------
//
// Signal -> D9
//
const int servoPin = 9;


// ============================================================
//                       COMPONENTS
// ============================================================

Servo sensorServo;

Adafruit_LiquidCrystal lcd(0);


// ============================================================
//                    MEASURE DISTANCE
// ============================================================

long measureDistance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration =
    pulseIn(echoPin, HIGH, 30000);


  // If no echo is received, assume the obstacle is far away.
  if (duration == 0) {
    return 400;
  }


  /*
     DISTANCE CALCULATION

     Speed of sound:
     approximately 0.0343 cm per microsecond.

     The sound travels:

     SENSOR -> OBJECT -> SENSOR

     Therefore we divide by 2.
  */

  long distance =
    duration * 0.0343 / 2.0;


  return distance;
}


// ============================================================
//                       LCD DISPLAY
// ============================================================

void showLCD(
  long distance,
  int speedPWM,
  const char* message
) {

  if (!USE_LCD) {
    return;
  }


  int speedPercent =
    map(
      speedPWM,
      0,
      255,
      0,
      100
    );


  // First row
  lcd.setCursor(0, 0);

  lcd.print("DIST:");
  lcd.print(distance);
  lcd.print("cm      ");


  // Second row
  lcd.setCursor(0, 1);

  lcd.print(message);
  lcd.print(" ");
  lcd.print(speedPercent);
  lcd.print("%      ");
}


// ============================================================
//                       MOVE FORWARD
// ============================================================

void moveForward() {

  /*
     According to the Sensor Shield / L298N test wiring:

     Left motor forward:
     Left_A LOW
     Left_B HIGH

     Right motor forward:
     Right_A LOW
     Right_B HIGH
  */

  digitalWrite(Left_A, LOW);
  digitalWrite(Left_B, HIGH);

  digitalWrite(Right_A, LOW);
  digitalWrite(Right_B, HIGH);

  analogWrite(SpeedA, MOTOR_SPEED);
  analogWrite(SpeedB, MOTOR_SPEED);
}


// ============================================================
//                       MOVE BACKWARD
// ============================================================

void moveBackward() {

  digitalWrite(Left_A, HIGH);
  digitalWrite(Left_B, LOW);

  digitalWrite(Right_A, HIGH);
  digitalWrite(Right_B, LOW);

  analogWrite(SpeedA, MOTOR_SPEED);
  analogWrite(SpeedB, MOTOR_SPEED);
}


// ============================================================
//                         TURN LEFT
// ============================================================

void turnLeft() {

  /*
     Left motor backward
     Right motor forward
  */

  digitalWrite(Left_A, HIGH);
  digitalWrite(Left_B, LOW);

  digitalWrite(Right_A, LOW);
  digitalWrite(Right_B, HIGH);

  analogWrite(SpeedA, MOTOR_SPEED);
  analogWrite(SpeedB, MOTOR_SPEED);
}


// ============================================================
//                         TURN RIGHT
// ============================================================

void turnRight() {

  /*
     Left motor forward
     Right motor backward
  */

  digitalWrite(Left_A, LOW);
  digitalWrite(Left_B, HIGH);

  digitalWrite(Right_A, HIGH);
  digitalWrite(Right_B, LOW);

  analogWrite(SpeedA, MOTOR_SPEED);
  analogWrite(SpeedB, MOTOR_SPEED);
}


// ============================================================
//                         STOP MOTORS
// ============================================================

void stopMotors() {

  analogWrite(SpeedA, 0);
  analogWrite(SpeedB, 0);

  digitalWrite(Left_A, HIGH);
  digitalWrite(Left_B, HIGH);

  digitalWrite(Right_A, HIGH);
  digitalWrite(Right_B, HIGH);
}


// ============================================================
//                            SETUP
// ============================================================

void setup() {

  Serial.begin(9600);


  // ----------------------------------------------------------
  // ULTRASONIC SENSOR
  // ----------------------------------------------------------

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);


  // ----------------------------------------------------------
  // LEFT MOTOR
  // ----------------------------------------------------------

  pinMode(Left_A, OUTPUT);
  pinMode(Left_B, OUTPUT);
  pinMode(SpeedA, OUTPUT);


  // ----------------------------------------------------------
  // RIGHT MOTOR
  // ----------------------------------------------------------

  pinMode(Right_A, OUTPUT);
  pinMode(Right_B, OUTPUT);
  pinMode(SpeedB, OUTPUT);


  // ----------------------------------------------------------
  // SERVO
  // ----------------------------------------------------------

  sensorServo.attach(servoPin);

  sensorServo.write(SERVO_CENTER);


  // ----------------------------------------------------------
  // LCD
  // ----------------------------------------------------------

  if (USE_LCD) {

    lcd.begin(16, 2);

    lcd.setCursor(0, 0);
    lcd.print("ROBOT CAR       ");

    lcd.setCursor(0, 1);
    lcd.print("STARTING...     ");
  }


  stopMotors();

  delay(1500);
}


// ============================================================
//                         MAIN LOOP
// ============================================================

void loop() {

  // ----------------------------------------------------------
  // LOOK FORWARD
  // ----------------------------------------------------------

  sensorServo.write(SERVO_CENTER);

  delay(100);


  long frontDistance =
    measureDistance();


  Serial.print("Front Distance: ");
  Serial.print(frontDistance);
  Serial.println(" cm");


  // ==========================================================
  //                       PATH CLEAR
  // ==========================================================

  if (
    frontDistance >
    OBSTACLE_DISTANCE
  ) {

    moveForward();


    showLCD(
      frontDistance,
      MOTOR_SPEED,
      "FORWARD"
    );


    delay(SENSOR_UPDATE_TIME);

    return;
  }


  // ==========================================================
  //                    OBSTACLE DETECTED
  // ==========================================================

  Serial.println("OBSTACLE DETECTED");


  stopMotors();


  showLCD(
    frontDistance,
    0,
    "OBSTACLE"
  );


  delay(500);


  // ==========================================================
  //                       MOVE BACK
  // ==========================================================

  Serial.println("Moving backward");


  moveBackward();


  showLCD(
    frontDistance,
    MOTOR_SPEED,
    "BACK"
  );


  delay(BACK_TIME);


  stopMotors();


  delay(300);


  // ==========================================================
  //                        LOOK LEFT
  // ==========================================================

  Serial.println("Looking LEFT");


  sensorServo.write(SERVO_LEFT);


  if (USE_LCD) {

    lcd.setCursor(0, 0);
    lcd.print("SCANNING LEFT   ");

    lcd.setCursor(0, 1);
    lcd.print("PLEASE WAIT     ");
  }


  delay(SERVO_WAIT_TIME);


  long leftDistance =
    measureDistance();


  Serial.print("Left Distance: ");
  Serial.print(leftDistance);
  Serial.println(" cm");


  // ==========================================================
  //                    RETURN TO CENTER
  // ==========================================================

  Serial.println("Returning to CENTER");


  sensorServo.write(SERVO_CENTER);


  delay(SERVO_WAIT_TIME);


  // ==========================================================
  //                        LOOK RIGHT
  // ==========================================================

  Serial.println("Looking RIGHT");


  sensorServo.write(SERVO_RIGHT);


  if (USE_LCD) {

    lcd.setCursor(0, 0);
    lcd.print("SCANNING RIGHT  ");

    lcd.setCursor(0, 1);
    lcd.print("PLEASE WAIT     ");
  }


  delay(SERVO_WAIT_TIME);


  long rightDistance =
    measureDistance();


  Serial.print("Right Distance: ");
  Serial.print(rightDistance);
  Serial.println(" cm");


  // ==========================================================
  //                    RETURN TO CENTER
  // ==========================================================

  Serial.println("Returning to CENTER");


  sensorServo.write(SERVO_CENTER);


  delay(SERVO_WAIT_TIME);


  // ==========================================================
  //                  SHOW BOTH MEASUREMENTS
  // ==========================================================

  Serial.println("--------------------");

  Serial.print("LEFT = ");
  Serial.print(leftDistance);

  Serial.print(" cm | RIGHT = ");
  Serial.print(rightDistance);

  Serial.println(" cm");

  Serial.println("--------------------");


  if (USE_LCD) {

    lcd.setCursor(0, 0);

    lcd.print("L:");
    lcd.print(leftDistance);

    lcd.print(" R:");
    lcd.print(rightDistance);

    lcd.print("     ");


    lcd.setCursor(0, 1);

    lcd.print("DECIDING...     ");
  }


  delay(500);


  // ==========================================================
  //                    CHOOSE DIRECTION
  // ==========================================================

  if (
    leftDistance >
    rightDistance
  ) {

    Serial.println("Decision: TURN LEFT");


    if (USE_LCD) {

      lcd.setCursor(0, 1);

      lcd.print("TURN LEFT       ");
    }


    turnLeft();


    delay(TURN_TIME);
  }

  else {

    Serial.println("Decision: TURN RIGHT");


    if (USE_LCD) {

      lcd.setCursor(0, 1);

      lcd.print("TURN RIGHT      ");
    }


    turnRight();


    delay(TURN_TIME);
  }


  // ==========================================================
  //                       FINISH TURN
  // ==========================================================

  stopMotors();


  delay(300);


  /*
     The loop starts again.

     The robot will:
     1. Look forward.
     2. Measure distance.
     3. Move forward or avoid another obstacle.
  */
}

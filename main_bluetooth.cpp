/*
 ============================================================
 2WD SMART ROBOT CAR
 SENSOR SHIELD V5.0 + L298N + BLUETOOTH
 ============================================================

 Hardware:
 - Arduino UNO
 - Sensor Shield V5.0
 - L298N Motor Driver
 - 2 DC Motors
 - HC-SR04 Ultrasonic Sensor
 - SG90 Servo Motor
 - HC-05 / HC-06 Bluetooth Module
 - Optional 16x2 I2C LCD

 ============================================================
 OPERATING MODES
 ============================================================

 1. AUTONOMOUS MODE

    The robot:
    - Drives forward
    - Detects obstacles
    - Stops
    - Moves backward
    - Scans LEFT
    - Scans RIGHT
    - Compares distances
    - Turns toward the clearer direction

 2. BLUETOOTH MANUAL MODE

    Bluetooth commands:

    F = Forward
    B = Backward
    L = Turn Left
    R = Turn Right
    S = Stop

    A = Autonomous Mode
    M = Manual Mode

 ============================================================
 BLUETOOTH CONNECTION
 ============================================================

 HC-05 / HC-06:

 Bluetooth TX -> Arduino D3
 Bluetooth RX -> Arduino D4

 Bluetooth VCC -> 5V
 Bluetooth GND -> GND

 IMPORTANT:

 Bluetooth TX connects to Arduino RX (D3).

 Arduino TX (D4) connects to Bluetooth RX.

 For a bare HC-05 module, use appropriate level shifting /
 a voltage divider on the Bluetooth RX input if required.

 ============================================================
 SENSOR SHIELD PIN MAP
 ============================================================

 HC-SR04:
 TRIG -> D2
 ECHO -> D7

 SERVO:
 Signal -> D9

 L298N:

 Left_A  -> D10
 Left_B  -> D11
 SpeedA  -> D6

 Right_A -> D12
 Right_B -> D13
 SpeedB  -> D5

 BLUETOOTH:

 Arduino RX -> D3
 Arduino TX -> D4

 LCD I2C:

 SDA -> A4
 SCL -> A5

 ============================================================
*/


#include <Servo.h>
#include <Wire.h>
#include <Adafruit_LiquidCrystal.h>
#include <SoftwareSerial.h>


// ============================================================
//                    STUDENT SETTINGS
// ============================================================
//
// Students should mainly modify the parameters in this
// section.
//
// Change ONE parameter at a time and observe how the robot
// behavior changes.
//
// ============================================================


// ------------------------------------------------------------
// LCD
// ------------------------------------------------------------
//
// true  = LCD enabled
// false = LCD disabled
//
const bool USE_LCD = true;


// ------------------------------------------------------------
// BLUETOOTH
// ------------------------------------------------------------
//
// true  = Bluetooth enabled
// false = Bluetooth disabled
//
// If Bluetooth is disabled, the robot automatically operates
// in autonomous mode.
//
const bool USE_BLUETOOTH = true;


// ------------------------------------------------------------
// STARTING MODE
// ------------------------------------------------------------
//
// true:
// Robot starts in autonomous mode.
//
// false:
// Robot starts in Bluetooth manual mode.
//
// If USE_BLUETOOTH = false, the robot will use autonomous
// mode regardless of this setting.
//
const bool START_AUTONOMOUS = true;


// ------------------------------------------------------------
// MOTOR SPEED
// ------------------------------------------------------------
//
// Range:
// 0 - 255
//
// Recommended experiment range:
// 100 - 255
//
// Examples:
//
// 0   = stopped
// 100 = slow
// 180 = medium
// 255 = maximum PWM output
//
const int MOTOR_SPEED = 200;


// ------------------------------------------------------------
// OBSTACLE DISTANCE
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
//
// 20 cm = reacts very close
// 40 cm = normal
// 70 cm = reacts early
//
const int OBSTACLE_DISTANCE = 40;


// ------------------------------------------------------------
// SERVO CENTER POSITION
// ------------------------------------------------------------
//
// Range:
// 0 - 180 degrees
//
// Recommended:
// approximately 90 degrees
//
const int SERVO_CENTER = 90;


// ------------------------------------------------------------
// SERVO LEFT POSITION
// ------------------------------------------------------------
//
// Range:
// 0 - 180 degrees
//
// Recommended:
// approximately 110 - 180 degrees
//
const int SERVO_LEFT = 180;


// ------------------------------------------------------------
// SERVO RIGHT POSITION
// ------------------------------------------------------------
//
// Range:
// 0 - 180 degrees
//
// Recommended:
// approximately 0 - 70 degrees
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
// Larger value = robot moves farther backward.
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
// Larger value = larger turn.
//
// IMPORTANT:
// This does NOT directly represent degrees.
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
// Gives the servo enough time to reach its new position
// before measuring distance.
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
// Determines how often the ultrasonic sensor checks
// the front distance.
//
const int SENSOR_UPDATE_TIME = 150;


// ============================================================
//                     PIN CONNECTIONS
// ============================================================


// ------------------------------------------------------------
// HC-SR04
// ------------------------------------------------------------

const int trigPin = 2;
const int echoPin = 7;


// ------------------------------------------------------------
// BLUETOOTH
// ------------------------------------------------------------
//
// Arduino D3 = RX
// Arduino D4 = TX
//
const int bluetoothRX = 3;
const int bluetoothTX = 4;


// ------------------------------------------------------------
// LEFT MOTOR / L298N
// ------------------------------------------------------------

const int Left_A = 10;
const int Left_B = 11;
const int SpeedA = 6;


// ------------------------------------------------------------
// RIGHT MOTOR / L298N
// ------------------------------------------------------------

const int Right_A = 12;
const int Right_B = 13;
const int SpeedB = 5;


// ------------------------------------------------------------
// SERVO
// ------------------------------------------------------------

const int servoPin = 9;


// ============================================================
//                       COMPONENTS
// ============================================================

Servo sensorServo;


// LCD
Adafruit_LiquidCrystal lcd(0);


// Bluetooth
SoftwareSerial bluetooth(
  bluetoothRX,
  bluetoothTX
);


// ============================================================
//                       ROBOT MODE
// ============================================================
//
// true  = autonomous
// false = manual Bluetooth control
//

bool autonomousMode = START_AUTONOMOUS;


// ============================================================
//                  MEASURE DISTANCE
// ============================================================

long measureDistance() {

  // Make sure TRIG starts LOW.
  digitalWrite(trigPin, LOW);

  delayMicroseconds(2);


  // Send a 10 microsecond ultrasonic pulse.
  digitalWrite(trigPin, HIGH);

  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);


  // Measure echo time.
  long duration =
    pulseIn(
      echoPin,
      HIGH,
      30000
    );


  // If no echo is detected,
  // assume the path is clear / very far away.
  if (duration == 0) {

    return 400;
  }


  /*
     DISTANCE CALCULATION

     Speed of sound:
     approximately 0.0343 cm/us

     Sound travels:

     SENSOR -> OBJECT -> SENSOR

     Therefore:

     distance = duration * 0.0343 / 2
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

  // Ignore LCD commands if LCD is disabled.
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


  // ----------------------------------------------------------
  // ROW 1
  // ----------------------------------------------------------

  lcd.setCursor(0, 0);

  lcd.print("DIST:");

  lcd.print(distance);

  lcd.print("cm      ");


  // ----------------------------------------------------------
  // ROW 2
  // ----------------------------------------------------------

  lcd.setCursor(0, 1);

  lcd.print(message);

  lcd.print(" ");

  lcd.print(speedPercent);

  lcd.print("%      ");
}


// ============================================================
//                  SIMPLE LCD MESSAGE
// ============================================================

void showMessage(
  const char* line1,
  const char* line2
) {

  if (!USE_LCD) {

    return;
  }


  lcd.setCursor(0, 0);

  lcd.print(line1);

  lcd.print("                ");


  lcd.setCursor(0, 1);

  lcd.print(line2);

  lcd.print("                ");
}


// ============================================================
//                       MOVE FORWARD
// ============================================================

void moveForward() {

  // Left motor forward
  digitalWrite(Left_A, LOW);
  digitalWrite(Left_B, HIGH);


  // Right motor forward
  digitalWrite(Right_A, LOW);
  digitalWrite(Right_B, HIGH);


  // Apply PWM speed
  analogWrite(
    SpeedA,
    MOTOR_SPEED
  );

  analogWrite(
    SpeedB,
    MOTOR_SPEED
  );
}


// ============================================================
//                       MOVE BACKWARD
// ============================================================

void moveBackward() {

  // Left motor backward
  digitalWrite(Left_A, HIGH);
  digitalWrite(Left_B, LOW);


  // Right motor backward
  digitalWrite(Right_A, HIGH);
  digitalWrite(Right_B, LOW);


  analogWrite(
    SpeedA,
    MOTOR_SPEED
  );

  analogWrite(
    SpeedB,
    MOTOR_SPEED
  );
}


// ============================================================
//                         TURN LEFT
// ============================================================

void turnLeft() {

  /*
     LEFT MOTOR:
     backward

     RIGHT MOTOR:
     forward
  */


  digitalWrite(Left_A, HIGH);
  digitalWrite(Left_B, LOW);


  digitalWrite(Right_A, LOW);
  digitalWrite(Right_B, HIGH);


  analogWrite(
    SpeedA,
    MOTOR_SPEED
  );

  analogWrite(
    SpeedB,
    MOTOR_SPEED
  );
}


// ============================================================
//                         TURN RIGHT
// ============================================================

void turnRight() {

  /*
     LEFT MOTOR:
     forward

     RIGHT MOTOR:
     backward
  */


  digitalWrite(Left_A, LOW);
  digitalWrite(Left_B, HIGH);


  digitalWrite(Right_A, HIGH);
  digitalWrite(Right_B, LOW);


  analogWrite(
    SpeedA,
    MOTOR_SPEED
  );

  analogWrite(
    SpeedB,
    MOTOR_SPEED
  );
}


// ============================================================
//                         STOP MOTORS
// ============================================================

void stopMotors() {

  // Disable motor PWM.
  analogWrite(
    SpeedA,
    0
  );

  analogWrite(
    SpeedB,
    0
  );


  // Stop direction outputs.
  digitalWrite(Left_A, HIGH);
  digitalWrite(Left_B, HIGH);

  digitalWrite(Right_A, HIGH);
  digitalWrite(Right_B, HIGH);
}


// ============================================================
//                  BLUETOOTH COMMAND HANDLER
// ============================================================

void processBluetooth() {

  // Bluetooth is disabled.
  if (!USE_BLUETOOTH) {

    return;
  }


  // No new Bluetooth command.
  if (!bluetooth.available()) {

    return;
  }


  char command =
    bluetooth.read();


  // Convert lowercase commands to uppercase.
  if (
    command >= 'a' &&
    command <= 'z'
  ) {

    command =
      command - 32;
  }


  Serial.print(
    "Bluetooth command: "
  );

  Serial.println(
    command
  );


  // ==========================================================
  //                  AUTONOMOUS MODE
  // ==========================================================

  if (command == 'A') {

    stopMotors();

    autonomousMode = true;


    Serial.println(
      "AUTONOMOUS MODE"
    );


    showMessage(
      "MODE:",
      "AUTONOMOUS"
    );


    delay(500);

    return;
  }


  // ==========================================================
  //                    MANUAL MODE
  // ==========================================================

  if (command == 'M') {

    stopMotors();

    autonomousMode = false;


    Serial.println(
      "MANUAL MODE"
    );


    showMessage(
      "MODE:",
      "MANUAL"
    );


    return;
  }


  /*
     Any movement command automatically switches the
     robot to manual mode.

     This means students do not have to press M first.
  */

  if (
    command == 'F' ||
    command == 'B' ||
    command == 'L' ||
    command == 'R' ||
    command == 'S'
  ) {

    autonomousMode = false;
  }


  // ==========================================================
  //                       FORWARD
  // ==========================================================

  if (command == 'F') {

    moveForward();


    Serial.println(
      "MANUAL: FORWARD"
    );


    showLCD(
      measureDistance(),
      MOTOR_SPEED,
      "FORWARD"
    );
  }


  // ==========================================================
  //                       BACKWARD
  // ==========================================================

  else if (command == 'B') {

    moveBackward();


    Serial.println(
      "MANUAL: BACK"
    );


    showLCD(
      measureDistance(),
      MOTOR_SPEED,
      "BACK"
    );
  }


  // ==========================================================
  //                         LEFT
  // ==========================================================

  else if (command == 'L') {

    turnLeft();


    Serial.println(
      "MANUAL: LEFT"
    );


    showLCD(
      measureDistance(),
      MOTOR_SPEED,
      "LEFT"
    );
  }


  // ==========================================================
  //                         RIGHT
  // ==========================================================

  else if (command == 'R') {

    turnRight();


    Serial.println(
      "MANUAL: RIGHT"
    );


    showLCD(
      measureDistance(),
      MOTOR_SPEED,
      "RIGHT"
    );
  }


  // ==========================================================
  //                          STOP
  // ==========================================================

  else if (command == 'S') {

    stopMotors();


    Serial.println(
      "MANUAL: STOP"
    );


    showLCD(
      measureDistance(),
      0,
      "STOP"
    );
  }
}


// ============================================================
//                    AUTONOMOUS MODE
// ============================================================

void autonomousControl() {

  // ----------------------------------------------------------
  // LOOK FORWARD
  // ----------------------------------------------------------

  sensorServo.write(
    SERVO_CENTER
  );


  delay(100);


  // ----------------------------------------------------------
  // MEASURE FRONT DISTANCE
  // ----------------------------------------------------------

  long frontDistance =
    measureDistance();


  Serial.print(
    "Front Distance: "
  );

  Serial.print(
    frontDistance
  );

  Serial.println(
    " cm"
  );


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


    delay(
      SENSOR_UPDATE_TIME
    );


    return;
  }


  // ==========================================================
  //                    OBSTACLE DETECTED
  // ==========================================================

  Serial.println(
    "OBSTACLE DETECTED"
  );


  stopMotors();


  showLCD(
    frontDistance,
    0,
    "OBSTACLE"
  );


  delay(500);


  // Check Bluetooth before continuing avoidance.
  processBluetooth();


  if (!autonomousMode) {

    return;
  }


  // ==========================================================
  //                       MOVE BACK
  // ==========================================================

  Serial.println(
    "Moving backward"
  );


  moveBackward();


  showLCD(
    frontDistance,
    MOTOR_SPEED,
    "BACK"
  );


  delay(
    BACK_TIME
  );


  stopMotors();


  delay(300);


  // Check for manual override.
  processBluetooth();


  if (!autonomousMode) {

    return;
  }


  // ==========================================================
  //                        LOOK LEFT
  // ==========================================================

  Serial.println(
    "Looking LEFT"
  );


  sensorServo.write(
    SERVO_LEFT
  );


  if (USE_LCD) {

    lcd.setCursor(0, 0);

    lcd.print(
      "SCANNING LEFT   "
    );


    lcd.setCursor(0, 1);

    lcd.print(
      "PLEASE WAIT     "
    );
  }


  delay(
    SERVO_WAIT_TIME
  );


  long leftDistance =
    measureDistance();


  Serial.print(
    "Left Distance: "
  );

  Serial.print(
    leftDistance
  );

  Serial.println(
    " cm"
  );


  // ==========================================================
  //                    RETURN TO CENTER
  // ==========================================================

  sensorServo.write(
    SERVO_CENTER
  );


  delay(
    SERVO_WAIT_TIME
  );


  // ==========================================================
  //                        LOOK RIGHT
  // ==========================================================

  Serial.println(
    "Looking RIGHT"
  );


  sensorServo.write(
    SERVO_RIGHT
  );


  if (USE_LCD) {

    lcd.setCursor(0, 0);

    lcd.print(
      "SCANNING RIGHT  "
    );


    lcd.setCursor(0, 1);

    lcd.print(
      "PLEASE WAIT     "
    );
  }


  delay(
    SERVO_WAIT_TIME
  );


  long rightDistance =
    measureDistance();


  Serial.print(
    "Right Distance: "
  );

  Serial.print(
    rightDistance
  );

  Serial.println(
    " cm"
  );


  // ==========================================================
  //                    RETURN TO CENTER
  // ==========================================================

  sensorServo.write(
    SERVO_CENTER
  );


  delay(
    SERVO_WAIT_TIME
  );


  // ==========================================================
  //                  SHOW SCAN RESULTS
  // ==========================================================

  Serial.println(
    "--------------------"
  );


  Serial.print(
    "LEFT = "
  );

  Serial.print(
    leftDistance
  );


  Serial.print(
    " cm | RIGHT = "
  );

  Serial.print(
    rightDistance
  );

  Serial.println(
    " cm"
  );


  Serial.println(
    "--------------------"
  );


  if (USE_LCD) {

    lcd.setCursor(0, 0);

    lcd.print("L:");

    lcd.print(
      leftDistance
    );


    lcd.print(" R:");

    lcd.print(
      rightDistance
    );


    lcd.print("     ");


    lcd.setCursor(0, 1);

    lcd.print(
      "DECIDING...     "
    );
  }


  delay(500);


  // ==========================================================
  //                    CHOOSE DIRECTION
  // ==========================================================

  if (
    leftDistance >
    rightDistance
  ) {

    Serial.println(
      "Decision: TURN LEFT"
    );


    if (USE_LCD) {

      lcd.setCursor(0, 1);

      lcd.print(
        "TURN LEFT       "
      );
    }


    turnLeft();


    delay(
      TURN_TIME
    );
  }


  else {

    Serial.println(
      "Decision: TURN RIGHT"
    );


    if (USE_LCD) {

      lcd.setCursor(0, 1);

      lcd.print(
        "TURN RIGHT      "
      );
    }


    turnRight();


    delay(
      TURN_TIME
    );
  }


  // Stop after turning.
  stopMotors();


  delay(300);
}


// ============================================================
//                            SETUP
// ============================================================

void setup() {

  // ----------------------------------------------------------
  // SERIAL MONITOR
  // ----------------------------------------------------------

  Serial.begin(9600);


  // ----------------------------------------------------------
  // BLUETOOTH
  // ----------------------------------------------------------

  if (USE_BLUETOOTH) {

    bluetooth.begin(9600);
  }


  // ----------------------------------------------------------
  // ULTRASONIC SENSOR
  // ----------------------------------------------------------

  pinMode(
    trigPin,
    OUTPUT
  );

  pinMode(
    echoPin,
    INPUT
  );


  // ----------------------------------------------------------
  // LEFT MOTOR
  // ----------------------------------------------------------

  pinMode(
    Left_A,
    OUTPUT
  );

  pinMode(
    Left_B,
    OUTPUT
  );

  pinMode(
    SpeedA,
    OUTPUT
  );


  // ----------------------------------------------------------
  // RIGHT MOTOR
  // ----------------------------------------------------------

  pinMode(
    Right_A,
    OUTPUT
  );

  pinMode(
    Right_B,
    OUTPUT
  );

  pinMode(
    SpeedB,
    OUTPUT
  );


  // ----------------------------------------------------------
  // SERVO
  // ----------------------------------------------------------

  sensorServo.attach(
    servoPin
  );


  sensorServo.write(
    SERVO_CENTER
  );


  // ----------------------------------------------------------
  // LCD
  // ----------------------------------------------------------

  if (USE_LCD) {

    lcd.begin(16, 2);


    lcd.setCursor(0, 0);

    lcd.print(
      "ROBOT CAR       "
    );


    lcd.setCursor(0, 1);

    lcd.print(
      "STARTING...     "
    );
  }


  // ----------------------------------------------------------
  // STOP MOTORS AT STARTUP
  // ----------------------------------------------------------

  stopMotors();


  // ----------------------------------------------------------
  // CHOOSE STARTING MODE
  // ----------------------------------------------------------

  if (!USE_BLUETOOTH) {

    autonomousMode = true;
  }


  Serial.println(
    "===================="
  );

  Serial.println(
    "ROBOT CAR READY"
  );

  Serial.println(
    "===================="
  );


  if (autonomousMode) {

    Serial.println(
      "Mode: AUTONOMOUS"
    );


    showMessage(
      "MODE:",
      "AUTONOMOUS"
    );
  }

  else {

    Serial.println(
      "Mode: MANUAL"
    );


    showMessage(
      "MODE:",
      "MANUAL"
    );
  }


  delay(1500);
}


// ============================================================
//                         MAIN LOOP
// ============================================================

void loop() {

  // ----------------------------------------------------------
  // CHECK BLUETOOTH
  // ----------------------------------------------------------

  processBluetooth();


  // ----------------------------------------------------------
  // AUTONOMOUS MODE
  // ----------------------------------------------------------

  if (autonomousMode) {

    autonomousControl();
  }


  // ----------------------------------------------------------
  // MANUAL MODE
  // ----------------------------------------------------------

  else {

    /*
       Movement is controlled by Bluetooth commands.

       We still check Bluetooth repeatedly so the robot
       responds to F, B, L, R, S or A.
    */

    delay(20);
  }
}

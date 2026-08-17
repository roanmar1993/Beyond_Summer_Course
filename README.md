# 🤖 Arduino Autonomous Obstacle-Avoiding Car by TrROGER1993

An educational autonomous robot car built with an **Arduino UNO**, **Sensor Shield V5.0**, **L298N motor driver**, **HC-SR04 ultrasonic sensor**, and a **servo motor**.

The repository contains two versions of the robot software:

- **Autonomous Car** — Automatic obstacle detection and avoidance with an optional 16×2 I2C LCD.
- **Bluetooth Car** — Adds Bluetooth remote control while retaining the autonomous obstacle-avoidance system and optional LCD.

The robot continuously measures the distance in front of it. When it detects an obstacle, it stops, moves backward, scans both the left and right sides, compares the available space, and turns toward the direction with more room.

An optional **16×2 I2C LCD** can display the robot's current distance, speed, and actions.

---

## 📚 Project Purpose

This project is designed for students learning:

- Arduino programming
- Sensors and actuators
- Ultrasonic distance measurement
- Servo motor control
- DC motor control
- PWM speed control
- Conditional statements
- Functions
- Variables and constants
- Basic autonomous decision-making
- Robotics and obstacle avoidance

The code includes a **Student Settings** section so students can experiment with the robot without modifying the main control logic.

---

# 📁 Repository Versions

## 1. Autonomous Car

The standard version operates completely autonomously.

The robot continuously uses the **HC-SR04 ultrasonic sensor** to measure the distance ahead.

When the path is clear, the robot moves forward.

When an obstacle is detected, the robot:

1. Stops.
2. Moves backward.
3. Rotates the ultrasonic sensor to the left using the servo.
4. Measures the distance on the left.
5. Returns the sensor to the center.
6. Rotates the sensor to the right.
7. Measures the distance on the right.
8. Returns the sensor to the center.
9. Compares both measurements.
10. Turns toward the direction with more available space.
11. Continues driving.

This version supports an **optional 16×2 I2C LCD**.

Enable the LCD with:

```cpp
const bool USE_LCD = true;
```

Disable it with:

```cpp
const bool USE_LCD = false;
```

The autonomous system continues to work normally when the LCD is disabled.

---

## 2. Bluetooth Car

The second version adds **Bluetooth control** to the robot while retaining the autonomous obstacle-avoidance system.

This version supports two operating modes:

### Autonomous Mode

The robot behaves like the standard autonomous version and automatically detects and avoids obstacles.

### Bluetooth Manual Mode

The robot can receive movement commands from a Bluetooth device.

Supported commands:

| Command | Action |
|:---:|---|
| `F` | Move Forward |
| `B` | Move Backward |
| `L` | Turn Left |
| `R` | Turn Right |
| `S` | Stop |
| `A` | Switch to Autonomous Mode |
| `M` | Switch to Manual Mode |

The Bluetooth version also supports the optional LCD.

Bluetooth can be enabled with:

```cpp
const bool USE_BLUETOOTH = true;
```

or disabled with:

```cpp
const bool USE_BLUETOOTH = false;
```

When Bluetooth is disabled, the robot operates autonomously.

---

# 🚗 How the Robot Works

The basic autonomous algorithm is:

```text
START
  │
  ▼
Measure distance ahead
  │
  ▼
Is there an obstacle?
  │
  ├── NO ──► Move Forward
  │             │
  │             └────► Measure Again
  │
  └── YES
       │
       ▼
      STOP
       │
       ▼
 Move Backward
       │
       ▼
   Look Left
       │
       ▼
 Measure Left
       │
       ▼
 Return Center
       │
       ▼
   Look Right
       │
       ▼
 Measure Right
       │
       ▼
 Return Center
       │
       ▼
Compare Left vs Right
       │
       ├── Left has more space ──► Turn Left
       │
       └── Right has more space ─► Turn Right
                                      │
                                      ▼
                                Measure Again
```

---

# 🔧 Hardware

## Required Components

| Component | Quantity |
|---|---:|
| Arduino UNO | 1 |
| Sensor Shield V5.0 | 1 |
| L298N Motor Driver | 1 |
| DC Gear Motors | 2 |
| HC-SR04 Ultrasonic Sensor | 1 |
| Servo Motor | 1 |
| Robot Chassis | 1 |
| Wheels | 2 |
| Battery / Power Supply | 1 |
| Jumper Wires | As needed |

## Optional Components

| Component | Quantity |
|---|---:|
| 16×2 I2C LCD | 1 |
| Bluetooth Module | 1 |

The robot can operate **with or without the LCD**.

The Bluetooth version can also operate with Bluetooth disabled.

---

# 🔌 Pin Connections

## HC-SR04 Ultrasonic Sensor

| HC-SR04 | Sensor Shield / Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| TRIG | D2 |
| ECHO | D7 |

---

## Servo Motor

| Servo | Sensor Shield |
|---|---|
| Signal | D9 - S |
| VCC | D9 - V |
| GND | D9 - G |

> Make sure the servo connector orientation matches the `S`, `V`, and `G` markings on the Sensor Shield.

---
## Bluetooth Module — HC-05 / HC-06

The Bluetooth version uses `SoftwareSerial` so that the Arduino's normal USB serial connection remains available for the Serial Monitor.

| Bluetooth Module | Sensor Shield / Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| TXD | D3 |
| RXD | D4 |

The corresponding code is:

```cpp
const int bluetoothRX = 3;
const int bluetoothTX = 4;

SoftwareSerial bluetooth(bluetoothRX, bluetoothTX);
```

### TX and RX Connection

Serial communication uses crossed TX and RX connections:

```text
Bluetooth TXD ─────► Arduino D3 (RX)
Bluetooth RXD ◄───── Arduino D4 (TX)
```

Therefore:

- **D3** is the Arduino's Bluetooth receive pin (`bluetoothRX`).
- **D4** is the Arduino's Bluetooth transmit pin (`bluetoothTX`).

The Bluetooth module is only required when using the Bluetooth version of the project.

## L298N — Left Motor

| L298N | Arduino / Sensor Shield |
|---|---|
| Left_A | D10 |
| Left_B | D11 |
| SpeedA | D6 |

`D6` is a PWM pin and controls the speed of the left motor.

---

## L298N — Right Motor

| L298N | Arduino / Sensor Shield |
|---|---|
| Right_A | D12 |
| Right_B | D13 |
| SpeedB | D5 |

`D5` is a PWM pin and controls the speed of the right motor.

---

## Complete Pin Map

```text
Arduino UNO + Sensor Shield V5.0

D2  ───── HC-SR04 TRIG

D3  ───── Bluetooth TXD → Arduino RX
D4  ───── Bluetooth RXD ← Arduino TX

D5  ───── L298N SpeedB
D6  ───── L298N SpeedA

D7  ───── HC-SR04 ECHO

D9  ───── Servo Signal

D10 ───── L298N Left_A
D11 ───── L298N Left_B
D12 ───── L298N Right_A
D13 ───── L298N Right_B

A4 / SDA ───── LCD SDA (optional)
A5 / SCL ───── LCD SCL (optional)
```
## 🎛️ Student Settings

The main parameters are located near the beginning of the Arduino program.

Students are encouraged to modify these values and observe how the robot's behavior changes.

---

## Motor Speed

```cpp
const int MOTOR_SPEED = 200;
```

Range:

```text
0 - 255
```

Example values:

| Value | Approximate Behavior |
|---:|---|
| 0 | Stopped |
| 100 | Slow |
| 180 | Medium |
| 255 | Maximum PWM output |

Recommended experimentation range:

```text
100 - 255
```

---

## Obstacle Detection Distance

```cpp
const int OBSTACLE_DISTANCE = 40;
```

Unit:

```text
centimeters (cm)
```

Recommended robot range:

```text
15 - 100 cm
```

Examples:

```text
20 cm → Robot gets closer before reacting

40 cm → Normal detection distance

70 cm → Robot reacts earlier
```

Increasing this value makes the robot react sooner.

---

## Servo Center Position

```cpp
const int SERVO_CENTER = 90;
```

Range:

```text
0° - 180°
```

Typical center:

```text
90°
```

The exact value may need adjustment depending on how the ultrasonic sensor is physically mounted.

---

## Servo Left Position

```cpp
const int SERVO_LEFT = 180;
```

Range:

```text
0° - 180°
```

Recommended experimental range:

```text
110° - 180°
```

---

## Servo Right Position

```cpp
const int SERVO_RIGHT = 0;
```

Range:

```text
0° - 180°
```

Recommended experimental range:

```text
0° - 70°
```

> Do not force a physical servo beyond its mechanical limits.

---

## Backward Time

```cpp
const int BACK_TIME = 500;
```

Unit:

```text
milliseconds
```

Recommended range:

```text
200 - 1500 ms
```

A larger value makes the robot reverse for longer after detecting an obstacle.

---

## Turning Time

```cpp
const int TURN_TIME = 700;
```

Unit:

```text
milliseconds
```

Recommended range:

```text
200 - 1500 ms
```

Example:

```text
300 ms  → Small turn
700 ms  → Medium turn
1200 ms → Large turn
```

`TURN_TIME` does **not** directly represent an angle.

The actual turning angle depends on:

- Motor speed
- Battery voltage
- Wheel size
- Robot weight
- Surface friction
- Motor differences

---

## Servo Wait Time

```cpp
const int SERVO_WAIT_TIME = 500;
```

Unit:

```text
milliseconds
```

Recommended range:

```text
200 - 1000 ms
```

This gives the servo enough time to reach its new position before the ultrasonic sensor takes a measurement.

If this value is too small, the robot may measure distance while the sensor is still moving.

---

## Sensor Update Time

```cpp
const int SENSOR_UPDATE_TIME = 150;
```

Unit:

```text
milliseconds
```

Recommended range:

```text
100 - 500 ms
```

This determines how frequently the robot checks the distance while moving forward.

---

# 📏 How Distance Is Calculated

The HC-SR04 does not directly send a distance value to the Arduino.

It sends an ultrasonic pulse and measures how long it takes for the echo to return.

The program uses:

```cpp
distance = duration * 0.0343 / 2;
```

Where:

- `duration` = echo travel time in microseconds
- `0.0343` = approximate speed of sound in cm/µs
- `/ 2` = accounts for the round trip

The sound travels:

```text
Sensor ──────► Object
Sensor ◄────── Object
```

Therefore:

```text
Distance = (Time × Speed of Sound) / 2
```

---

# 🧠 Obstacle Detection

The robot compares the measured distance with:

```cpp
const int OBSTACLE_DISTANCE = 40;
```

The basic decision is:

```cpp
if (frontDistance > OBSTACLE_DISTANCE) {
    moveForward();
}
else {
    // Obstacle detected
}
```

For a threshold of `40 cm`:

```text
100 cm → CLEAR
 60 cm → CLEAR
 41 cm → CLEAR

 40 cm → OBSTACLE
 30 cm → OBSTACLE
 10 cm → OBSTACLE
```

---

# 👀 Left and Right Scanning

When an obstacle is detected, the servo moves the HC-SR04.

The scanning sequence is:

```text
CENTER
  │
  ▼
LEFT
  │
  ▼
Measure Left
  │
  ▼
CENTER
  │
  ▼
RIGHT
  │
  ▼
Measure Right
  │
  ▼
CENTER
```

Only after **both measurements** have been taken does the Arduino choose a direction.

The decision is approximately:

```cpp
if (leftDistance > rightDistance) {
    turnLeft();
}
else {
    turnRight();
}
```

For example:

```text
LEFT  = 120 cm
RIGHT = 45 cm

Decision:
TURN LEFT
```

---

# 📟 Serial Monitor

The program also sends debugging information to the Arduino Serial Monitor.

Use:

```text
9600 baud
```

Example output:

```text
Front Distance: 85 cm
Front Distance: 62 cm
Front Distance: 35 cm

OBSTACLE DETECTED
Moving backward

Looking LEFT
Left Distance: 120 cm

Returning to CENTER

Looking RIGHT
Right Distance: 55 cm

Returning to CENTER

LEFT = 120 cm | RIGHT = 55 cm

Decision: TURN LEFT
```

This is useful for understanding the robot's decision-making process and troubleshooting the hardware.

---

# 🖥️ LCD Messages

When the LCD is enabled, it can display information such as:

```text
DIST:85cm
FORWARD 78%
```

When an obstacle is detected:

```text
DIST:35cm
OBSTACLE 0%
```

During scanning:

```text
SCANNING LEFT
PLEASE WAIT
```

and:

```text
SCANNING RIGHT
PLEASE WAIT
```

After scanning:

```text
L:120 R:55
DECIDING...
```

Then:

```text
L:120 R:55
TURN LEFT
```

---

# 📱 Bluetooth Commands

The Bluetooth version supports manual and autonomous operation.

The available commands are:

| Command | Action |
|:---:|---|
| `F` | Forward |
| `B` | Backward |
| `L` | Turn Left |
| `R` | Turn Right |
| `S` | Stop |
| `A` | Autonomous Mode |
| `M` | Manual Mode |

Movement commands allow the robot to be controlled manually.

To return to automatic obstacle avoidance, send:

```text
A
```

Bluetooth can be enabled or disabled in the Bluetooth version using:

```cpp
const bool USE_BLUETOOTH = true;
```

or:

```cpp
const bool USE_BLUETOOTH = false;
```

---

# 🧪 Suggested Student Experiments

Students can investigate how changing one parameter affects the robot.

### Experiment 1 — Motor Speed

Try:

```cpp
MOTOR_SPEED = 100;
MOTOR_SPEED = 180;
MOTOR_SPEED = 255;
```

Observe how speed also affects turning behavior.

### Experiment 2 — Detection Distance

Try:

```cpp
OBSTACLE_DISTANCE = 20;
OBSTACLE_DISTANCE = 40;
OBSTACLE_DISTANCE = 70;
```

Observe when the robot begins its avoidance maneuver.

### Experiment 3 — Turning Time

Try:

```cpp
TURN_TIME = 300;
TURN_TIME = 700;
TURN_TIME = 1200;
```

Observe how the turning angle changes.

### Experiment 4 — Servo Scan Angle

Experiment with:

```cpp
SERVO_LEFT
SERVO_RIGHT
```

Determine which angles give the robot the best view of its surroundings.

### Experiment 5 — Servo Wait Time

Reduce:

```cpp
SERVO_WAIT_TIME
```

and observe whether the sensor begins measuring before the servo has finished moving.

---

# 🔍 Troubleshooting

## Robot moves in the wrong direction

Check the motor wiring.

If one motor rotates backward while the other rotates forward, either:

1. Reverse the two wires connected to that motor, or
2. Reverse the corresponding HIGH/LOW logic in the code.

---

## One motor does not move

Check:

- Motor wiring
- L298N connections
- `SpeedA` / `SpeedB`
- D5 and D6 PWM connections
- Battery voltage
- Common ground
- Motor itself

---

## Ultrasonic sensor always shows the same distance

Check:

```text
TRIG → D2
ECHO → D7
VCC  → 5V
GND  → GND
```

Also use the Serial Monitor to verify whether new measurements are being generated.

---

## Servo moves in the wrong direction

The physical orientation of the servo can reverse what appears to be left and right.

Adjust:

```cpp
const int SERVO_LEFT = 180;
const int SERVO_RIGHT = 0;
```

to match the actual physical installation.

---

## Robot detects an obstacle but does not avoid it correctly

Check the Serial Monitor.

You should see both:

```text
Left Distance: ...
Right Distance: ...
```

before:

```text
Decision: TURN LEFT
```

or:

```text
Decision: TURN RIGHT
```

---

## LCD is not installed

Change:

```cpp
const bool USE_LCD = false;
```

The robot will continue operating without displaying LCD messages.

---

# 🎓 Learning Objectives

After completing this project, students should be able to:

1. Explain how an ultrasonic sensor measures distance.
2. Control the direction of DC motors using an H-bridge motor driver.
3. Control DC motor speed using PWM.
4. Control a servo motor using Arduino.
5. Use sensor measurements in `if` statements.
6. Compare multiple sensor readings.
7. Create simple autonomous decision-making algorithms.
8. Modify program parameters and evaluate their effect on robot behavior.
9. Use the Serial Monitor for debugging.
10. Integrate multiple electronic components into one Arduino project.

---

# 🚀 Possible Future Improvements

The project can be expanded with:

- Adjustable motor speeds
- Independent left/right motor calibration
- Buzzer
- LEDs
- Wheel encoders
- Battery monitoring
- Line-following sensors
- Multiple ultrasonic sensors
- Improved obstacle-avoidance algorithms

---

# 🛠️ Technologies

- Arduino UNO
- Arduino C/C++
- Sensor Shield V5.0
- L298N H-Bridge Motor Driver
- HC-SR04 Ultrasonic Sensor
- Servo Motor
- I2C
- PWM
- Bluetooth

---

# 📜 License

This project is intended for educational use.

You may modify and adapt the code for classroom activities, robotics projects, and student experiments.

# 🤖 Arduino Autonomous Obstacle-Avoiding Car

An educational Arduino robotics project built with an **Arduino UNO**, **Sensor Shield V5.0**, **L298N motor driver**, **HC-SR04 ultrasonic sensor**, **servo motor**, and two DC motors.

The repository contains **two versions of the robot software**:

- **Autonomous Car** — Automatic obstacle detection and avoidance with an optional 16×2 I2C LCD.
- **Bluetooth Car** — Adds Bluetooth remote control while retaining the autonomous obstacle-avoidance system and optional LCD.

The project is designed for classroom use, allowing students to experiment with motor speed, detection distance, servo angles, turning times, and other robot parameters.

---

# 📁 Repository Contents

The repository contains two main Arduino programs.

## 1. Autonomous Obstacle-Avoiding Car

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

The autonomous version also supports an **optional 16×2 I2C LCD**.

Enable the LCD with:

```cpp
const bool USE_LCD = true;
```

Disable it with:

```cpp
const bool USE_LCD = false;
```

The autonomous system continues to work normally when the LCD is disabled.

When enabled, the LCD displays information such as:

```text
DIST:85cm
FORWARD 78%
```

or:

```text
DIST:32cm
OBSTACLE 0%
```

It also displays messages while the robot is scanning and deciding which direction to take.

---

## 2. Bluetooth + Autonomous Car

The second Arduino program adds **Bluetooth control** to the same robot.

This version supports two operating modes:

### Autonomous Mode

The robot behaves like the standard autonomous version:

```text
Drive Forward
      ↓
Detect Obstacle
      ↓
     Stop
      ↓
Move Backward
      ↓
 Scan Left
      ↓
 Scan Right
      ↓
Compare Distances
      ↓
Choose Best Direction
      ↓
     Turn
      ↓
Continue Driving
```

### Bluetooth Manual Mode

The robot can also receive movement commands from a Bluetooth device.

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

Sending a movement command such as `F`, `B`, `L`, or `R` switches the robot to manual control.

Sending:

```text
A
```

returns the robot to autonomous obstacle avoidance.

---

# 🔧 Optional Features

Both versions are designed so that optional hardware can be enabled or disabled from the code.

## Optional LCD

```cpp
const bool USE_LCD = true;
```

With no LCD installed:

```cpp
const bool USE_LCD = false;
```

The robot's movement and obstacle-avoidance system do not depend on the LCD.

## Optional Bluetooth

The Bluetooth version also includes:

```cpp
const bool USE_BLUETOOTH = true;
```

With Bluetooth installed:

```cpp
const bool USE_BLUETOOTH = true;
```

Without Bluetooth:

```cpp
const bool USE_BLUETOOTH = false;
```

When Bluetooth is disabled, the robot operates autonomously.

This allows the same Bluetooth-capable program to be used even when a Bluetooth module is not installed.

---

# 🧠 Software Overview

The two programs share the same core robot functions:

```text
measureDistance()
      │
      ├── moveForward()
      ├── moveBackward()
      ├── turnLeft()
      ├── turnRight()
      └── stopMotors()
```

The autonomous version combines these functions into an obstacle-avoidance algorithm.

The Bluetooth version adds a second control layer:

```text
                 ROBOT
                   │
           ┌───────┴────────┐
           │                │
           ▼                ▼
     AUTONOMOUS          MANUAL
        MODE              MODE
           │                │
           ▼                ▼
     HC-SR04 + Servo     Bluetooth
           │             Commands
           │                │
           └───────┬────────┘
                   │
                   ▼
              MOTOR CONTROL
                   │
                   ▼
                 L298N
                   │
             ┌─────┴─────┐
             ▼           ▼
        Left Motor   Right Motor
```

---

# 📚 Educational Purpose

This repository is designed primarily as a **student robotics project**.

Rather than requiring students to modify the internal control functions, important parameters are grouped near the beginning of the programs in a **Student Settings** section.

Students can experiment with values such as:

```cpp
MOTOR_SPEED
OBSTACLE_DISTANCE
SERVO_CENTER
SERVO_LEFT
SERVO_RIGHT
BACK_TIME
TURN_TIME
SERVO_WAIT_TIME
SENSOR_UPDATE_TIME
```

This allows students to investigate how software parameters affect the behavior of a physical robot.

For example, students can investigate:

- How PWM affects motor speed.
- How detection distance changes obstacle avoidance.
- How servo angles affect the robot's field of view.
- How turning time affects rotation.
- How waiting time affects ultrasonic measurements.
- How sensor data can be used in conditional statements.
- How autonomous and manual control systems can coexist in the same robot.

---

# 🚗 Project Versions at a Glance

| Feature | Autonomous Version | Bluetooth Version |
|---|:---:|:---:|
| Arduino UNO | ✅ | ✅ |
| Sensor Shield V5.0 | ✅ | ✅ |
| L298N Motor Driver | ✅ | ✅ |
| Two DC Motors | ✅ | ✅ |
| HC-SR04 | ✅ | ✅ |
| Servo Scanning | ✅ | ✅ |
| Obstacle Detection | ✅ | ✅ |
| Automatic Avoidance | ✅ | ✅ |
| PWM Speed Control | ✅ | ✅ |
| Serial Monitor Debugging | ✅ | ✅ |
| Optional I2C LCD | ✅ | ✅ |
| Bluetooth Control | ❌ | ✅ |
| Manual Driving | ❌ | ✅ |
| Autonomous/Manual Switching | ❌ | ✅ |

---

# 🎯 Recommended Learning Progression

For classroom use, it is recommended to begin with the **autonomous version**.

Students can first learn:

```text
Motor Control
     ↓
Ultrasonic Distance
     ↓
Servo Control
     ↓
Obstacle Detection
     ↓
Left/Right Scanning
     ↓
Autonomous Decision Making
```

Once the autonomous robot is working, students can move to the **Bluetooth version** and explore:

```text
Bluetooth Communication
        ↓
Command Processing
        ↓
Manual Motor Control
        ↓
Manual / Autonomous Modes
```

This makes the Bluetooth program a natural extension of the original autonomous robot rather than a completely separate project.

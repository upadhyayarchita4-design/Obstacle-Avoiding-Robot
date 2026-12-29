# Obstacle-Avoiding Robot

**A four-wheel Arduino robotics project built during Class 11**

![Original prototype photograph](images/prototype.webp)

## Overview

This school-level robotics project explored autonomous navigation using ultrasonic obstacle detection. The robot moves forward and stops and turns when an obstacle is detected within **15 cm**.

The photograph shows the original prototype. The original firmware and exact wiring were not retained for this repository. The files below are a reconstructed implementation, not the original school-project code or measured results.

## Hardware

| Component | Quantity | Notes |
|---|---:|---|
| Arduino Uno | 1 | Assumed compatible controller beneath shield |
| L293D motor driver shield | 1 | Appears to be a V1-style shield; verify model |
| HC-SR04 ultrasonic sensor | 1 | Front distance measurement |
| Micro servo | 1 | Sensor orientation; SG90-style |
| DC geared motors | 4 | Two motors per side |
| Wheels and chassis | 4 wheels | Four-wheel differential drive |
| Power supply and switch | 1 | Use a properly rated supply for reproduction |

## Working principle

The confirmed original behavior is stopping and turning at a 15 cm obstacle threshold. The reconstructed approach assumes the servo sweeps the sensor left and right while the robot is stopped, then turns toward the clearer available direction. If readings are invalid or both directions are blocked, it remains stopped and retries.

```mermaid
flowchart TD
 A[Read front distance] --> B{Valid reading?}
 B -->|No| E[Stop and retry]
 B -->|Yes| C{Obstacle within 15 cm?}
 C -->|No| D[Move forward briefly and recheck]
 C -->|Yes| F[Stop and scan left and right]
 F --> G{Clear direction detected?}
 G -->|No| E
 G -->|Yes| H[Turn toward clearer side]
 H --> A
 D --> A
 E --> A
```

## Repository contents

- [Original project photograph](images/prototype.webp)
- [Reconstructed Arduino sketch](firmware/ObstacleAvoider/ObstacleAvoider.ino)
- [Proposed wiring and power guide](docs/wiring.md)
- [Wiring diagram](docs/wiring.svg)
- [Bench-test checklist](docs/testing.md)

## Setup

Use Arduino IDE with the legacy AFMotor library compatible with the Adafruit Motor Shield V1 design, plus the Servo library. The reconstructed sketch assumes a V1-compatible L293D shield, four motors, an HC-SR04 and a servo. Verify the actual shield revision, motor orientation and pin assignments before uploading. Test with wheels raised first.

## Limitations

A single ultrasonic sensor cannot reliably detect every obstacle, soft surface, edge or drop-off. The reference implementation has not been compiled or tested on the original robot. No quantitative performance claims are made. Do not operate near stairs, traffic, people or pets. The rectangular batteries visible in the photograph are historical hardware, not a recommended motor power arrangement.

## Author

Archita Upadhyay — a Class 11 robotics project, documented as part of her engineering portfolio.

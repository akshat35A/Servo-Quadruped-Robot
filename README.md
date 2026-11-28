# Servo Quadruped Robot
## Overview
Modular eight-servo locomotion firmware for a four-legged prototype. The controller generates phase-offset hip and knee trajectories, applies calibrated joint limits and rate limiting, and accepts serial motion commands.
## Architecture
```mermaid
flowchart LR
 A[Serial commands] --> B[Motion state and timeout]
 B --> C[Phase generator]
 C --> D[Leg gait trajectories]
 D --> E[Calibration and slew limit]
 E --> F[Servo PWM]
```
## Firmware layout
| File | Responsibility |
|---|---|
| quadruped.ino | Scheduler and command dispatch |
| gait.h / gait.cpp | Portable trajectory generation |
| actuator.h / actuator.cpp | Servo output and angle limits |
| config.h | Pin map, neutral angles, timing |
| tests/test_gait.cpp | Host gait bounds and reversal tests |
## Gait design
A 1200 ms cycle is normalized to 0–999. Diagonal leg pairs are offset by half a cycle. Swing occupies 40% of the cycle and uses a triangular knee lift; stance returns the hip with knee neutral. Reversal changes hip direction, turning reverses one side. This is open-loop joint-space control, not inverse kinematics or balance feedback.
## Configuration and setup
Assumed Arduino Mega, eight positional servos, pins 2–9. Install Arduino Servo library and open firmware/quadruped/quadruped.ino. Use a separate appropriately rated servo supply with common ground. Suspend chassis and calibrate each joint before loading. Default neutral 90 degrees, output limits 65–115 degrees, update interval 20 ms, slew limit 3 degrees per frame.
## Commands
Serial 115200: f forward, b reverse, l left, r right, s stop. Repeat command within 1500 ms; timeout requests neutral. Physical emergency power disconnect is required for bench testing.
## Host tests
cmake -S . -B build; cmake --build build; ctest --test-dir build --output-on-failure. Tests check trajectory bounds, stop and reversal.
## Limitations
Reconstructed implementation; no verified hardware stability or compilation results. Actual servo geometry and controller were not supplied. Future work: crawl gait, IMU feedback, inverse kinematics and current monitoring.
## References
[Arduino Servo library](https://github.com/arduino-libraries/Servo). No external project code copied.

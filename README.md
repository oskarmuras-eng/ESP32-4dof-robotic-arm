# ESP32-4dof-robotic-arm
## *Description*
I'm building robotic arm to showcase my abilities gained during my studies on Warsaw University of Technology. This arm will be a proof of concept by connecting CAD, programming microcontrollers and writing C programs for simulations and analysis. Arm should be able to rotate along its own axis move its shoulder and elbow joints rotate wrist joint and grab with the gripper.

## **Specification**
4-DOF
- Range -> 32cm
- Lifting capacity -> 300g
- Grippers weight -> ≤150g

## Tech Stack

- **Microcontroller:** ESP32 (Freenove WROVER)
- **Language:** C
- **Framework:** ESP-IDF
- **CAD:** Autodesk Fusion 360
- **Actuators:** PWM servos (25-35 kg·cm)
- **Tools:** Git/GitHub, VS Code

## Project Status

- [x] Specification v1
- [x] Torque calculations (shoulder, elbow)
- [x] Simulator: angle-to-PWM pulse conversion
- [ ] Simulator: state machine (in progress)
- [ ] CAD model in Fusion 360
- [ ] ESP32 firmware
- [ ] Assembly and testing

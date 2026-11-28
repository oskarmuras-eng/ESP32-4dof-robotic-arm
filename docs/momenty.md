# Torque calculations

## Assumptions

- Worst case: arm fully extended horizontally (90° from vertical)
- Link lengths: upper arm 17 cm, forearm 15 cm, gripper 8 cm
- Masses: upper arm 0.30 kg, forearm 0.15 kg, gripper 0.15 kg(including its servo), 
  elbow and wrist servos 0.08 kg each, payload 0.30 kg
- Gripper and payload act at the tip of the gripper (conservative)
- Servo masses sit in the joints they drive

## Method

Torque about a joint = sum of (mass × distance from the joint) of everything
beyond it, multiplied by sin(θ)
θ is the angle between the gravity force and the link. 
Result given in kg·cm.

## Results (θ = 90°)

| Joint    | Torque [kg·cm] | Servo [kg·cm] | Margin |
|----------|----------------|---------------|--------|
| Elbow    | 12.67          | 25            | 1.97×  |
| Shoulder | 28.14          | 50            | 1.78×  |

Minimum shoulder servo for a 1.7× margin: 47.8 kg·cm.

The calculator source code is in [simulations/moments_calc.c](../simulations/moments_calc.c).

## Analysis

(your own words: why is 90° the worst case, and how does the margin change
with the angle?)

## Decision

(your own words: which servo and why)

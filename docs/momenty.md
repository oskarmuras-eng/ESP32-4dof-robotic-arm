# Torque calculations

## Assumptions

- Worst case: arm fully extended horizontally (90° from vertical)
- Link lengths: upper arm 17 cm, forearm 15 cm, gripper 8 cm
- Masses: upper arm 0.30 kg, forearm 0.15 kg, gripper 0.15 kg(including its servo), 
  elbow and wrist servos 0.08 kg each, payload 0.30 kg
- Gripper and payload act at the tip of the gripper (conservative)
- Servo masses sit in the joints they drive

## Method
M =  Σ m*d*sin(θ) <br>
M - Torque about a joint <br>
Σ m*d*sin(θ) - sum of (mass × distance from the joint) of everything beyond it, multiplied by sin(θ) <br>
θ - the angle between the gravity force and the link. <br>
Result given in kg·cm. 

## Results (θ = 90°)

| Joint    | Torque [kg·cm] | Servo [kg·cm] | Margin |
|----------|----------------|---------------|--------|
| Elbow    | 12.67          | 25            | 1.97×  |
| Shoulder | 28.14          | 50            | 1.78×  |

Minimum shoulder servo for a 1.7× margin: 47.8 kg·cm.

The calculator source code is in [simulations/moments_calc.c](../simulations/moments_calc.c).

## Analysis

At 90° sin(θ) = 1, which means that Torque would be the highest in this situation, since this is our worst case scenario and we prepare for such events, safe margin of servo capabilities is taken into consideration to account for rapid changes, inertia force, voltage drops, servos heating up during doing work and rounding errors. <br>
Margin is inversely proportional to sin(θ), that is the reason why we take border example of sin(θ) because it is the place where failure is the most possible as margin is the smallest.

## Decision

### shoulder joint 
I chose servo DSSERVO DS5160:

- Operating Voltage: 6.0-8.4 V	at 6.0V torque equals to 58 kg·cm which gives us 2,06× margin,
- Cost is roughly 125PLN which is in my range and economical approach for the sake of whole project,
- Stall Current: 4.1A

### elbow joint 
I chose servo DSSERVO DS3225 25kg:

- Operating Voltage: 4.8-6.8 V	at 6.0 V torque equals to 26 kg·cm which gives us 2,1× margin,
- Cost is 90PLN such choice enables me to invest in better materials for frame to make the arm sturdier,
- Stall Current: 2.5A

### Base joint
I decided on using same servo as in elbow DSSERVO DS3225 25kg:

- I wanted to use Feetech FB5118M, however it was only available in the US for reasonable price and cost of shipping was so high that I couldn't afford, also on European market prices were to to expensive for my budget (roughly 190PLN compared to 90PLN for chosen one)


## Remark 

### Power Railing

Both servos share one power rail. Their common voltage range is 6.0-6.8 V (limited by the DS3225 maximum). <br>
I chose 6.0-6.5 V to keep a safety margin of 0.3 V below that limit.<br>
I decided to use 6.5 V power supply due to voltage drops under load and shoulder servo has minimal value of 6.0 V <br>

### Base servo calculations

Base servo has to overcome moment of inertia instead of torque, calculations for finding out which servo should be used:
<b>τ = I·α</b><br>
<b>I - Moment of Inertia, calculated using I = Σ m · r² , m - mass of component, 
r - distance from Axis of rotation</b><br>
<b>α - Angular acceleration</b><br>
<b>τ - Torque</b><br>
We calculate Angular acceleration for achieving 90°/s over 0,3 s we change 90°/s to radians which is π/2. After that we use formula, <b> α = ω/t</b> , after applying number we achieve <b>α ≈5,24 rad/s².</b><br>
After that we use <b> I = Σ m · r²</b><br> <b>distances (arm 0,085 m, elbow's servo 0,17m, forearm 0,245m, wrist's servo 0,32m, gripper and load 0,40m)</b><br> <b>weights (arm = 0.30kg, forearm = 0.15kg, gripper = 0.15kg, elbow's servo = 0.08kg, wrist's servo = 0.08kg, load = 0.30kg). </b><br>
After performing calculations we get <b>I ≈ 0,0971985 kg·m^2</b><br>
Using <b>τ = I·α</b> we calculate τ and convert units from N·m to kg·cm (1 kg·cm ≈ 0,098 N·m)<br>
<b>τ = 5,19714 kg·cm</b>









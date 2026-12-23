# Line Follower Robot

An Arduino Uno robot that follows a black line on a white surface using two IR sensors and differential drive.

![Robot, side view](images/robot-side.png)

## Components
- Arduino Uno
- L298N motor driver
- 2 × IR sensors
- 2 × TT gear motors with wheels
- 2 × 3.7 V Li-ion cells
- Switch, connecting wires
- Self-made chassis

## How it works
| Right sensor | Left sensor | Action |
|---|---|---|
| White | White | Go straight |
| Black | White | Turn right |
| White | Black | Turn left |
| Black | Black | Stop |

The sensors output HIGH on black and LOW on white. Turning is done by running the two wheels in opposite directions.

The PWM frequency on pins 5 and 6 is raised to 7812.5 Hz for better low-speed motor control.

## Connections
| Arduino pin | Connected to |
|---|---|
| 11 | Right IR OUT |
| 12 | Left IR OUT |
| 6 | L298N ENA (right motor speed) |
| 7, 8 | L298N IN1, IN2 |
| 5 | L298N ENB (left motor speed) |
| 9, 10 | L298N IN3, IN4 |

Arduino GND and motor driver GND are common.

![Circuit diagram](images/circuit.png)

## Top view
![Robot, top view](images/robot-top.png)

## Code
[line_follower.ino](code/line_follower/line_follower.ino)

## Credits
References: Hash Include Electronics (YouTube), Tinkercad. ChatGPT assisted with code, debugging and documentation.

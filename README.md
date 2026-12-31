# Ultrasonic Sonar Scanner with a Custom 3D-Printed Mount

I built a sonar scanner that detects nearby objects and shows them on a live radar screen. I got into it because I'm curious about the defense industry, and I wanted to understand how something like radar works by building a small version myself. The part I designed is the mount, which holds the sensor on top of the servo so they turn together.

**Built with:** Arduino (Elegoo Mega 2560), Processing, Fusion 360, Bambu Lab 3D printer

## What It Does

- Sweeps the sensor across 170° (from 5° to 175°) and back
- Takes a distance reading at every 1°
- Draws a live radar screen on my laptop with the angle and distance
- Shows anything closer than 40 cm in red

## How Does It Work?

The sensor sends out a pulse of sound, listens for the echo, and times how long it takes to come back.

**distance = (time × speed of sound) ÷ 2**

You divide by two because the sound travels to the object *and* back, so the time covers the distance twice.

The servo turns the sensor one degree at a time. At each step the Arduino sends the angle and distance to my laptop, and a Processing sketch draws the radar.

## Hardware

- Elegoo Mega 2560 board
- HC-SR04 ultrasonic sensor
- SG90 micro servo
- 830-point breadboard and jumper wires
- 3D-printed sensor bracket and servo base (PLA)

## Wiring

| Part | Pin | Goes to |
|---|---|---|
| Ultrasonic sensor | VCC | 5V |
| Ultrasonic sensor | GND | GND |
| Ultrasonic sensor | Trig | Pin 2 |
| Ultrasonic sensor | Echo | Pin 9 |
| Servo | Red | 5V |
| Servo | Brown | GND |
| Servo | Orange | Pin 12 |

The Elegoo only has one regular 5V pin, so the sensor and servo share it through the breadboard.

## Designing the Mount

I drew the bracket in Fusion 360 and went through three versions of it.

![Three versions of the sensor bracket in Fusion 360](Photos/All%203%20Brackets.png)

| Version | What was wrong | What I changed |
|---|---|---|
| v1 | The 6 mm hole was too small for the round part of the servo arm, so the bracket wouldn't sit flat | Made the hole 9 mm and added a slot so the arm sits straight |
| v2 | The sensor was loose in the eye holes, and parts on the front of the board kept it from sitting flat | Went from 17.1 mm to 16.3 mm eye holes, made the slot tighter, and cut two notches |
| v3 | This is the one I'm using | |

### Measurements

| Part | What I measured | What I designed |
|---|---|---|
| Space between the eyes | 26.5–27 mm | 26.75 mm |
| Eye diameter | about 16.5 mm | 17.1 mm in v1 and v2, 16.3 mm in v3 |
| Sensor board | 45 × 20 mm | 52 × 24 mm back plate |
| Servo arm | 18.5 × 10 × 1.2 mm | 38 × 10.2 × 1.4 mm slot, so the arm fits facing either way |

### Why My Design Choices?

- **Bigger eye holes at first:** I made them 0.6 mm bigger than the eyes because prints tend to come out a little small. That turned out to be too much, so I tightened them in v3.
- **Sensor upside down:** the four pins stick out of the bottom of the board. Flipping it points them up, so the wires stay out of the way.
- **Rounded inside corner:** that corner takes the most stress, and rounding it makes it less likely to snap.

### The Servo Base

The base holds the servo still while the top turns. In my first one, the servo pocket was too tight and there wasn't enough room for the wires, so I made both bigger.

| | v1 | v2 |
|---|---|---|
| Servo pocket | 22.8 × 12.4 mm | 23.6 × 13.0 mm |
| Wire opening | 8.5 × 6 mm | 11 × 7 mm |

<img src="Photos/Base%20Version%201.png" alt="The servo base in Fusion 360" width="420">

## What Went Wrong?

**Problem 1: The bracket wouldn't sit flat**

- **Why:** my 6 mm hole was smaller than the round part of the servo arm.
- **Fix:** I made it 9 mm and added a slot for the arm.

**Problem 2: The sensor kept saying "No echo"**

- **Why:** it was a bad connection on the breadboard, not a bad sensor.
- **Fix:** I tested the sensor by itself, powered it straight from the Elegoo, and it worked. Then I moved the power to a different spot on the breadboard.

**Problem 3: The base spun**

- **Why:** when the servo turns the top one way, it pushes the base the other way.
- **Fix:** the base has to be held down so only the top moves.

**Problem 4: The top drooped**

- **Why:** hot glue wasn't strong enough to hold the bracket level on the servo arm.
- **Fix:** I'm still improving this one. My next design slides the sensor into grooves and centers it over the servo.

<img src="Photos/Bracket%20Drooping.jpg" alt="The bracket tilting on the servo arm" width="360">

## What I Learned

- Being accurate and precise with your measurements is crucial to getting 3D-printed parts to fit. Even 0.2 mm changed how tight the slot was.
- I learned how to wire a breadboard, and how to find a problem by testing one part at a time instead of guessing.
- If I were to reattempt this project, I would print a small test piece to check the fit before printing the whole part.

## Next Steps

- Test the accuracy against a tape measure
- Print and test the slide-in sensor holder
- Get the buzzer working (the code has it on pin 8, so it beeps faster as something gets closer)

## How to Run It

1. Wire everything using the table above.
2. Open **SonarScanner.ino** (in the Code folder) in the Arduino IDE and upload it to the board.
3. Close the Serial Monitor, because only one program can use the port at a time.
4. Open **SonarDisplay.pde** in Processing, change `COM3` to your port, and press Run.

## What's in Here

| Folder | What's inside |
|---|---|
| [Code](Code) | The Arduino code and the Processing radar screen |
| [3D Models](3D%20Models) | The 3D models. Click any of them to spin it around right on GitHub |
| [Photos](Photos) | Photos and Fusion 360 screenshots |

## Credits

The code is adapted from the [How To Mechatronics Arduino Radar Project](https://howtomechatronics.com/projects/arduino-radar-project/). I used AI tools to help with my code changes and to model the v2 base and the slide-in sensor holder from my measurements.

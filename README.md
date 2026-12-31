# Elegoo/Arduino Sonar Scanner with a Custom 3D Printed Mount

I built a sonar scanner that is able to detect objects in close proximity, exploring my curiosity of the defense industry through engineering. The part I designed myself was the mount, which connects to the top of the servo motor and gives a space to put the sound detector, connecting all the parts into one sonar scanner.

![The sonar scanner running](Photos/Demo.gif)

[Watch the full video](Photos/Demo%20Video.mp4)

## How Does It Work?

The sensor works by sending out sound waves as a pulse and listening for the echo. The formula for this is (time x speed of sound) / 2. The division by two is because the sound has to travel to the object and back.

## Hardware

- Elegoo Mega 2560 board
- HC-SR04 ultrasonic sensor
- SG90 micro servo
- 830-point breadboard
- Jumper wires
- Sensor mount (custom bracket designed in Fusion 360)

## Wiring

- Sensor: Trig to pin 2, Echo to pin 9
- Servo: orange wire to pin 12
- Both: power to 5V and ground to GND

<img src="Photos/Wiring.jpg" alt="The wiring" width="420">

## Code

I started by importing code from the [How To Mechatronics Arduino Radar project](https://howtomechatronics.com/projects/arduino-radar-project/) and changed the degrees at which the servo moves to understand that part of the code. It now goes from 5 to 175 degrees.

## Measurements

- Eye spacing: 26.5 mm, designed at 26.75 mm
- Eye diameter: 16.5 mm, designed at 17.1 mm, then 16.3 mm in version 3
- Board size: 45 x 20 mm, designed the back plate to be 52 x 24 mm, allowing for room
- Servo arm: 18.5 x 10 x 1.2 mm, designed a 38 x 10.4 x 1.4 mm slot so the arm could fit in either direction

![My three brackets in Fusion 360](Photos/All%203%20Brackets.png)

Printed brackets: version 2 (black) and version 3 (white).

![My printed brackets](Photos/Printed%20Brackets.jpg)

The slot underneath for the servo arm:

![The underside of the brackets](Photos/Printed%20Brackets%20Underside.jpg)

## Why My Design Choices?

I made the eye holes 0.6 mm bigger than the eyes so there was enough room for them to fit, and because prints naturally tend to shrink a little based on my printer settings. It ended up too loose, so I made them smaller in version 3.

## What Went Wrong?

**Problem 1:** After printing my first prototype of the bracket, I immediately found that the hole was too small to fit the top of the servo arm. I made it bigger and added a slot for the arm.

**Problem 2:** The sensor kept saying "No echo." It was a bad connection on the breadboard, so I moved the wires and it worked.

**Problem 3:** The top drooped because hot glue wasn't strong enough to hold it. I fixed it with plastic glue and reinforced it with super glue. The video at the top is the final product.

<img src="Photos/Bracket%20Drooping.jpg" alt="The bracket drooping" width="320">

## Build Log

**December 19:** I created the design of the bracket and wired the servo motor and Mega controller to a breadboard, getting ready to match the code to my wiring. I also designed the first prototype that joins the ultrasonic sensor, servo motor, and bracket into one.

## What I Learned

I learned that being very accurate and precise with your measurements is crucial to getting a proper fit for your printed parts.

I also learned how to wire breadboards and circuits while using parts to create a working radar project.

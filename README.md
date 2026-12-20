# Ultrasonic Sonar Scanner with a Custom 3D-Printed Sensor Mount

An Arduino-based sonar "radar" that sweeps an HC-SR04 ultrasonic sensor back and forth on an SG90 servo and draws detected objects on a live radar screen. I designed and 3D-printed the sensor-to-servo mount myself in Fusion 360 and iterated on it after test fits.

> **TODO:** Add a photo of the finished build and a short demo video here.

---

## What it does
- The servo sweeps the sensor from 15° to 165° and back.
- At each angle the HC-SR04 sends an ultrasonic pulse and times the echo.
  Distance = (echo time × speed of sound) ÷ 2, since the sound travels out and back.
- The Arduino sends `angle,distance` to the laptop over USB, and a Processing sketch draws a live radar display.

## Hardware
| Part | Source |
|---|---|
| Elegoo Mega 2560 board | Elegoo Mega 2560 Most Complete Starter Kit |
| HC-SR04 ultrasonic sensor | Kit |
| SG90 micro servo | Kit |
| 830-point breadboard + jumper wires | Kit |
| Sensor mount (bracket) | **Designed by me** in Fusion 360, printed in PLA |

## Wiring
| Component | Pin | Mega 2560 |
|---|---|---|
| HC-SR04 | VCC | 5V (via + rail) |
| HC-SR04 | GND | GND (via − rail) |
| HC-SR04 | Trig | D2 |
| HC-SR04 | Echo | D9 |
| SG90 servo | Red | 5V (via + rail) |
| SG90 servo | Brown | GND (via − rail) |
| SG90 servo | Orange (signal) | D12 |

> **TODO:** Add a wiring photo.

## Software
The Arduino sketch and Processing radar display are adapted from the
[How To Mechatronics Arduino Radar Project](https://howtomechatronics.com/projects/arduino-radar-project/).

**Changes I made:**
- Fixed a typo in the original sketch (`#include <Servo.h>.`)
- Updated the pins and serial port for my Mega 2560 setup
- **TODO:** List any other changes (for example, a timeout on `pulseIn` so the sweep doesn't stall when there's no echo)

---

## Sensor mount design (Fusion 360)

### Requirements
- Hold the HC-SR04 facing forward with both transducers ("eyes") unobstructed
- Attach to the SG90's single-sided servo arm and rotate with it
- Leave the servo free to sweep (nothing touching the servo body)
- Print without supports on a hobby 3D printer

### Measurements
| Feature | Measured | Design value |
|---|---|---|
| Eye spacing (center to center) | 26.5–27 mm | 26.75 mm |
| Eye diameter | ~16.5 mm (spacing − 10 mm gap) | 17.1 mm hole (+0.6 mm clearance) |
| Board size | ~45–49.5 × 20 mm | 52 × 24 mm back plate |
| Servo arm | ~18.5 mm long, ~10 mm wide, ~1.2 mm thick | 38 × 10.4 × 1.4 mm slot |

### Design decisions and why
- **L-shaped bracket** (52 × 24 × 2.5 mm plate, 22.5 × 3 mm base): simple to print and strong enough for a light sensor.
- **Sensor mounted upside down:** the HC-SR04's header pins stick out the bottom edge, so flipping the sensor keeps the pins clear of the base and routes the wires up and away from the servo.
- **0.6 mm clearance on the eye holes:** FDM prints come out slightly undersized, so the holes need extra room.
- **2 mm fillet on the inside corner:** the corner is the highest-stress point, and rounding it spreads the stress.
- **Printed on its side:** layer lines wrap around the corner instead of running across it, so the corner is less likely to snap.

### Design iterations
| Version | Problem found | Cause | Fix |
|---|---|---|---|
| v1 (CAD) | Eye holes didn't cut | Extrude wasn't set to **Cut** | Re-ran the extrude as a cut and checked by hiding the sketches |
| v1 (print) | Bracket wouldn't sit flat on the servo arm | 6 mm clearance hole was smaller than the arm's center hub | Measured the hub and widened the hole to 9 mm |
| v1 (print) | Bracket didn't stay balanced/aligned on the arm | Nothing located the arm under the base | Added a 38 × 10.4 × 1.4 mm slot so the arm presses in and stays straight |
| Assembly | Servo horn screw wouldn't go in by hand | Self-tapping screw cuts its own threads in the plastic shaft | Used a press fit on the splined shaft; the sensor is light enough that it holds |

> **TODO:** Add a photo of v1 next to v2, and Fusion screenshots.

### Assembly
1. Center the servo (run the sketch and stop it at about 90°).
2. Press the single-sided arm onto the shaft, pointing sideways.
3. Press the arm into the bracket's slot and glue it (glue only between the arm and the bracket, never on the servo body).
4. Insert the sensor upside down from behind, eyes through the holes.
5. Connect the jumper wires with some slack so they don't pull during the sweep.

---

## Results
> **TODO:** Radar screenshot, demo video, and how well it detected objects at different distances.

## What I learned
> **TODO:** 2–4 sentences in your own words, e.g. measuring before designing, designing in clearance for 3D printing, and iterating after test fits.

## Next steps
- Trace the servo arm's exact outline (Fusion canvas) for a perfect-fit slot
- Test distance accuracy against a tape measure and plot the error
- Correct the speed of sound for air temperature using the kit's DHT11 sensor

## Repo layout
```
/code     Arduino sketch + Processing radar sketch
/cad      Fusion 360 file (.f3d) and STL files for v1 and v2
/images   Photos, screenshots, wiring
```

## Credits
Radar sketch and Processing display adapted from How To Mechatronics. Sensor mount designed by me.

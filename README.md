# esp32-arduino-log-from0

My hands-on journey learning Arduino, ESP32, and embedded hardware from scratch.

## Also see
- Build logs and photos: (https://hackaday.io/nemo.s4) -Main Portfolio
----------------------------------------------------------------------------------

## What This Is
A running log of everything I'm building and learning with Arduino, ESP32,
sensors, and circuits — code, notes, and small projects as I go, starting
from zero.

----------------------------------------------------------------------------------

## Background
Started August 2026. Following Paul McWhorter's ESP32/Arduino series, also following Math and Science "Engineering Circuit Analysis",
building toward a future in computer hardware engineering.

----------------------------------------------------------------------------------

## Structure
Each folder is a small project or exercise, roughly in the order I did them
(e.g. `01- esp32 blink`, `02- LED blink`, ...).

----------------------------------------------------------------------------------

## Progress log
- 8/25/26 — repo created, starting from bread boarding basics

## 02 — SOS Morse Code Blink
Blinks an LED in Morse code SOS pattern (short-short-short, long-long-long, short-short-short) on an ESP32 Dev Module, following along with Paul McWhorter's Arduino course.

**Hardware:** ESP32 Dev Module, LED + 220Ω resistor on GPIO 4
**Concepts:** ESP32 GPIO pin numbers, named variables, pinMode(), debugging wiring vs. code

## What I learned
- Translating Arduino Uno pin numbers to ESP32 GPIO numbers (they don't map 1:1)
- Using named variables (`blueLEDpin`, `fastBlink`, `slowBlink`) instead of hard coded numbers, so pin and timing values only need to change in one place
- Debugging: moved my jumper wire to test a different GPIO but forgot to update `pinMode()` to match — LED stayed dark even though the code "worked." Fixed by keeping the pin number in a single variable so code and wiring can't drift apart.


## 03 — LED Patterned Blink (9/15/26)
Branched out from my imagination after learning variables from Paul McWhorter.

**Concepts:** wiring multiple LEDs, resistors, jumper wires, GND, patterned blink code

## What I learned
- How to wire 4 LED with resistors, jumper wires, and wires to GND
- How to code a patterned LED blink


## 04 — LED Brightness Comparison (9/21/26)
After learning the analogWrite variable, I branched out on my own imagination and made a LED Brightness Comparison. One LED has low brightness (5) and the other has high brightness (243) showing comparison.

**Concepts:** analogWrite

## What I learned
- How to use the analogWrite variable


## 05 — Area Circumference Serial Print (10/3/26)
Prints the area and circumference of a circle to the Serial Monitor. The radius starts at 2 and grows by 0.5 every second.

**Concepts:** float variables, Serial.print vs Serial.println, built-in PI constant, delay()

## What I learned
- Serial.print() keeps output on one line, and Serial.println() ends the line
- Arduino already defines PI, so declaring my own `float PI` caused a compile error (fixed by deleting it)
- Area grows with r² while circumference grows with r, so area pulls ahead as the radius increases

## Example output
A Circle With Radius of 5.00 Has an area of 78.54 and a Circumference of 31.42


## 06 — Potentiometer Voltage Reader (10/04/26)
Reads the voltage from a potentiometer on GPIO 36 and prints it to the Serial Monitor.

**Concepts:** analogRead, potentiometer (voltage divider), ADC, Serial.print

## What I learned
- A potentiometer's middle leg outputs a voltage between 0V and 3.3V depending on the knob position
- analogRead() returns a raw number (0–4095 on the ESP32's 12-bit ADC), not a voltage, so it has to be converted: voltage = reading × 3.3 / 4095
- Wiring: outer legs go to 3.3V and GND, the middle leg goes to GPIO 36
- Debugging: trouble placing correct wires to its pins, learned that the 2 legs, one has to go to the 3.3V, and the other goes to GND, while the lone leg goes to its designated pin.
## Example output
Raw: 2048 | Voltage: 1.65 V


## 07 — Potentiometer-Controlled LED (10/17/26)
Turning the potentiometer on GPIO 36 controls the LED on GPIO 22, and the voltage reading still prints to the Serial Monitor.

**Concepts:** analogRead, ADC, mapping a reading to an output, LED + resistor, Serial.print, if/else statements

## What I learned
- Combined the voltage reader from project 06 with an LED output, so the knob position changes what the LED does
- The LED is wired through a resistor on GPIO 22 to protect it
- Added if/else statements to make the LED either turn on when values are above 3.0 or turn off when under 3.0
- Debugging: learned that some GPIO pins are input only, so I had to switch the wirings to make it work.

## Example output
Raw: 3100 | Voltage: 2.50 V | LED: OFF


## 08 — Dimmable LED with Potentiometer (10/25/26)

Turning the potentiometer on GPIO 33 smoothly dims and brightens the blue LED on GPIO 22 using PWM, and the brightness value prints to the Serial Monitor.

**Concepts:** analogRead, analogWrite, PWM, scaling a range, float variables, pinMode, Serial.println, delay, LED + resistor

### What I learned
- The ESP32 analogRead gives values from 0 to 4095, but analogWrite expects 0 to 255, so I had to scale one range to the other
- The scaling formula (255./4095.) * potVal turns the pot reading into a brightness value
- The decimal points in 255. and 4095. make it use decimal math, so the result isn't rounded down to 0 like it would be with whole numbers
- Storing the result in a float (LEDVal) keeps the brightness values smooth
- Combined the potentiometer reading from earlier projects with analogWrite from the brightness test, so the knob controls how bright the LED is instead of just turning it on and off


## 09 — For Loop: Two Blinking LEDs (11/01/26)

Uses two for loops to blink a yellow LED on GPIO 23 (2 blinks) and a red LED on GPIO 22 (3 blinks) on the ESP32, repeating forever.

**Concepts:** for loops, loop counter, variables, pinMode, digitalWrite, delay, LED + resistor

### What I learned
- A for loop has three parts: start, condition, and increment, e.g. for (j = 1; j <= yellowBlink; j = j + 1)
- Storing pins, blink counts, and delay times in variables means I change one value at the top instead of editing the loop
- Each LED gets its own loop, so the yellow blinks 2 times, then the red blinks 3 times
- One counter (j) can be reused for both loops since they run one after the other


## 10 — Serial Input: User-Controlled Blinks (11/14/26)

Type a number into the Serial Monitor and the red LED on GPIO 23 blinks that many times on the ESP32.

**Concepts:** Serial.begin, Serial.println, Serial.available, Serial.parseInt, while loop, for loop, variables, pinMode, digitalWrite, delay, LED + resistor

### What I learned
- Serial.available() tells me if the user has typed anything, so a while loop can wait for input
- Serial.parseInt() reads the number I type and stores it in a variable
- The for loop count comes from the user (numBlinks) instead of a fixed number

### Debugging
- A semicolon after the for statement ends the loop early, so the LED only blinked once

### Example output
How many blinks do you want:
3  → LED blinks 3 times


## 11 — Serial Input: Buzzer Alarm (11/29/26)

Type a number into the Serial Monitor. If it's above 10, the buzzer on GPIO 13 sounds for 2 seconds and the ESP32 prints "Oh no, take cover!!". Otherwise it prints "You're safe...".

**Concepts:** Serial.begin, Serial.println, Serial.available, Serial.parseInt, Serial.read, while loop, if/else, variables, pinMode, digitalWrite, delay, buzzer

### What I learned
- if/else lets the ESP32 choose between two outcomes based on what the user types
- Serial.print and Serial.println can echo the user's input back so I can see what it read
- Printing the prompt in setup() instead of loop() shows it once on startup

### Debugging
- Upload failed with "Wrong boot mode detected", fixed by holding the BOOT button while uploading
- The prompt didn't show until I typed something because it printed before the Serial Monitor opened
----------------------------------------------------------------------------------


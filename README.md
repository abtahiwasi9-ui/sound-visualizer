# Sound-reactive LED visualizer

Three LEDs that react to music in real time. My first electronics project: before this I had never soldered, used a breadboard or programmed an ESP32. Built September to October 2026.

![The LEDs reacting to my voice, then to music](photos/demo.gif)

**Full video with sound (21 seconds):**



https://github.com/user-attachments/assets/60eddc1f-a63d-4d72-bcec-b6468ba80176



The steady red light is the ESP32's power light. The three modules on the breadboard are the ones that react.

| | |
|---|---|
| Board | ESP32 DevKit V1 |
| Microphone | MAX4466 amplifier module |
| LEDs | 3x WS2812, chained |
| Library | [FastLED](https://github.com/FastLED/FastLED) |
| Power | USB |

## How it works

The microphone turns sound into a voltage, and the ESP32 reads it as a number. The code keeps a slow-moving average of that number and checks how far each new reading jumps above it. The size of the jump decides which LED lights up:

| Jump above average | Light |
|---|---|
| 100 to 199 | LED 1, pink |
| 200 to 299 | LED 2, orange |
| 300 or more | LED 3, blue |

It compares against an average instead of a fixed number so that it reacts to sudden sounds, like a beat, instead of steady background noise. It responds to how loud the sound is, not its pitch.

On video the orange looks yellow and the blue looks almost white, because the LEDs are so bright.

## Wiring

| From | To |
|---|---|
| Mic VCC | ESP32 3V3 |
| Mic GND | ESP32 GND |
| Mic OUT | GPIO39 (labeled VN) |
| LED 1 DI | GPIO13 (labeled D13) |
| LED 1 DO | LED 2 DI |
| LED 2 DO | LED 3 DI |
| 5V on each LED | ESP32 VIN |
| GND on each LED | ESP32 GND |

![The finished build](photos/01-finished-build.jpg)

## What went wrong

**My first wiring shorted every mic pin together.** The holes in each breadboard row are connected, and I had put all five mic pins in the same row. The LED module had the same problem.

| First wiring | First time soldering |
|---|---|
| ![First wiring, with all the mic pins in one row](photos/02-first-wiring.jpg) | ![My first solder joints](photos/03-first-soldering.jpg) |

**I burned out a microphone.** My first mic, a MAX9814, was stuck at its highest reading. I ran a wire from its gain pin to ground to make it less sensitive, and then I smelled smoke. I unplugged it, let it cool and tested each part on its own. The ESP32 and the LED still worked, but the mic only read zeros. I never confirmed the exact cause.

**A new mic had a short, and a multimeter caught it.** I bought a multimeter and learned to use it before powering the replacements. One of the mics I had just soldered read 5 ohms between power and ground, while the good ones read about 160. I never plugged that one in.

**The code was reading the wrong pin.** For a long time the readings were random and changed when I touched the board. The mic was on GPIO39, but the code was reading GPIO34, which had nothing connected to it.

**None of the LEDs lit up when I added two more.** I hadn't connected power to the first one.

![Wiring the three LEDs](photos/04-wiring-three-leds.jpg)

## Run it

1. Install the FastLED library in the Arduino IDE.
2. Open [`sound_visualizer/sound_visualizer.ino`](sound_visualizer/sound_visualizer.ino).
3. Select your ESP32 board and port, then upload.
4. Open the Serial Monitor at 115200 to see the live reading and the average. If the lights are too sensitive or not sensitive enough, change the 100, 200 and 300 in the code.

I learned the wiring and wrote the code with help from Claude, an AI assistant.

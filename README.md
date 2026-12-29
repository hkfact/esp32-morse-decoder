# ESP32 Morse Code Decoder

Tap Morse code on a single button and read the decoded text on a **128x64 I2C OLED (SSD1306 driver)**.

![Project photo](docs/photo.jpg)

## Demo Video

<video width="100%" controls>
  <source src="docs/video.mp4" type="video/mp4">
</video>

## Features

- Decodes letters A-Z and digits 0-9
- Shows the dots and dashes as you type, with the decoded message below
- Ends letters and words automatically using pauses
- Shows `?` for an unknown sequence

## Hardware

| Part    | Details                                                     |
| ------- | ----------------------------------------------------------- |
| Board   | ESP32 Dev Module                                            |
| Display | 128x64 monochrome OLED, I2C, SSD1306 driver, address `0x3C` |
| Input   | 1 momentary push button                                     |
| Other   | Breadboard, jumper wires, USB cable                         |

## Wiring

![Wiring diagram](docs/wiring.svg)

| From         | To ESP32 |
| ------------ | -------- |
| OLED VCC     | 3V3      |
| OLED GND     | GND      |
| OLED SCL     | GPIO 18  |
| OLED SDA     | GPIO 19  |
| Button leg A | GPIO 5   |
| Button leg B | GND      |

> The sketch sets SDA to GPIO 19 and SCL to GPIO 18, which are not the usual ESP32 defaults (21 and 22).
>
> This was done because of space limitation of the breadboard a way to solve that can be two breadboards side by side and put the esp32 in the middle keep in mind that if you switch the connections you will need to modify the code in the button configuration section.
>
> On a 4-pin push button, use two diagonally opposite legs, because some legs are connected internally.

## Getting started

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and the **esp32** board package by Espressif.
2. In the Library Manager, install **Adafruit SSD1306** and **Adafruit GFX Library** (accept the dependencies).
3. Open `morse_decoder/morse_decoder.ino`, select **ESP32 Dev Module** and your port.
4. Click **Upload**.

## Usage

| Action                       | Result            |
| ---------------------------- | ----------------- |
| Press for less than 0.5 s    | Dot `.`           |
| Press for 0.5 s or more      | Dash `-`          |
| Pause for 1 s                | Letter is decoded |
| Pause for about 4 s in total | A space is added  |

Example: `...` `---` `...` gives **SOS**.

To change the timing, edit `DOT_DASH_TIME`, `LETTER_TIMEOUT` and `WORD_TIMEOUT` at the top of the sketch.
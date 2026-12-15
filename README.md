## 🚧 TO ADD (delete this section when done)

- [ ] **Upload the code.** The repo only has README.md and LICENSE. Add the sketch as `f1_lights/f1_lights.ino` (the Arduino IDE needs the folder and file names to match), and optionally `diagram.json` and `libraries.txt` from Wokwi
- [ ] **Demo GIF or video** (5–10 s of the lights going out and a time on the OLED), saved as `docs/demo.gif` and shown under the intro with `![Demo](docs/demo.gif)`
- [ ] **Wiring diagram:** a screenshot of the Wokwi circuit as `docs/wiring.png`, shown under Wiring with `![Wiring diagram](docs/wiring.png)`
- [ ] **Photo of the real build** as `docs/build.jpg`, if you built it on hardware
- [ ] **Hardware table:** check the exact ESP32 board, the resistor value and the buzzer type (`tone()` needs a passive buzzer)
- [ ] **What I learned:** add a bug you hit and how you fixed it
- [ ] **Repo About box** (gear icon on the repo page): a one-line description, the Wokwi link as the website, and topics like `esp32`, `arduino`, `wokwi`, `oled`

# F1 Lights Reaction Timer

An ESP32 game that recreates a Formula 1 race start. Five red lights come on one by one, then go out after a random delay, and you hit the button as fast as you can. Your reaction time shows on an OLED screen in milliseconds, and your top 5 times are saved on a leaderboard that survives a restart.

🧪 [Try it in Wokwi](https://wokwi.com/projects/480902183433964545)

## Features

- Five-light F1 start sequence, one light per second, with a beep as each light comes on
- Random hold of 0.2–3 s before lights out as per F1 regulations
- Reaction time measured with `millis()` and shown on a 128×64 OLED
- Jump-start detection: pressing while the lights are coming on or held counts as a jump start
- "Chill Out!" warning if you press during the "Get Ready..." screen
- Top 5 leaderboard stored in the ESP32's flash with the `Preferences` library
- Short buzzer tune when you set a time that makes the leaderboard
- Custom F1 logo bitmap on the start screen

## How it works

1. **Waiting:** the OLED shows the F1 logo with "Press to Start!".
2. **Get ready:** after the press, "Get Ready..." shows for 1 s. Pressing here shows "Chill Out! The Lights Ain't Up Yet!".
3. **Lights on:** the five LEDs light one per second, each with a short beep.
4. **Random hold:** all five stay lit for a random 200–3000 ms (`random(200, 3001)`, seeded with `esp_random()`).
5. **Lights out:** the LEDs turn off, the OLED shows "Lights Out And Away We Go!", and the ESP32 records `lightsOutTime = millis()`.
6. **Press:** `reactionTime = millis() - lightsOutTime` is shown on the OLED, then the leaderboard appears.
7. A press during steps 3–4 is a **jump start**, and no time is recorded.

Instead of `delay()`, the waits during the start sequence use a `waitAndWatch()` helper that loops on `millis()` and polls the button the whole time. That way a jump start is caught at any moment, not only between lights.

## Hardware

| Part | Qty | Notes |
| --- | --- | --- |
| ESP32 DevKitC | 1 | |
| Red 5 mm LED | 5 | |
| 220 Ω resistor | 5 | one per LED |
| Push button | 1 | uses the internal pull-up |
| Passive Buzzer | 1 | driven with `tone()` |
| SSD1306 0.96" I²C OLED (128×64) | 1 | address `0x3C` |
| Breadboard and jumper wires | – | |

## Wiring

| Component | ESP32 pin |
| --- | --- |
| LED 1–5 (through 220 Ω) | GPIO 23, 22, 21, 19, 18 |
| Button | GPIO 17 → button → GND (`INPUT_PULLUP`) |
| Buzzer | GPIO 16 |
| OLED SDA | GPIO 33 |
| OLED SCL | GPIO 32 |
| OLED VCC / GND | 3V3 / GND |

The OLED uses custom I²C pins set with `Wire.begin(OLED_SDA, OLED_SCL)`, because GPIO 21 and 22 (the ESP32's default I²C pins) are used by the lights.

## Build and upload

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and add the ESP32 board package (Boards Manager → "esp32 by Espressif").
2. Install the libraries **Adafruit SSD1306** and **Adafruit GFX** from the Library Manager. `Preferences` comes with the ESP32 core.
3. Open the sketch, select **ESP32 Dev Module**, choose your port and click Upload.
4. On Windows or macOS you may need the [CP210x USB driver](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers).

Or skip the hardware and run it in the [Wokwi simulator](https://wokwi.com/projects/480902183433964545).

## What I learned

- Digital output and current-limiting resistors for LEDs
- Using `INPUT_PULLUP` so a button reads LOW when pressed
- Polling with `millis()` so the button is still read during timed waits
- I²C, and remapping it to other pins on the ESP32
- Saving data to flash with `Preferences` so the leaderboard survives a restart
- Drawing text and bitmaps on an SSD1306 OLED
- A problem that I faced initially was having to rebuild the circuit over and over because I didn't consider the placement of one component. To solve this issue, I planned out roughly where I would like to put all the components first and if I decide to change any of the position I will check if the other components will not be interrupted

## Next steps

- [ ] Two-player mode with a second button
- [ ] A button combo to reset the leaderboard

## Acknowledgements

- F1 logo converted to a byte array with [image2cpp](https://javl.github.io/image2cpp/)
- OLED screen layouts designed with [Lopaka](https://lopaka.app)
- Simulated in [Wokwi](https://wokwi.com)

## License

MIT. See [LICENSE](LICENSE).

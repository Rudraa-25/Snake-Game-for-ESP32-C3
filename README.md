🎮 Nothing-Style Mini Game Console (ESP32-C3)

A minimal, Nothing-inspired snap-on mini game console built using ESP32-C3 Super Mini, a 128×64 monochrome OLED, and a single analog 5-button module.
Designed to attach to the back of a phone (Nothing CMF style) and powered via reverse USB charging.

This project focuses on clean UI, pixel aesthetics, and efficient embedded design, not flashy graphics.

✨ Features

🧠 ESP32-C3 Super Mini (RISC-V, low power)

🖥 1.3″ OLED (128×64) – SH1106 / SSD1306 supported

🎛 5-button control using ONE analog pin (Keyes K845037)

🎮 Multiple built-in mini games

🧩 Menu-based navigation

🧊 Nothing-style pixel UI

🚀 Custom boot animation

🔌 Powered via USB-C reverse charging (no battery)

🕹 Games Included
Game	Description
Snake	Classic grid-based snake with boundaries
Pong (Fast)	Faster paddle + ball physics
Dodge	Reflex game – avoid falling blocks
(More planned)	Runner, Breakout, Reaction Test

Reset button always returns to the main menu.

🧭 Controls

All input is handled using one analog pin.

Button	Function
SW1	LEFT
SW2	UP
SW3	DOWN
SW4	RIGHT
SW5	RESET / BACK TO MENU
🔢 Measured ADC Values (IMPORTANT)

These values are measured from the actual hardware and are locked in code.

Button	ADC Range
LEFT	0 – 200
UP	600 – 800
DOWN	1300 – 1600
RIGHT	2000 – 2400
RESET	3200 – 3500

This avoids overlap and fixes common analog-key issues.

🔌 Hardware Used

ESP32-C3 Super Mini

1.3″ OLED (128×64)

SH1106 (default)

SSD1306 (optional)

Keyes K845037 Analog 5-Key Module

USB-C power (reverse charging)

No battery, no joystick

🔗 Pin Connections
OLED (I2C)
OLED	ESP32-C3
SDA	GPIO 8
SCL	GPIO 9
VCC	3.3V
GND	GND
Buttons
Module	ESP32-C3
SIG	GPIO 0 (ADC)
VCC	3.3V
GND	GND
🧠 Software Stack

Arduino IDE

U8g2 graphics library

ESP32 Arduino Core

Single-file firmware architecture

🧊 Design Philosophy

Monochrome only

Pixel-aligned graphics

No gradients, no icons

Minimal UI inspired by Nothing OS

Product-like feel over demo-like behavior

🚀 Boot Animation

On power-up:

Center dot pulse (glyph-like)

Play-area border draws itself

MINI GAMES title appears

Menu loads

This makes the console feel intentional and premium.

📌 Project Status

✅ Core system stable

✅ Input system solved

✅ Multiple games playable

🚧 More games in progress

🚧 PCB + enclosure planned

🔮 Planned Improvements

More mini games (Runner, Breakout, Reaction)

Sound / haptics

Sleep & wake animation

High-score saving

Custom PCB

Snap-on enclosure (Nothing style)

🙌 Credits

Designed and developed by Rudra
Built as an exploration of embedded UI design, minimal hardware, and creative electronics.
need some changes in the main code

📜 License

Open-source for learning and experimentation.
Feel free to fork, modify, and build upon it.
hello

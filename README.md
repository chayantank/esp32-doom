# 🎮 DOOM on ESP32

A fully playable **DOOM-style FPS game** running on an **ESP32 DevKit V1** with a **128×64 SSD1306 OLED display** and a **joystick + button** for input. Features raycasting-based 3D rendering, enemy AI, shooting mechanics, item pickups, and a level based on Wolfenstein 3D's E1M1.

**An ESP32 port of [doom-nano](https://github.com/daveruiz/doom-nano) by [daveruiz](https://github.com/daveruiz).** The original runs on an Arduino Uno or Nano with buttons. Most of the code here is theirs: the raycasting engine, enemies, level and HUD. I ported it to the ESP32 and changed the controls to an analog joystick.

**ESP32 port:** Chayan Tank

---

## 📸 What It Does

This is a raycaster-based first-person shooter inspired by the original DOOM, running entirely on an ESP32 microcontroller. The game renders a 3D perspective view on a tiny 128×64 monochrome OLED screen at ~15 FPS using an optimized raycasting engine.

### Features
- **Raycasted 3D environment** with gradient-based lighting/shading
- **Enemies (Imps)** with basic AI — they walk toward you, throw fireballs, and perform melee attacks
- **Shooting mechanics** with animated gun sprite and muzzle flash
- **Collectable items** — health medikits and keys
- **HUD** displaying health and key count
- **Intro screen** with DOOM logo
- **Fade-in/fade-out transitions** between scenes
- **FPS counter** displayed during gameplay
- **Level based on Wolfenstein 3D E1M1** stored in PROGMEM

---

## 🧰 Components Required

| Component | Quantity | Notes |
|---|---|---|
| ESP32 DevKit V1 (30-pin) | 1 | Any ESP32 with ADC pins on GPIO 34/35 works |
| SSD1306 OLED Display (128×64, I2C) | 1 | I2C address must be `0x3C` |
| Analog Joystick Module (KY-023) | 1 | Has VRx, VRy analog outputs + SW (click) button |
| Breadboard | 1 | For prototyping connections |
| Jumper Wires (M-M, M-F) | ~10 | For wiring everything together |
| Micro-USB Cable | 1 | For programming and powering the ESP32 |

---

## 🔌 Pin Mapping & Wiring

### OLED Display (I2C — SSD1306 128×64)

| OLED Pin | ESP32 Pin | Notes |
|---|---|---|
| **VCC** | **3.3V** | Power supply (do NOT use 5V) |
| **GND** | **GND** | Ground |
| **SDA** | **GPIO 21** | I2C Data (ESP32 default SDA) |
| **SCL** | **GPIO 22** | I2C Clock (ESP32 default SCL) |

> The display uses I2C address `0x3C` (set in `display.h` line 61). If your display uses `0x3D`, change this value in the code.

### Joystick (Analog — KY-023 or similar)

| Joystick Pin | ESP32 Pin | GPIO | Notes |
|---|---|---|---|
| **VRx** (X-axis) | **GPIO 34** | ADC1_CH6 | Analog input for Left/Right |
| **VRy** (Y-axis) | **GPIO 35** | ADC1_CH7 | Analog input for Forward/Back |
| **SW** (Click) | **GPIO 27** | Digital | Fire button (uses internal pull-up) |
| **+5V / VCC** | **3.3V** | — | Power (3.3V on ESP32) |
| **GND** | **GND** | — | Ground |

> **Joystick thresholds:** The code reads analog values (0–4095 range on ESP32). Left/Up is triggered below `1200`, Right/Down is triggered above `2800`. The joystick center rests around ~2048.

> The **SW (click) button** on the joystick module acts as the fire button. It uses `INPUT_PULLUP` mode — reads `LOW` when the joystick is pressed down. No external resistor needed.

### Wiring Diagram (Text)

```
ESP32 DevKit V1
┌──────────────────────┐
│                      │
│  3.3V ──────┬────── OLED VCC
│             ├────── Joystick VCC
│             │
│  GND ───────┼────── OLED GND
│             └────── Joystick GND
│                      │
│  GPIO 21 (SDA) ───── OLED SDA
│  GPIO 22 (SCL) ───── OLED SCL
│                      │
│  GPIO 34 ──────────── Joystick VRx (X-axis → Left/Right)
│  GPIO 35 ──────────── Joystick VRy (Y-axis → Forward/Back)
│  GPIO 27 ──────────── Joystick SW  (Click → Fire)
│                      │
└──────────────────────┘
```

### Summary Table — All Active Pins

| GPIO | Function | Direction | Type |
|---|---|---|---|
| 21 | I2C SDA (OLED) | Bidirectional | I2C |
| 22 | I2C SCL (OLED) | Output | I2C |
| 34 | Joystick X-axis | Input | Analog (ADC) |
| 35 | Joystick Y-axis | Input | Analog (ADC) |
| 27 | Joystick SW (Fire) | Input | Digital (Pull-up) |

> **Note:** GPIO 34 and 35 are input-only pins on the ESP32 — they cannot be used as outputs. This is fine since we only read analog values from them.

---

## 🛠️ Software Setup (Arduino IDE)

### 1. Install Arduino IDE
Download from [arduino.cc](https://www.arduino.cc/en/software) (version 2.x recommended).

### 2. Add ESP32 Board Support
1. Open **Arduino IDE → Preferences**
2. In **Additional Board Manager URLs**, add:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. Go to **Tools → Board → Boards Manager**
4. Search for **"esp32"** and install **"esp32 by Espressif Systems"**

### 3. Install Required Libraries
Go to **Sketch → Include Library → Manage Libraries** and install:

| Library | Author | Notes |
|---|---|---|
| **Adafruit SSD1306** | Adafruit | OLED display driver |
| **Adafruit GFX Library** | Adafruit | Graphics primitives (dependency of SSD1306) |

> When installing Adafruit SSD1306, it will prompt you to also install Adafruit GFX and Adafruit BusIO — click **"Install All"**.

### 4. Select Board & Port
1. **Tools → Board** → Select **"ESP32 Dev Module"** (under ESP32 Arduino)
2. **Tools → Port** → Select the COM port where your ESP32 is connected
3. Leave all other settings at defaults:
   - Upload Speed: `921600`
   - Flash Frequency: `80MHz`
   - Partition Scheme: `Default 4MB with spiffs`

---

## 📤 Upload Instructions

1. **Connect** your ESP32 to your computer via Micro-USB
2. **Open** the `Doom.ino` file in Arduino IDE (it will load all the other `.h` and `.cpp` files automatically since they're in the same folder)
3. **Verify** the sketch by clicking the ✓ (checkmark) button — it should compile without errors
4. **Upload** by clicking the → (arrow) button
5. If the upload fails with a connection error, **hold the BOOT button** on your ESP32 while the IDE shows `"Connecting..."`, then release it once upload begins
6. Open **Serial Monitor** (Tools → Serial Monitor, set baud to `115200`) to see debug output

> **First boot:** The OLED should display the DOOM logo intro screen. Press the fire button (GPIO 27) to start the game.

---

## 🎮 Controls

| Input | Action |
|---|---|
| Joystick Up (Y-axis < 1200) | Move Forward |
| Joystick Down (Y-axis > 2800) | Move Backward |
| Joystick Left (X-axis < 1200) | Turn Left |
| Joystick Right (X-axis > 2800) | Turn Right |
| Fire Button (GPIO 27) | Shoot / Start Game |
| Joystick Left + Right simultaneously | Return to Intro Screen |

---

## 📂 Project Structure

```
Doom/
├── Doom.ino          # Main game loop, raycaster, entity management, rendering
├── constants.h       # All pin definitions, game tuning constants, display settings
├── display.h         # OLED rendering engine (pixel, line, sprite, text drawing)
├── SSD1306.h         # Display object declaration and clearRect helper
├── SSD1306.cpp       # Adafruit_SSD1306 display instance (128×64, I2C, no reset)
├── input.h           # Input function declarations, SNES controller button enum
├── input.cpp         # Joystick analog reads & fire button digital read
├── entities.h        # Player, Entity, StaticEntity structs and factory macros
├── entities.cpp      # Entity and StaticEntity creation functions
├── types.h           # Core types: Coords, UID, entity type constants (wall, enemy, etc.)
├── types.cpp         # UID creation, distance calculation, coordinate helpers
├── level.h           # Level map data (Wolfenstein 3D E1M1) stored in PROGMEM
├── sprites.h         # All bitmap sprites (logo, gun, enemies, items, font, gradients)
├── sound.h           # Sound stubs (sound is disabled — all sounds are dummy/no-op)
└── README.md         # This file
```

---

## 🧠 How It Works

### Raycasting Engine
The core rendering uses a **DDA (Digital Differential Analyzer) raycasting algorithm** — the same technique used by Wolfenstein 3D. For each vertical column of the screen:
1. A ray is cast from the player's position into the map
2. The ray steps through the grid until it hits a wall
3. The wall distance determines the height of the vertical line drawn
4. Gradient dithering patterns simulate lighting based on distance

### Entity System
- Entities (enemies, fireballs, items) are spawned dynamically as they come into the player's view
- Up to **10 active entities** at a time (memory-limited)
- Enemies have a state machine: `STAND → ALERT → FIRING/MELEE → HIT → DEAD`
- Fireballs travel in the direction they were thrown and collide with walls

### Display Optimization
The code uses `OPTIMIZE_SSD1306` to bypass Adafruit's `drawPixel()` and writes directly to the display buffer for better performance. The rendering viewport is 128×56 pixels (bottom 8 pixels are reserved for the HUD).

### Memory Management
- The level map uses **4 bits per tile** (packed two per byte) stored in `PROGMEM` to save RAM
- Sprites and font data are also stored in `PROGMEM`
- A **Z-buffer** is maintained for proper sprite depth sorting

---

## ⚠️ Troubleshooting

| Problem | Solution |
|---|---|
| **OLED shows nothing** | Check I2C wiring (SDA→21, SCL→22). Verify address is `0x3C` — some displays use `0x3D`. Run an I2C scanner sketch to verify. |
| **Joystick doesn't respond** | Make sure VRx→GPIO34 and VRy→GPIO35. These are ADC1 pins. Do NOT use ADC2 pins (they conflict with WiFi). |
| **Joystick axes are swapped** | Swap the `JOY_X` and `JOY_Y` pin definitions in `constants.h` |
| **Joystick is inverted** | Flip the `<` and `>` comparisons in `input.cpp` for the affected axis |
| **Upload fails** | Hold the **BOOT** button during upload. Make sure the correct port is selected. |
| **Serial shows "SSD1306 allocation failed"** | The display isn't detected on I2C. Check wiring and power. |
| **Game is too slow** | This is normal — it targets ~15 FPS on an ESP32. The `FRAME_TIME` in `constants.h` controls this. |

---

## 🔧 Customization

### Changing Pin Assignments
Edit [`constants.h`](constants.h) to change any pin:
```cpp
#define JOY_X      34    // Joystick X analog pin
#define JOY_Y      35    // Joystick Y analog pin
#define K_FIRE     27    // Fire button digital pin
```

### Adjusting Joystick Sensitivity
Edit [`input.cpp`](input.cpp) — change the threshold values:
```cpp
bool input_left()  { return analogRead(JOY_X) < 1200; }  // Lower = more sensitive
bool input_right() { return analogRead(JOY_X) > 2800; }  // Lower = more sensitive
```

### Tweaking Game Speed
Edit [`constants.h`](constants.h):
```cpp
#define FRAME_TIME          66.666666   // ms per frame (~15 FPS). Lower = faster
#define ROT_SPEED           .12         // Turn speed
#define MOV_SPEED           .2          // Walk speed
```

---

## 📜 Credits & License

- **Original game and engine:** [doom-nano](https://github.com/daveruiz/doom-nano) by [daveruiz](https://github.com/daveruiz), with display and sound work by [@miracoly](https://github.com/miracoli), as credited there
- **Sprites:** the original project took them from [The Spriters Resource](https://www.spriters-resource.com)
- **DOOM** is a registered trademark of id Software / Bethesda Softworks
- Raycasting algorithm based on [Lode's Raycasting Tutorial](https://lodev.org/cgtutor/raycasting.html)
- Level layout based on **Wolfenstein 3D E1M1**
- ESP32 port and joystick controls by **Chayan Tank**

This project is for **educational and personal use only**. Not affiliated with id Software.

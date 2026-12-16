# Bouncing Balls on SSD1306 OLED
## Summary
This project is simple animation of bouncing balls in the SSD1306 OLED. It uses the ESP32-H2 board as the microcontroller and the SSD1306 OLED as the display.

## Pinout

| OLED Pin | ESP32-H2 Pin |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO12 |
| SCL | GPIO22 |

> Use 3V3, not 5V. Check the labels on your OLED. Many boards order the pins GND, VCC, SCL, SDA.

## First Time Setup
1. **Install [VS Code](https://code.visualstudio.com/download) and [Git](https://git-scm.com/install/windows)**
2. **Clone the repo**
3. **Run setup.ps1, then restart**\
    First time on a new computer? In the project folder terminal run :
    ```powershell
    powershell -ExecutionPolicy Bypass -File setup.ps1
    ```
    Then restart your computer.\
    This powershell script will enable long paths
4. **Import the profile** - In VSCode do the following
    1. Gear icon -> Profiles
    2. Click the dropdown arrow next to "New Profile" -> Import Profile....
    3. Pick **ESP32_H2_MINI1.code-profile**. It Creates the profile and installs all its extensions (pioarduino, C/C++, Powershell) automatically.
5. **Install Pioarduino Core**\
    Click the button on the pioarduino welcome page. The profile doesn't install this part.
6. **Build**
7. **Wire and upload**\
    It might be necessary to install the CP210x driver if the UART port is in use
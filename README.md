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
    WAIT FOR IT TO FINISH!!!!!!!!!!!!!!!!
    Click the button on the pioarduino welcome page. The profile doesn't install this part.
6. **Build**
7. **Wire and upload**\
    It might be necessary to install the CP210x driver if the UART port is in use

## Troubleshooting

<details>
<summary>Build fails with <code>ModuleNotFoundError</code> (urllib3, certifi, etc.)</summary>

The pioarduino Core install didn't finish. Reinstall it:
1. Close all VS Code windows.
2. Delete the `penv` folder:
   ```powershell
   Remove-Item -Recurse -Force "$env:USERPROFILE\.platformio\penv"
   ```
3. Reopen VS Code and click **Install pioarduino Core**. Don't touch VS Code until it finishes.

</details>

<details>
<summary>Build fails with <code>FileNotFoundError</code> on a very long file path</summary>

Windows long paths aren't enabled. Run `setup.ps1`, then restart your computer.

</details>

<details>
<summary>"Git not found in PATH"</summary>

Install Git, then fully close and reopen VS Code so it finds it.

</details>

<details>
<summary>Upload fails: "Failed to connect to ESP32-H2: No serial data received"</summary>

- Check that the right COM port is used. Run `pio device list` and add it to `platformio.ini`:
  ```ini
  upload_port = COM3
  monitor_port = COM3
  ```
- Put the board in download mode: hold **BOOT**, click **Upload**, tap **RESET** when you see `Connecting...`, then release BOOT.
- If the board doesn't show up as a COM port at all, install the
  [CP210x driver](https://www.silabs.com/developer-tools/usb-to-uart-bridge-vcp-drivers).
- Still failing? Try the board's **USB** port instead of UART, and add
  `build_flags = -DARDUINO_USB_CDC_ON_BOOT=1` to `platformio.ini`.

</details>

<details>
<summary>Screen stays black</summary>

- Open the Serial Monitor and press RESET. If it says "OLED not found," check the wiring.
- SDA and SCL are easy to swap by accident.
- Try changing `OLED_ADDR` from `0x3C` to `0x3D`.

</details>

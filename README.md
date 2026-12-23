# ESP32 JC3248W535 Screen
![LVGL](https://img.shields.io/badge/LVGL-UI-blue)
![ESP32-S3](https://img.shields.io/badge/ESP32--S3-JC3248W535-red)
![HomeKit](https://img.shields.io/badge/Apple-HomeKit-black)
![ESP-NOW](https://img.shields.io/badge/ESP--NOW-wireless-green)

A small touchscreen panel for controlling the lights at home, built on the JC3248W535 ESP32-S3 display board.

| Home | Settings |
| :---: | :---: |
| ![Home screen](assets/home.png) | ![Settings screen](assets/settings.png) |

## About

ESP32 Screen puts light control on a 3.5-inch touch display. You tap a card to switch a light, and the same light can also be controlled from Apple Home on an iPhone.

The screen does not switch the light itself. It sends a wireless command to a small relay node, and the node turns the light on or off.

This repository contains the interface of the panel: what you see and touch. The firmware that handles WiFi, Apple Home and the relay node is a separate project.

## Hardware

The panel runs on the **JC3248W535** from Guition, a board that combines the ESP32-S3, the display and the touch layer in one unit. No separate screen or wiring between them is needed.

| Part | Details |
| --- | --- |
| Processor | ESP32-S3 with WiFi |
| Display | 3.5-inch IPS LCD, 320×480 pixels, used in landscape as 480×320 |
| Display controller | AXS15231B, connected over QSPI |
| Touch | Capacitive, connected over I2C |
| Memory | 16 MB flash, 8 MB PSRAM |

The light is switched by a separate relay node, which talks to the panel wirelessly.

## Screens

- **Home** shows the lights and lets you switch them on or off.
- **Settings** lists the other screens as cards that expand when tapped.
- **WiFi Setup** shows two QR codes, so a phone can join the panel and enter the home WiFi details.
- **Devices** shows the relay nodes and whether they are online.
- **Pair HomeKit** shows the code used to add the panel to Apple Home.

## Using the panel

### Connecting to WiFi

The panel has no keyboard, so the home WiFi details are entered from a phone.

![WiFi Setup screen](assets/wifi-setup.png)

1. On the panel, open **Settings > Wifi setup** and tap **START SETUP**. The panel now creates its own temporary WiFi network, `ESP-Screen-Setup`.
2. Scan the left QR code with a phone to join that network. If the phone warns that there is no internet, stay connected.
3. Scan the right QR code, or open `http://192.168.4.1` in a browser. This opens the setup page.
4. Choose your home network, type its password and tap **Connect**.

The panel saves the details, restarts and joins your WiFi. The Wifi setup card in Settings then shows `CONNECTED`.

### The WiFi setup page

<img src="assets/wifi-web-page.png" alt="WiFi setup page in a browser" width="400">

This page is stored on the ESP32 and served by the panel itself, so it works without the internet. It is only available while setup is running.

- Nearby networks are found automatically and listed with their signal strength. A lock marks the ones that need a password.
- Tapping a network opens its card, where you enter the password.
- **Other network...** is for typing a name by hand, for example when the network is hidden.

The ESP32 only supports 2.4 GHz WiFi, so 5 GHz networks do not appear in the list.

### Pairing with Apple Home

![Pair HomeKit screen](assets/pair-homekit.png)

The panel must be on WiFi first, and the iPhone must be on the same network.

1. On the panel, open **Settings > Pair HomeKit**.
2. In the Home app on the iPhone, tap **+** and choose **Add Accessory**.
3. Scan the QR code, or enter the setup code shown next to it.
4. If iOS says the accessory is not certified, choose to add it anyway. This is normal for a homemade device.

The screen changes to **Paired**, and Light 1 appears in Apple Home.

*The QR codes, setup code and network names in these images are examples.*

## How it works

```mermaid
flowchart LR
    T["Touchscreen"] <--> F["ESP32 firmware"]
    A["Apple Home"] <-->|WiFi| F
    F <-->|ESP-NOW| N["Relay node"]
    N --> L["Light"]
```

1. You tap a light on the screen or in Apple Home.
2. The ESP32 sends the command to the relay node over ESP-NOW, a direct wireless link between ESP32 boards.
3. The node switches the light and reports its new state.
4. The screen and Apple Home both update to match.

If the node does not answer within a second, the screen returns to the previous state. This way it always shows what the light is really doing, not just what was tapped.

## How the interface is built

The interface is designed in [LVGL Pro](https://lvgl.io/docs/pro), a visual editor for LVGL, the graphics library that draws the screen. Each screen is described in an XML file, and the editor turns it into C code for the ESP32.

The interface and the firmware share a few named values, such as "Light 1 is on". When one side changes a value, the other side reacts. This keeps the design separate from the logic, so either one can change without rewriting the other.

| Folder | What it holds |
| --- | --- |
| `screens/` | The five screens |
| `components/` | The expandable card used in Settings |
| `fonts/` | The font used on the screen |
| `sim/` | A simulator for viewing the interface on a computer |

## Current status

One light is working today. A second light already has its place on the Home screen and will be connected later.

## Built with

- [LVGL](https://lvgl.io) and LVGL Pro for the interface
- [HomeSpan](https://github.com/HomeSpan/HomeSpan) for Apple Home support
- [JC3248W535-Driver](https://github.com/me-processware/JC3248W535-Driver) for the display and touch
- ESP-NOW for communication with the relay node

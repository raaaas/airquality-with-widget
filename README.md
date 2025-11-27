# 🍃 WiFi Air Quality Monitor (MQ-135)
![Generated Image November 27, 2025 - 7_04PM](https://github.com/user-attachments/assets/28d5d5b8-a03a-4d94-92b9-ef5a54b4482f)

A real-time IoT Air Quality monitor powered by an **ESP8266** and an **MQ-135 sensor**. This project includes a web dashboard, a Linux desktop widget, and an iOS Home Screen widget.

![Status](https://img.shields.io/badge/Status-Active-success)
![Hardware](https://img.shields.io/badge/Hardware-ESP8266-blue)

## 🌟 Features
- **Live Web Dashboard:** Auto-refreshing gauge hosted on the ESP8266.
- **Cross-Platform Widgets:** Scripts included for Linux (KDE/Gnome) and iOS (Scriptable).
- **JSON-Free API:** Simple raw data endpoint for easy integration.
- **MQ-135 Logic:** Calibrated thresholds for Indoor Air Quality (CO2/Smoke/Ammonia).

## 🛠️ Hardware Needed
1. **ESP8266 Board** (NodeMCU, Wemos D1 Mini, etc.)
2. **MQ-135 Gas Sensor** (Air Quality)
3. **5V Power Supply** (Micro-USB phone charger)
4. Jumper Wires

## 🔌 Wiring Guide
**⚠️ CRITICAL:** The MQ-135 heater requires **5V**. Do not power from 3.3V.

| MQ-135 Pin | ESP8266 Pin | Notes |
| :--- | :--- | :--- |
| **VCC** | **VIN / VU** | Must use 5V |
| **GND** | **GND** | Ground |
| **AO** | **A0** | Analog Output |
| **DO** | *Not Connected* | Unused |

## 🚀 How to Install

### 1. Flash the Board
1. Open `AirMonitor.ino` in Arduino IDE.
2. Edit the variables `ssid` and `password` with your WiFi details.
3. Upload to your ESP8266.
4. Open Serial Monitor to get the **IP Address**.

### 2. Linux Widget (KDE Plasma)
1. Download `linux_widget.sh`.
2. Edit the file and replace `IP="192.168.1.XX"` with your ESP IP.
3. Make it executable: `chmod +x linux_widget.sh`.
4. Add a **"Command Output"** widget to your desktop and point it to this script.

### 3. iOS Widget
1. Install the free app **[Scriptable](https://scriptable.app/)**.
2. Create a new script and paste the code from `ios_widget.js`.
3. Update the `esp_ip` variable at the top.
4. Add a Small Scriptable widget to your Home Screen and select this script.

## 📊 Reading the Data
| Value (0-1024) | Status | Meaning |
| :--- | :--- | :--- |
| **< 200** | 🟢 Fresh Air | Clean indoor air. |
| **200 - 450** | 🟡 Stale | High CO2, cooking smells, or poor ventilation. |
| **> 450** | 🔴 Hazardous | Smoke, Alcohol, or high pollution. |

## 📄 License
MIT License. Feel free to use and modify.

# Smart Agriculture Alert and Monitoring System (SAAMS) 🌱📡
> **Note:** This system was developed as a Bachelor of Engineering (ECE) project at MBM University, Jodhpur. While the physical hardware prototype is no longer actively deployed, you can watch the complete working demonstration in the video below.

An IoT-enabled embedded system powered by the **ESP32 Dev Kit V1** and the **Blynk IoT** cloud platform. SAAMS continuously monitors field microclimate and soil moisture, automates crop irrigation with manual overrides, detects wildlife or human intrusion, and provides real-time telemetry both locally on a 16x2 I2C LCD and remotely via mobile and web dashboards.

---

## 🎥 Video Demonstration

* **Complete Working Demo:** [Watch SAAMS in Action on YouTube](https://youtu.be/o_GBUDXLER0?si=L_UBF-m7Hfpqbx5H)
* **More Embedded & IoT Projects:** [Abhay Shankar on YouTube](https://youtube.com/@iamabhayshankar?si=YBn9E0OpGZVfcHBF)

---

## ✨ Key Features

* **Real-Time Environmental & Soil Sensing:** Tracks ambient temperature and humidity using a **DHT11** sensor and maps analog readings from a **resistive soil moisture sensor** into a `0–100%` moisture scale.
* **Flexible Irrigation Control:** Switches a submersible water pump via an **Active-LOW 5V relay module**. Supports automated moisture-based irrigation alongside manual toggling from either the **Blynk IoT app** or a **physical push-button**.
* **Field Security & Intrusion Alerts:** Uses a **PIR motion sensor** (with a remote enable/disable switch on the dashboard) to detect unwanted movement and send instant push notifications (`pirmotion` event) via Blynk.
* **Dual Display Architecture:** Displays live temperature (`T`), humidity (`H`), soil moisture (`S`), motion status (`M:ON/OFF`), and pump state (`W:ON/OFF`) on a local **16x2 I2C LCD** for offline on-site visibility, while syncing over Wi-Fi to Blynk Mobile & Web dashboards.
* **Non-Blocking Multitasking:** Uses `BlynkTimer` intervals instead of `delay()` calls to handle sensor polling, button debouncing, LCD refreshes, and cloud syncing smoothly.

---

## 🛠️ Hardware & Power Architecture

### Components Used
* **Microcontroller:** ESP32 Dev Kit V1 (Dual-Core Xtensa LX6, Built-in Wi-Fi)
* **Temperature & Humidity Sensor:** DHT11 Digital Sensor Module
* **Soil Moisture Sensor:** FC-28 Resistive Soil Moisture Sensor (Analog Output)
* **Motion Sensor:** HC-SR501 PIR Motion Sensor
* **Actuator & Driver:** 1-Channel 5V Relay Module (Active-LOW) + 3–6V Submersible Water Pump
* **Local Display:** 16x2 Character LCD with I2C Interface (`0x27`)
* **Manual Input:** Tactile Push-Button Switch

### Dual-Source Power Design
To prevent motor current spikes and voltage drops from resetting the microcontroller, the circuit isolates logic and load power while sharing a common ground:
* **Logic & Sensors:** Powered by a regulated **5V 2A DC adapter** via the ESP32 USB port.
* **Water Pump Load:** Powered independently by a **3.7V LiPo / 18650 battery** switched through the relay terminals.

---

## 📐 System Architecture

### Block Diagram
![Project Block Diagram](Project%20Block%20Diagram.png)

### Circuit Diagram
![Circuit Diagram](CKT%20diagram.jpg)

---

## 🔌 Hardware Pin Mapping (ESP32)

| Component | Module Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- | :--- |
| **DHT11 Sensor** | DATA | `GPIO 4` | Digital single-wire interface |
| **Soil Moisture Sensor** | AO (Analog Out) | `GPIO 34` | ADC1 input (`2800` Dry → `1100` Wet) |
| **PIR Motion Sensor** | OUT | `GPIO 5` | Digital HIGH on motion |
| **5V Relay Module** | IN | `GPIO 18` | Active-LOW trigger |
| **Manual Push-Button** | Signal | `GPIO 23` | Configured with `INPUT_PULLUP` |
| **16x2 I2C LCD** | SDA / SCL | `GPIO 21` / `GPIO 22` | Default I2C bus (`Address: 0x27`) |

---

## ☁️ Blynk IoT Datastreams (Virtual Pins)

Configure the following datastreams in your **Blynk Console** template (`SAAMS`):

| Virtual Pin | Parameter | Widget Type | Range / Values |
| :--- | :--- | :--- | :--- |
| **`V0`** | Temperature | Gauge | `0 – 100` (°C) |
| **`V1`** | Humidity | Gauge | `0 – 100` (%) |
| **`V3`** | Soil Moisture | Gauge | `0 – 100` (%) |
| **`V5`** | PIR Motion Status | LED / Indicator | `0` (Clear) / `255` (Motion Detected) |
| **`V6`** | PIR Enable / Disable | Switch Button | `0` (OFF) / `1` (ON) |
| **`V12`** | Water Pump Control | Switch Button | `0` (OFF) / `1` (ON) |

> **Alert Event:** Create an event named **`pirmotion`** in Blynk Automations/Events to receive push notifications whenever motion is detected.

---

## 🚀 Getting Started

### 1. Prerequisites
* **Arduino IDE** with the **ESP32 Board Support Package** (`esp32 by Espressif Systems`) installed.
* Required libraries (install via Arduino Library Manager):
  * `Blynk` (by Volodymyr Shymanskyy)
  * `LiquidCrystal_I2C`
  * `DHT sensor library` (by Adafruit)

### 2. Installation & Firmware Setup
1. **Download or clone this repository.**
2. **Wire the hardware** according to `CKT diagram.jpg` and the pin mapping table above.
3. **Update credentials** in the `.ino` sketch:
   ```cpp
   #define BLYNK_TEMPLATE_ID "Your_Template_ID"
   #define BLYNK_TEMPLATE_NAME "SAAMS"
   #define BLYNK_AUTH_TOKEN "Your_Auth_Token"

   char ssid[] = "Your_WiFi_SSID";
   char pass[] = "Your_WiFi_Password";
   ```
4. **Calibrate soil thresholds (optional):** Adjust `SOIL_DRY` (`2800`) and `SOIL_WET` (`1100`) in the code to match your specific soil type.
5. Select **ESP32 Dev Module** under *Tools → Board*, choose your COM port, and click **Upload**.

---

## 🔮 Future Scope

* **Cellular Connectivity:** Integrating a 4G LTE module (such as **SIM7600**) for SMS alerts and cloud telemetry in fields without Wi-Fi coverage.
* **Vision-Based Security:** Upgrading the PIR sensor to an **ESP32-CAM** to capture images and distinguish between wildlife and human intrusion.
* **Solar Power & Data Logging:** Adding a solar charging system for off-grid deployment alongside historical cloud data logging for predictive irrigation.

---

## 📄 Project Report & Author

* **Full Documentation:** Refer to [Final_Report_wCSWyg.pdf`](Final_Report_wCSWyg.pdf) in this repository for the complete literature review, process flowchart, testing results, and source code.
* **Author:** **Abhay Shankar Bohra** — B.E. in Electronics and Communication Engineering, MBM University, Jodhpur
* **Project Mentor:** Sh. Kapil Parihar, Assistant Professor, Dept. of ECE, MBM University

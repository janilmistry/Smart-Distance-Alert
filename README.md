# 📏 Smart Distance Alert System

An advanced ultrasonic range finder that provides real-time distance measurements with multi-layer feedback: an **OLED Display**, **RGB LED indicators**, and **Audible Buzzer alerts**.

## 🚀 Key Features

* **Real-time Distance Monitoring:** Displays measurements in both **Centimeters (cm)** and **Inches (in)** on a 128x64 SSD1306 OLED screen.
* **Visual Proximity Alerts (RGB LED):**
    * 🔴 **Red:** Object is critically close (< 20 cm)
    * 🔵 **Blue:** Object is at medium range (20 cm - 50 cm)
    * 🟢 **Green:** Object is within safe range (50 cm - 100 cm)
* **Audible Warnings (Buzzer):**
    * **Continuous Tone:** Extremely close (< 20 cm)
    * **Short Pulsed Beeps:** Medium range (20 cm - 50 cm)
    * **Slow Pulsed Beeps:** Farther range (50 cm - 90 cm)
* **Optimized Performance:** Modular code structure for easy adjustment of distance thresholds.

## 🛠️ Hardware Requirements

| Component | Specification |
| :--- | :--- |
| **Microcontroller** | Arduino (Uno, Nano, or Mega) |
| **Sensor** | HC-SR04 Ultrasonic Sensor |
| **Display** | 0.96" OLED (SSD1306) I2C |
| **LED** | RGB LED (Common Cathode) |
| **Buzzer** | Active or Passive Buzzer |

## 🔌 Connections

| Component Pin | Arduino Pin |
| :--- | :--- |
| **HC-SR04 Trig** | Pin 9 |
| **HC-SR04 Echo** | Pin 8 |
| **RGB Red** | Pin 5 |
| **RGB Green** | Pin 6 |
| **RGB Blue** | Pin 7 |
| **Buzzer (+)** | Pin 10 |
| **OLED SCL** | A5 (SCL) |
| **OLED SDA** | A4 (SDA) |

## 💻 Software Setup

1.  **Install Libraries:** Open Arduino IDE → Library Manager and install:
    * `Adafruit SSD1306`
    * `Adafruit GFX Library`
2.  **Upload:** Open `Smart_Distance_Alert.ino` and upload it to your board.
3.  **Monitor:** Use the **Serial Monitor** (9600 Baud) to see raw distance data.

## 📜 License

This project is open-source and available under the **MIT License**.

---
*Created by [Janil Mistry](https://github.com/janilmistry) 

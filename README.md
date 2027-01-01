# 🤖 PRAHARI – Smart Surveillance & Medicine Delivery Robot

<p align="center">
  <strong>An IoT-Based Smart Robotic System for Hospital Assistance</strong>
  <br/>
  Wireless Control • Medicine Transportation • Live Visual Monitoring • Obstacle Awareness
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Project-IoT%20Robotics-blue?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Controller-ESP32-red?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Platform-Embedded%20System-green?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Status-Prototype-orange?style=for-the-badge" />
</p>

---

## 📌 Overview

**PRAHARI** is an IoT-based smart surveillance and medicine delivery robot developed to assist hospital staff with the transportation of medicines and small essential items inside hospital environments.

The system combines a four-wheel robotic platform, ESP32 microcontroller, Wi-Fi-based web dashboard, ultrasonic obstacle sensing, and an ESP32-CAM with an adjustable pan-tilt mechanism.

The robot can be remotely operated through a web browser using a smartphone or laptop connected to its Wi-Fi network. It allows the operator to control movement, adjust speed, monitor the surroundings through a live video feed, and observe nearby obstacles.

Unlike conventional manually operated transportation systems, PRAHARI provides an integrated robotic platform that combines mobility, wireless communication, visual monitoring, and basic safety mechanisms.

**The current prototype is operator-controlled. Autonomous navigation and AI-based assistance are planned as future enhancements.**

---

## 🎯 Problem Statement

In hospitals, transporting medicines and small essential items between different departments, wards, and nursing stations requires repeated staff movement.

This process can:
- Increase repetitive workload for hospital staff.
- Consume time during routine transportation.
- Require continuous human involvement in internal logistics.
- Make visual monitoring during transportation difficult.

### 💡 Proposed Solution

PRAHARI introduces a wireless-controlled robotic platform that assists hospital staff by carrying lightweight medicines and essential items while providing live visual monitoring and basic obstacle awareness.

---

## ✨ Key Features

| Feature | Description |
|---|---|
| 📡 Wireless Control | Operates through a Wi-Fi-based web dashboard. |
| 🚗 Four-Wheel Drive | Four DC geared motors provide robotic movement. |
| 🎮 Direction Control | Forward, backward, left, right and stop. |
| ⚡ Speed Control | Adjustable motor speed through PWM. |
| 📷 Live Monitoring | ESP32-CAM provides a live video feed. |
| 🔄 Camera Positioning | Pan-tilt mechanism allows adjustable camera direction. |
| 📏 Obstacle Awareness | HC-SR04 measures the distance to nearby obstacles. |
| 💊 Medicine Transportation | Dedicated compartment carries lightweight items. |
| 🛡️ Safety Mechanism | Obstacle-based forward-motion restriction and command-timeout motor stop. |
| 🌐 Offline Operation | Operates through its local Wi-Fi network without internet access. |

---

## 🏗️ System Architecture

The PRAHARI system follows a three-layer architecture.

```text
             OPERATOR
          Smartphone / Laptop
                  |
                  ▼
          Wi-Fi Web Dashboard
                  |
                  ▼
          ESP32 Main Controller
                  |
       ┌──────────┼───────────┐
       |          |           |
       ▼          ▼           ▼
   Motor       Ultrasonic   Dashboard
   Control      Sensor      Commands
       |          |           
       ▼          ▼
   2 × L298N   Obstacle
   Drivers     Detection
       |
       ▼
   4 DC Motors
       |
       ▼
   Four-Wheel Robot


   ESP32-CAM ─────► Live Video Feed
       |
       ▼
   Pan-Tilt Mechanism

   Medicine Box ──► Item Transportation
```

### Working Principle

1. The ESP32 creates a local Wi-Fi access point and hosts the web dashboard.
2. The operator connects a smartphone or laptop to the robot's Wi-Fi network.
3. The dashboard sends movement and speed commands to the ESP32.
4. The ESP32 processes the commands and generates direction and PWM signals.
5. Two L298N motor drivers control the four DC geared motors.
6. The HC-SR04 sensor measures the distance to nearby obstacles.
7. The ESP32-CAM streams live video for visual monitoring.
8. The pan-tilt mechanism allows the operator to adjust the camera direction.
9. A command-timeout failsafe stops the motors if communication is interrupted.

---

## 🔩 Hardware Components

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32 DevKit | 1 | Main controller and Wi-Fi communication |
| L298N Motor Driver | 2 | Controls four DC motors |
| DC Geared Motors | 4 | Robotic movement |
| Wheels | 4 | Mobile platform |
| HC-SR04 Ultrasonic Sensor | 1 | Obstacle distance measurement |
| ESP32-CAM | 1 | Live visual monitoring |
| Servo Motors | 2 | Pan-tilt camera positioning |
| 18650 Li-ion Cells | 6 | Battery supply |
| XL4015 Buck Converter | 1 | Voltage regulation |
| Medicine Box | 1 | Transportation compartment |
| ON/OFF Switch | 1 | Main power control |

### ⚡ Power Supply Configuration

The prototype uses a 3S2P Li-ion battery configuration.

```text
6 × 18650 Li-ion Cells
          |
          ▼
  3S2P Battery Pack
      11.1V
          |
          ▼
      ON/OFF Switch
          |
          ▼
   Power Distribution
          |
     ┌────┴─────┐
     |          |
     ▼          ▼
  L298N       XL4015
  Drivers     Buck Converter
                |
                ▼
             Regulated
                5V
                |
                ▼
          Low-Voltage
           Electronics
```

**Note:** Proper voltage regulation, current capacity, common grounding, and suitable protection are essential for reliable operation.

---

## 💻 Software & Technologies

| Technology | Application |
|---|---|
| Embedded C/C++ | ESP32 firmware development |
| Arduino IDE | Programming and uploading firmware |
| HTML5 | Web dashboard structure |
| CSS3 | Dashboard styling |
| JavaScript | Interactive dashboard functionality |
| Wi-Fi | Wireless communication |
| HTTP | Command communication between dashboard and ESP32 |
| PWM | Motor speed control |
| ESP32-CAM | Live video monitoring |

---

## 🧠 Control & Safety Mechanisms

PRAHARI incorporates basic control and safety logic.

**1. Motor Control**

The ESP32 processes directional commands and generates motor direction and PWM signals.

Supported commands:

- `F` – Forward
- `B` – Backward
- `L` – Left
- `R` – Right
- `S` – Stop

**2. Obstacle Awareness**

The HC-SR04 ultrasonic sensor measures the distance between the robot and nearby obstacles.

Distance calculation:

```text
Distance (cm) = Echo Time × 0.0343 / 2
```

Forward movement is restricted when an obstacle is detected below the configured safety threshold.

**3. Communication Failsafe**

The dashboard periodically sends movement commands while a movement button is held.

If the ESP32 does not receive a command within the configured timeout, the motors are stopped.

| Parameter | Configuration |
|---|---|
| Motor PWM | 0–255 |
| PWM Frequency | 1 kHz |
| Ultrasonic Sensor | HC-SR04 |
| Example Safety Threshold | 20 cm |
| Example Command Timeout | 500 ms |
| Command Transmission Interval | 200 ms |
| Wi-Fi Frequency | 2.4 GHz |
| Estimated Indoor Control Range | 20–30 metres |

*The safety threshold and communication values are configurable firmware parameters.*

---

## 📐 Mechanical Design & Specifications

The robot uses a compact two-level chassis structure.

| Parameter | Specification |
|---|---|
| Base Plates | 2 |
| Base Plate Dimensions | 24 × 24 cm |
| Connecting Rods | 6 |
| Rod Length | 5 cm |
| Motor Mounting Plates | 2 |
| Motor Mounting Plate Size | 24 × 7.5 cm |
| Drive Configuration | Four-wheel drive |
| Total Motors | 4 |
| Approximate Height | 13.5 cm |

### Sensor and Component Placement

- **Upper Plate:** Medicine box and camera assembly.
- **Front Section:** HC-SR04 ultrasonic sensor.
- **Lower Plate:** ESP32, motor drivers, battery and power electronics.
- **Front/Upper Section:** ESP32-CAM with pan-tilt mechanism.
- **Side Mounting Plates:** Four DC geared motors.

---

## 🚀 Applications

1. **Hospital Medicine Transportation:** Carries medicines between designated indoor hospital locations.
2. **Hospital Visual Monitoring:** Provides a live view of corridors and designated areas.
3. **Nurse and Staff Assistance:** Helps reduce repetitive transportation activities.
4. **Indoor Patient-Support Delivery:** Carries small essential items under operator supervision.
5. **Robotics Education:** Demonstrates practical implementation of IoT, embedded systems and mobile robotics.

---

## ⚠️ Current Limitations

- Requires manual operator control.
- Does not currently support autonomous navigation.
- Uses a single ultrasonic sensor for basic obstacle awareness.
- Wireless operating range depends on environmental conditions.
- Payload capacity and battery runtime require further testing.
- Current prototype is intended for controlled indoor demonstrations and testing, not clinical deployment.

---

## 🔮 Future Scope

The project can be enhanced through the following developments:

- **Autonomous Navigation:** Integrating path planning and automatic movement.
- **AI-Based Object Detection:** Identifying objects and people through camera-based computer vision.
- **Advanced Obstacle Avoidance:** Adding multiple sensors for better environmental awareness.
- **Smart Medicine Management:** Adding RFID or QR-based medicine identification.
- **Mobile Application:** Developing a dedicated application for remote monitoring and control.
- **Battery Monitoring:** Implementing real-time battery status and power management.
- **Secure Communication:** Adding authentication and protected wireless communication.
- **Improved Payload Management:** Developing a secure, lockable medicine compartment.

---

## 🛠️ Installation & Setup

### Requirements

- Arduino IDE
- ESP32 board package
- ESP32 development board
- ESP32-CAM module
- Required hardware components
- Smartphone or laptop with Wi-Fi and a web browser

### Setup Instructions

**Step 1: Clone the Repository**

```bash
git clone https://github.com/YOUR_USERNAME/PRAHARI.git
```

**Step 2: Open the Project**

Open the downloaded project folder and locate the ESP32 firmware source code.

**Step 3: Configure Arduino IDE**

- Install the ESP32 board package.
- Select the appropriate ESP32 development board.
- Configure the correct communication port.
- Install any additional libraries required by the firmware.

**Step 4: Configure Hardware**

Connect the ESP32, L298N drivers, motors, ultrasonic sensor, camera assembly and power supply according to the project's wiring configuration.

**Step 5: Upload Firmware**

Upload the ESP32 firmware using Arduino IDE.

**Step 6: Start the Robot**

Power on the robot and connect your smartphone or laptop to its Wi-Fi access point.

**Step 7: Open the Dashboard**

Open the dashboard address configured in the ESP32 firmware using a web browser.

**Step 8: Operate the Robot**

Use the dashboard to control movement, adjust speed, monitor the camera feed and observe obstacle distance.

---

## 📂 Suggested Repository Structure

```text
PRAHARI/
│
├── README.md
│
├── Firmware/
│   ├── ESP32_Controller/
│   │   └── ESP32_Controller.ino
│   │
│   └── ESP32_CAM/
│       └── Camera_Controller.ino
│
├── Dashboard/
│   ├── index.html
│   ├── style.css
│   └── script.js
│
├── Hardware/
│   ├── Circuit_Diagram/
│   ├── Components/
│   └── Chassis_Design/
│
├── Images/
│   ├── prototype.jpg
│   ├── hardware_setup.jpg
│   └── dashboard.jpg
│
└── Documentation/
    ├── Project_Report.pdf
    └── Project_Presentation.pptx
```

*This is a suggested structure. Adapt the filenames and folders to match the actual repository.*

---

## 👨‍💻 Project Team

**Project:** PRAHARI – Smart Surveillance and Medicine Delivery Robot

**Department:** Computer Engineering

**Institution:** Sanjivani College of Engineering, Kopargaon

**Academic Year:** 2026–2027

**Project Guide:** Prof. N. Y. Siddiqui

### Team Members

| Sr. No. | Name |
|---|---|
| 30 | Thombare Hrushikesh Nikhil |
| 36 | Waghmare Rutuja Subhash |
| 38 | Rajput Gayatri Anilsingh |
| 39 | Dhanapune Om Santosh |

---

## 🎓 Acknowledgement

We sincerely thank our project guide, **Prof. N. Y. Siddiqui**, and the Department of Computer Engineering at Sanjivani College of Engineering for their guidance and support throughout the development of PRAHARI.

This project provided practical experience in embedded programming, IoT communication, hardware integration, motor control and robotic system development.

---

## 📜 License

No open-source license has been specified for this project yet. Please contact the project contributors for permission before redistributing or modifying the project.

---

<p align="center">
  <h3>🚀 PRAHARI – Technology That Supports Smarter Healthcare</h3>
  <p>Combining IoT, Robotics and Wireless Intelligence for Hospital Assistance.</p>
  <strong>Designed • Developed • Integrated by Team PRAHARI</strong>
</p>

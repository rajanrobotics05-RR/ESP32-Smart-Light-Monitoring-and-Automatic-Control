💡 ESP32 Smart Light Monitoring and Automatic LED Control

Developed by Rajan Robotics
Vision to Reality

📌 Project Overview

The ESP32 Smart Light Monitoring and Automatic LED Control project is an IoT-based electronics project that monitors surrounding light intensity using an LDR (Light Dependent Resistor).

The LDR senses ambient light and produces a varying analog voltage through a voltage divider circuit. The ESP32 reads this voltage using its built-in ADC (Analog-to-Digital Converter).

Based on a predefined light threshold, the ESP32 automatically switches an LED ON in darkness and OFF in sufficient brightness.

The light sensor readings and LED status are also displayed on a smartphone or computer through a Wi-Fi web dashboard hosted by the ESP32.

The ESP32 operates in Access Point mode, so no external Wi-Fi router or internet connection is required.

🎯 Objectives

- Interface an LDR with ESP32.
- Understand analog voltage measurement.
- Learn ESP32 ADC functionality.
- Monitor ambient light intensity.
- Implement threshold-based automatic control.
- Develop a Wi-Fi-based monitoring dashboard.

🧰 Components Required

S.No.| Component| Quantity
1| ESP32 DevKit V1| 1
2| LDR (Photoresistor)| 1
3| 10KΩ Resistor| 1
4| LED| 1
5| 220Ω Resistor| 1
6| Breadboard| 1
7| Jumper Wires| As required
8| USB Cable| 1

🔌 Circuit Connections

LDR Voltage Divider

Connection| ESP32
3.3V| One side of LDR
Other side of LDR| GPIO 34
GPIO 34| One side of 10KΩ resistor
Other side of 10KΩ resistor| GND

LED Connections

LED Connection| ESP32
Anode (+) through 220Ω resistor| GPIO 18
Cathode (−)| GND

LDR Working

- In bright conditions, LDR resistance decreases.
- ADC voltage and reading increase.
- ESP32 switches the LED OFF.
- In darkness, LDR resistance increases.
- ADC voltage and reading decrease.
- ESP32 switches the LED ON.

⚙️ Working Principle

1. The LDR senses the surrounding light intensity.
2. The voltage divider converts the change in LDR resistance into an analog voltage.
3. ESP32 reads the analog voltage through GPIO 34.
4. The ADC converts the analog voltage into a digital value.
5. The reading is compared with a predefined threshold.
6. The LED automatically switches ON or OFF based on the surrounding light.
7. Sensor readings and LED status are displayed on a Wi-Fi web dashboard.

📡 Wi-Fi Configuration

Parameter| Value
Wi-Fi Mode| Access Point
SSID| Rajan_Robotics
Password| RR123456
IP Address| 192.168.4.1
Web Server Port| 80

✨ Features

- Ambient light monitoring.
- Automatic LED switching.
- ESP32 ADC interfacing.
- Adjustable light threshold.
- Wi-Fi-based monitoring dashboard.
- Smartphone and computer compatibility.
- Automatic lighting control.
- No external Wi-Fi router required.
- No internet connection required.

💻 Software Requirements

- Arduino IDE
- ESP32 Arduino Board Package
- WiFi.h
- WebServer.h

WiFi.h and WebServer.h are included with the ESP32 Arduino board package. No additional libraries are required.

🧪 Testing Procedure

1. Connect the LDR and 10KΩ resistor as a voltage divider.
2. Connect the LED through a 220Ω resistor to GPIO 18.
3. Upload the Arduino program.
4. Open Serial Monitor at 115200 baud.
5. Observe ADC readings under bright and dark conditions.
6. Adjust the light threshold if necessary.
7. Connect your smartphone to "Rajan_Robotics".
8. Open "http://192.168.4.1" in a browser.
9. Cover the LDR and observe the LED switching ON.
10. Illuminate the LDR and observe the LED switching OFF.

🏠 Applications

- Automatic street lighting prototypes.
- Smart home lighting.
- Energy-saving lighting systems.
- Night lamps.
- Smart building automation.
- IoT-based environmental monitoring.

🚀 Future Improvements

- Add an OLED display.
- Control multiple LEDs.
- Add adjustable threshold settings through the web page.
- Add light intensity history.
- Integrate relay-based lighting control.
- Develop a cloud-connected lighting system.
- Add motion detection using PIR sensors.

⚠️ Safety Notes

- Use 3.3V for the LDR voltage divider.
- Do not apply more than 3.3V to ESP32 GPIO 34.
- Always use a current-limiting resistor with the LED.
- GPIO 34 is an input-only pin and is suitable for ADC readings.
- The displayed brightness percentage is a relative ADC-based value, not a calibrated lux measurement.

📁 Repository Structure

ESP32-Smart-Light-Monitoring-and-Automatic-Control/
│
├── Code/
│   └── ESP32_Smart_Light_Control.ino
│
├── Circuit/
│   └── circuit_diagram.png
│
├── Images/
│   └── working_prototype.jpg
│
├── Videos/
│   └── demo_video_link.txt
│
├── README.md
└── LICENSE

![ESP32 Smart Light Monitoring](ESP32_Smart_Light_Monitoring.png)

👨‍💻 Developed By

Rajan Robotics
Vision to Reality

Government Recognised Enterprise
UDYAM Registration: UDYAM-TN-27-0023934

Learn | Build | Innovate | Inspire

---

⭐ If you find this project useful, consider starring this repository!

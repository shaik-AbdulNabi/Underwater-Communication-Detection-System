🌊 IoT-Based Underwater Communication & Target Detection System

An embedded system designed to perform underwater communication and object detection using ESP32, sensors, and cloud-based monitoring.

📌 Overview

This project focuses on developing a smart underwater system that integrates communication and target detection into a single platform. It uses acoustic signals and sensors to detect underwater objects and transmit data to a cloud platform for real-time monitoring.

🚀 Key Features

✔️ Underwater object detection using ultrasonic sensors
✔️ Metal detection capability for identifying objects
✔️ Wireless communication between Transmitter (Tx) & Receiver (Rx)
✔️ Real-time data upload to ThingSpeak IoT Cloud
✔️ Mobile application for remote monitoring and alerts
✔️ LCD display for live system output
✔️ Low-power and efficient embedded design

🛠️ Technologies & Tools
Hardware: ESP32, Ultrasonic Sensor, Metal Detector, IR Sensor, LCD
Software: Arduino IDE (Embedded C/C++)
Cloud: ThingSpeak IoT Platform
Mobile App: MIT App Inventor
Simulation: MATLAB
⚙️ System Architecture

The system consists of the following modules:

📡 Transmitter Unit (Tx)
📥 Receiver Unit (Rx)
☁️ Cloud Platform (ThingSpeak)
📱 Mobile Application

It integrates sensing, processing, communication, and visualization into a single workflow.

🔄 Working Principle
Sensors detect underwater objects (distance & metal presence)
ESP32 processes sensor data
Data is transmitted wirelessly to the receiver
Information is uploaded to the cloud (ThingSpeak)
Users monitor data via mobile app and receive alerts
📊 Output
Distance measurement (Ultrasonic sensors)
Metal detection status
Real-time cloud graphs
Mobile notifications
LCD display output
📁 Project Structure
Underwater-Communication-System/
│── tx.ino
│── rx.ino
│── report.pdf
│── app.apk
│── README.md
▶️ How to Run
Upload tx.ino to transmitter ESP32
Upload rx.ino to receiver ESP32
Connect sensors and LCD properly
Configure Wi-Fi and ThingSpeak API keys
Power the system
Monitor output on LCD, cloud, and mobile app
📄 Documentation

📄 Detailed Project Report included in this repository

📈 Future Enhancements

🚀 AI-based underwater object detection
🚀 Real-time video streaming (ESP32-CAM)
🚀 Advanced signal processing
🚀 Battery optimization for long-term deployment

👨‍💻 Author

Abdul Nabi Shaik
B.Tech (Electronics & Communication Engineering)
💡 Embedded Systems | IoT | Python Developer

⭐ Support

If you like this project, give it a ⭐ on GitHub!

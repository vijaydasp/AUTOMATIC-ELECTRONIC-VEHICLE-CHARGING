# 🔌 AUTOMATIC ELECTRONIC VEHICLE CHARGING SYSTEM

An **Autonomous EV Charging System** designed to automate the charging process of electric vehicles using a robotic arm, IoT-enabled controllers, computer vision, and a mobile-based QR authentication system. This project eliminates the need for human involvement in EV charging, making it suitable for smart cities, automated parking systems, and fleet depots.

---

## 🚀 Features

- **Autonomous Charging**: Detects vehicle presence using ultrasonic sensors.
- **Robotic Arm Control**: Aligns and inserts the charging plug into the vehicle port using servo motors.
- **QR Code Authentication**: Users scan a QR code via a mobile app to initiate secure charging.
- **Real-Time Monitoring**: OLED display shows charging voltage and state of charge.
- **IoT-Enabled**: Uses ESP32 for Wi-Fi control and mobile app communication.

---

## 🧠 Technologies Used

- **Hardware**:
  - ESP32 Microcontroller
  - Ultrasonic Sensor (HC-SR04)
  - Servo Motors (MG90S, MG996R)
  - Robotic Arm
  - TP4056 Charging Module
  - OLED Display
  - Relay, Resistors, Capacitors, Diodes, LEDs

- **Software**:
  - Arduino IDE (for Embedded C Programming)
  - PyCharm (for computer vision and QR processing)
  - Mobile App (QR-based authentication & session scheduling)

---

## ⚙️ System Overview

### 🔧 Robotic Arm Section:
- Detects vehicle presence.
- Controls servo motors to align charging plug.
- Reads and verifies QR code using camera.

### 🔋 Charging Unit:
- Charges the EV battery via TP4056.
- Displays real-time status on OLED.
- Safety monitored by relay and voltage regulators.

---

## 📱 Mobile App

- Users schedule charging slots and receive a time-sensitive QR code.
- At the station, QR is scanned to authenticate the vehicle.
- Automates plug-in and begins charging session.

---

## 🔄 Circuit Diagrams

- **Vehicle Part**: Includes TP4056, OLED, LEDs.
- **Robotic Arm Part**: Includes ESP32, servo motors, sensors.

## Circuit diagram of Vehicle part
<img width="810" height="639" alt="image" src="https://github.com/user-attachments/assets/101c8ca0-d1ab-4f60-9093-c4b800b8d595" />

## Circuit diagram of Robotic arm part
<img width="873" height="822" alt="image" src="https://github.com/user-attachments/assets/698beba2-8744-404e-9795-ddef5e5d3444" />

---

## ✅ Results

- Vehicle detection & QR scanning successfully triggers charging.
- Robotic arm connects charger within 10 seconds.
- OLED display shows live voltage and battery charge.
- Fully autonomous with minimal manual oversight.

<img width="567" height="756" alt="image" src="https://github.com/user-attachments/assets/6de11199-cb47-472a-bd5a-dc6853d26d0e" />


---

## 📦 Installation & Setup

1. **Hardware**: Assemble the circuit using ESP32, TP4056, and robotic arm.
2. **Software**:
   - Flash ESP32 using Arduino IDE.
   - Load computer vision code using PyCharm (for QR and alignment).
   - Install the mobile app for user interaction.
3. **Start**:
   - Position the vehicle in the slot.
   - Scan the QR code.
   - Charging begins automatically.

---

## 📚 References

- M. Qahtan et al., “Charging Station of Electric Vehicle Based on IoT,” OALib, 2022.
- K. S. Phadtare, “IoT based Electric Vehicle Charging and Parking,” IJERT, 2020.
- M. Behl et al., “Autonomous EV Charging System,” SIEDS, 2019.
- B. Walzel et al., “Automated Robot-based Charging System,” GSVF, 2016.

---

## 🏁 Conclusion

This project demonstrates how **robotics, IoT, and computer vision** can converge to enable **smart and scalable EV charging infrastructure**. It ensures a **hands-free, secure, and efficient charging experience**, suitable for future smart mobility solutions.

---


## 🤝 Contributions

Pull requests are welcome. For major changes, please open an issue first to discuss your ideas.

---

## 📧 Contact

For questions or collaboration:

**Vijay Das**

Email - vijaydasd2@gmail.com

LinkedIn - https://www.linkedin.com/in/vijay-das-p-a42068283?lipi=urn%3Ali%3Apage%3Ad_flagship3_profile_view_base_contact_details%3BxyyRRfIGRJ%2BYk8u1yhtC9g%3D%3D

---


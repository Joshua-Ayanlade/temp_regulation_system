# Decentralized Temperature Regulation System
<p align="justify">
  This project implements a decentralized temperature regulation system with manual, sensor-based, and timer-based control modes. To achieve a cost-effective yet rugged design for industrial environments, the system leverages an <b>Atmega 2560 microcontroller</b> and a <b>1N-20MR Programmable Logic Controller (PLC)</b>. 

The Atmega handles user interaction and sensing through peripherals such as an LCD, IR sensor, and push buttons, while the PLC executes commands to control heaters and fans. A seamless communication protocol between the two enables concurrent monitoring and control of multiple room environments.
</p>

---

### ✨ Features
- ✅ Two control modes: Manual (via IR remote) and Automatic (timer-based and sensor-based).
- ✅ Concurrent control and monitoring of different room spaces.
- ✅ Affordable and Rugged Hardware setup using Atmega and PLC integration

---

### 🛠️ Hardware Components
- Atmega 2560 microcontroller
- 2004 LCD display
- Push buttons
- IR Sensor & remote
- 𝟣𝖭-𝟤𝟢𝖬𝖱  PLC

---

### 📚 Libraries
- [LiquidCrystal_I2C](https://github.com/Joshua-Ayanlade/temp_regulation_system/tree/main/libraries/Arduino-LiquidCrystal-I2C-library-master)

- [VirtuabotixRTC](https://github.com/Joshua-Ayanlade/temp_regulation_system/tree/main/libraries/ArduinoRTClibrary-master)
  
- [Bonezegei_DHT22](https://github.com/Joshua-Ayanlade/temp_regulation_system/tree/main/libraries/Bonezegei_DHT22)

- [IRremote](https://github.com/Joshua-Ayanlade/temp_regulation_system/tree/main/libraries/IRremote) 

---

### 📊 Flow Chart
<img width="1600" height="900" alt="image" src="https://github.com/user-attachments/assets/7a9e8457-3b79-4d8b-a8ec-5f21f85ba281" />

---

### 🔌 Circuit Diagram
<p align="center">
  <img width="520" height="520" alt="image" src="https://github.com/user-attachments/assets/e4e5d842-9cab-4c93-a199-acc497459375" />
</p>

---

### 🖥️ Hardware Prototype
<p align="center">
  <img width="520" height="520" alt="image" src="https://github.com/user-attachments/assets/4e66d3cf-87d7-40eb-be02-c4b410a04e1c" />
</p>

### 🚀 Future Improvements
- 🌍 Adding IoT integration for remote monitoring and control.
- 🤖 Adaptive algorithms for optimized energy usage.
- 🎛️ Implementation of PID control for smoother and more stable actuator response.


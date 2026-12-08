# IoT-Based Smart Water Tank Management System

An embedded IoT project designed to monitor water levels, automate water pump operation and provide remote monitoring and control through a mobile application.

## 1. Project Overview

This project uses an ultrasonic sensor to measure the water level inside a tank. A NodeMCU ESP8266 processes the sensor readings and controls a water pump through a relay.

The system also connects to Firebase Realtime Database, allowing users to monitor water levels and control the pump remotely through a mobile application developed using MIT App Inventor.

## 2. Project Objectives

- Monitor water levels automatically.
- Reduce the need for manual tank inspection.
- Automate pump operation based on water-level thresholds.
- Provide remote monitoring and pump control.
- Display system information locally.

## 3. Hardware Components

- NodeMCU ESP8266
- Ultrasonic distance sensor
- Relay module
- 12V DC water pump
- 16x2 I2C LCD
- Indicator LEDs
- Buzzer
- Connecting wires and power supply
- Water storage tank and prototype setup

## 4. Software and Technologies

- Arduino IDE
- Embedded C++
- Firebase Realtime Database
- MIT App Inventor
- ESP8266 Wi-Fi connectivity

## 5. System Connections

| Component | NodeMCU Pin |
|---|---|
| Ultrasonic TRIG | D5 |
| Ultrasonic ECHO | D6 |
| Relay control | D1 |

Note: The ultrasonic ECHO connection uses voltage-level reduction for ESP8266 compatibility.

The LCD uses I2C communication. Its SDA and SCL connections must be considered when assigning other GPIO pins.

## 6. System Operation

### Automatic Mode

The system measures the distance between the ultrasonic sensor and the water surface, then calculates the approximate tank level.

The configured pump-control thresholds are:

- 30% or below: Pump ON.
- 31%–69%: Maintain the previous pump state.
- 70% or above: Pump OFF.

### Manual Mode

The user can remotely control the pump through the mobile application.

## 7. Firebase Integration

Firebase Realtime Database provides communication between the NodeMCU and mobile application.

Main database paths:

- `/waterLevel`
- `/pump`
- `/mode`

The application displays water-level information and provides remote pump-control functionality.

## 8. Mobile Application

The mobile application was independently developed using MIT App Inventor.

Its functions include:

- Displaying water-level percentage.
- Showing water-level status.
- Selecting automatic or manual operation.
- Remotely controlling the pump.

## 9. Local Feedback

The prototype also incorporates an LCD, indicator LEDs and a buzzer to provide local system information and alerts.

## 10. Project Status

The prototype has been physically assembled and its major monitoring, communication and pump-control functions have been demonstrated.

Further documented testing will evaluate measurement accuracy, response time, connectivity reliability and long-term operation.

## 11. Future Improvements

- Improve sensor measurement reliability.
- Add connectivity-loss handling.
- Improve system security.
- Conduct extended performance testing.
- Develop a more comprehensive monitoring interface.

## 12. Author

**Passman Abeson Williams**

Mechatronics Engineering Student

Federal University of Technology, Minna, Nigeria.

GitHub: https://github.com/Passy-max

---

*Developing practical engineering solutions through embedded systems, IoT and automation.*
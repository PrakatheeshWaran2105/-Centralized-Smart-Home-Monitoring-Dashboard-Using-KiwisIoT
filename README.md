# -Centralized-Smart-Home-Monitoring-Dashboard-Using-KiwisIoT
An IoT-based smart home monitoring system built using ESP8266 NodeMCU and multiple sensors. This project collects real-time environmental and activity data and brings everything together in a centralized KiwisIoT dashboard.

Centralized Smart Home Monitoring Dashboard Using ESP8266 and KiwisIoT

About

The Centralized Smart Home Monitoring Dashboard is designed to monitor multiple home environmental conditions using a single ESP8266 NodeMCU controller.

The system integrates different sensors, including DHT11/DHT22, PIR motion sensor, HC-SR04 ultrasonic sensor, and LDR module to collect real-time information about the surrounding environment.

The ESP8266 reads the sensor values, processes the data, and sends the information to the KiwisIoT cloud dashboard through Wi-Fi.

Users can remotely monitor temperature, humidity, motion detection, object distance, and light conditions from a centralized dashboard using a laptop, tablet, or smartphone.

Features

Real-time temperature monitoring

Humidity monitoring

Human motion detection

Ultrasonic distance measurement

Bright and dark condition detection

Centralized sensor monitoring

Wi-Fi-based cloud communication

KiwisIoT dashboard integration

Remote smart home monitoring

Expandable IoT architecture

Hardware Components

Component

Quantity

ESP8266 NodeMCU

1

DHT11 / DHT22 Sensor

1

PIR Motion Sensor

1

HC-SR04 Ultrasonic Sensor

1

LDR Sensor Module

1

Breadboard

1

Jumper Wires

As required

1kΩ Resistor

1

2kΩ Resistor

1

USB Cable / 5V USB Supply

1

Software Requirements

Arduino IDE

ESP8266 Board Package

DHT Sensor Library by Adafruit

Adafruit Unified Sensor Library

KiwisIoT Arduino Library / Supported Device Integration

KiwisIoT Account

Wi-Fi Connection

Circuit Connections

DHT11 / DHT22 Sensor

DHT Sensor

ESP8266 NodeMCU

VCC

3.3V

DATA

D4

GND

GND

PIR Motion Sensor

PIR Sensor

ESP8266 NodeMCU

VCC

VIN (5V), if supported by module

OUT

D5

GND

GND

Check that the PIR output signal is 3.3V-compatible before connecting it to the ESP8266.

HC-SR04 Ultrasonic Sensor

HC-SR04

ESP8266 NodeMCU

VCC

VIN (5V)

GND

GND

TRIG

D6

ECHO

D7 through voltage divider

ECHO Voltage Divider:

HC-SR04 ECHO → 1kΩ resistor → D7 input node

D7 input node → 2kΩ resistor → GND

Safety: The HC-SR04 ECHO output is 5V. Use a voltage divider or logic-level shifter before connecting it to the ESP8266 GPIO.

LDR Light Sensor Module

LDR Module

ESP8266 NodeMCU

VCC

3.3V

DO

D1

GND

GND

The LDR module detects bright and dark conditions using its digital output. Adjust the module's potentiometer to set the detection threshold.

Note: Connect all sensor GND pins to the common ESP8266 GND.

Working Principle

The DHT11/DHT22 sensor measures the surrounding temperature and humidity.

The PIR sensor detects human movement in its detection range.

The HC-SR04 ultrasonic sensor measures the distance to nearby objects.

The LDR module detects surrounding light conditions.

The ESP8266 NodeMCU collects and processes all sensor readings.

The ESP8266 connects to the internet through Wi-Fi.

The sensor information is transmitted to the KiwisIoT cloud platform using the configured device communication method.

The centralized dashboard displays the sensor readings for remote monitoring.

KiwisIoT Dashboard Configuration

Create a dashboard on KiwisIoT and configure the following monitoring channels:

Channel ID

Parameter

Unit / Data Type

0

Temperature

°C

1

Humidity

%

2

Motion Status

0 = No Motion, 1 = Motion

3

Distance

cm

4

Light Status

0 = Dark, 1 = Bright

The channel IDs are suggested mappings. The IDs and data formats configured in the dashboard must match those used in the ESP8266 program and the selected KiwisIoT integration method.

Configuration

Before uploading the program, update:

Wi-Fi SSID

Wi-Fi Password

KiwisIoT Dashboard ID

Device authentication details

Sensor pin configuration

Install the ESP8266 board package and required sensor libraries in Arduino IDE.

Select NodeMCU 1.0 (ESP-12E Module), choose the correct COM port, and upload the program.

Make sure the KiwisIoT device communication endpoint, authentication method, and payload format are configured correctly.

Security: Do not upload your actual Wi-Fi password, device tokens, or private credentials to a public repository.

Applications

Smart home environmental monitoring

Smart room monitoring

Indoor temperature and humidity tracking

Human movement detection

Smart office monitoring

IoT-based home security systems

Smart building applications

Future Improvements

Automatic light and fan control using relays

Gas and smoke detection

Door and window monitoring

Fire detection and alerts

Water leakage detection

Mobile notifications

Historical sensor data visualization

Multiple ESP8266/ESP32 sensor nodes connected to one dashboard

Project Links:https://www.hackster.io/prakatheesh2105/centralized-smart-home-monitoring-dashboard-using-kiwisiot-58329b

KiwisIoT Platform: https://www.kiwisiot.com/

Learn More: https://kiwisiot.in/

GitHub Repository: https://github.com/Kiwistron/KiwisIoT-Projects

KiwisIoT Arduino Library: https://github.com/Kiwistron/KiwisIoT

Project Topic: Centralized Smart Home Monitoring Dashboard Using ESP8266 and KiwisIoT

#### \# Pantograph-Based Electric Truck with Net Metering System





###### \## Project Overview



This project presents a prototype of an Electric Highway (E-Highway) system that enables electric

trucks to receive power dynamically through an overhead catenary and pantograph mechanism while

simultaneously monitoring energy consumption using an IoT-based net metering system.



The system combines wireless vehicle control, real-time energy monitoring, cloud connectivity,

RFID-based authentication, and automated billing into a single integrated platform.



###### \## Problem Statement



Heavy-duty electric vehicles face challenges such as:



\* Long charging time

\* Limited driving range

\* Large battery requirements

\* Charging infrastructure dependency



The objective of this project is to reduce battery dependency by supplying power dynamically through

a pantograph system while providing accurate energy monitoring and automated billing.



\---



###### \## Objectives



\* Enable continuous power supply using an overhead electric highway system.

\* Reduce charging downtime and battery dependency.

\* Monitor voltage, current, power, and energy consumption in real time.

\* Store energy consumption data on the cloud.

\* Implement RFID-based vehicle authentication.

\* Generate automated billing based on actual energy consumption.

\* Develop a web dashboard for monitoring and visualization.



\---



###### \## System Architecture





Mobile Application

&#x20;       │

&#x20;       ▼

ESP8266 Truck Controller

&#x20;       │

&#x20;       ▼

Truck Movement \& Pantograph Control



INA219 Sensor

&#x20;       │

&#x20;       ▼

ESP32 Net Metering Unit

&#x20;       │

&#x20;       ▼

Firebase Realtime Database

&#x20;       │

&#x20;       ▼

Web Dashboard



RFID Entry Gate

&#x20;       │

&#x20;       ▼

Session Start



Energy Tracking

&#x20;       │

&#x20;       ▼

RFID Exit Gate

&#x20;       │

&#x20;       ▼

Automated Billing



\---



###### \## Working Principle



The electric truck is controlled wirelessly through a mobile application connected to an

&#x20;ESP8266 over Wi-Fi.



A pantograph mounted on the truck collects electrical power from the overhead supply line.

&#x20;The collected power is used for vehicle operation and battery charging.



An ESP32-based net metering unit continuously measures voltage and current using an INA219 sensor.

&#x20;The measured values are processed to calculate power and energy consumption in real time.



The collected data is transmitted to Firebase Realtime Database, where it is stored and

synchronized with the monitoring dashboard.



The web dashboard retrieves data from Firebase and displays:



\* Voltage

\* Current

\* Power

\* Energy Consumption

\* Charging Status

\* Billing Information



At the toll gate, RFID authentication is used to identify the vehicle.



When the vehicle enters the charging zone:



1\. RFID card is validated.

2\. Session tracking begins.

3\. Energy consumption is recorded continuously.



When the vehicle exits:



1\. RFID card is scanned again.

2\. Session ends.

3\. Total energy consumed is calculated.

4\. Billing is generated automatically.



\---



###### \## Hardware Components



| Component          | Purpose                              |

| ------------------ | ------------------------------------ |

| ESP8266            | Truck control over Wi-Fi             |

| ESP32              | Net metering and cloud communication |

| INA219             | Voltage and current measurement      |

| RFID Module        | Vehicle authentication               |

| L298N Motor Driver | Motor control                        |

| DC Motors          | Vehicle movement                     |

| Servo Motor        | Pantograph movement                  |

| BMS                | Battery protection                   |

| Buck Converter     | Voltage regulation                   |

| Battery Pack       | Energy storage                       |



\---



###### \## Software Components



\* Embedded C/C++

\* Arduino IDE

\* Firebase Realtime Database

\* HTML

\* CSS

\* JavaScript

\* REST API

\* Wi-Fi Communication



\---



###### \## Folder Structure





Pantograph-Based-Electric-Truck-Net-Metering

│

├── truck-controller

├── net-metering-unit

├── toll-gate-unit

├── web-dashboard

├── firebase

├── images

├── thesis

├── research-paper

├── demo-video

└── README.md



\---



###### \## Setup Instructions



\### Truck Controller



1\. Upload ESP8266 firmware.

2\. Connect ESP8266 to Wi-Fi.

3\. Open the mobile control interface.

4\. Verify truck movement and pantograph operation.



\### Net Metering Unit



1\. Connect INA219 sensor to ESP32.

2\. Configure Firebase credentials.

3\. Upload firmware.

4\. Verify real-time data transmission.



\### Toll Gate Unit



1\. Connect RFID module to ESP32.

2\. Configure Firebase connectivity.

3\. Upload firmware.

4\. Verify entry and exit session tracking.



\### Dashboard



1\. Configure Firebase project.

2\. Update Firebase configuration in JavaScript files.

3\. Open dashboard in browser.

4\. Verify real-time monitoring.



\---



###### \## Results



\* Successfully implemented wireless truck control.

\* Achieved real-time energy monitoring using INA219.

\* Transmitted energy data to Firebase cloud platform.

\* Developed a real-time monitoring dashboard.

\* Implemented RFID-based vehicle authentication.

\* Generated automated billing based on actual energy usage.

\* Demonstrated dynamic pantograph charging on a working prototype.



\---



###### \## Project Demonstration



The project demonstration videos, including truck control, web dashboard operation, and complete

track testing, are available in the following Google Drive folder:



Link: ([Demo\_videos](https://drive.google.com/drive/folders/11LDdw2iNKFeS_WWz_shTRDl5Oe0HABUp?usp=sharing))



\---



###### \## Future Scope



\* GPS Tracking Integration

\* Mobile Application Development

\* UPI Payment Integration

\* Multi-Vehicle Management

\* Predictive Maintenance

\* AI-Based Energy Analytics



\---



###### \## My Contribution



\- Developed ESP32-based IoT net metering system

\- Implemented Firebase real-time data communication

\- Developed energy monitoring using INA219 sensor

\- Integrated toll-gate communication and automated billing logic

\- Participated in system integration and testing



###### \## Authors



Hrishikesh Dhande

Alok Yerpude

Himanshi Bisen

Prachita Kale



Department of Electronics and Telecommunication Engineering



Government College of Engineering, Nagpur


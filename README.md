# RFID Attendance System

## System Description
This project is an **RFID-based student attendance system** built using **ESP32**, **MFRC522**, **MQTT**, and **Node-RED**. 
The system automates RFID card registration and student attendance recording through a real-time communication mechanism.
The **ESP32** acts as the main controller and **MQTT publisher**, reading the RFID card UID from the MFRC522 module and 
sending it to the **Mosquitto MQTT Broker**. 
**Node-RED** functions as the **MQTT subscriber**, processing the received UID, validating registered cards, and managing student and 
attendance records stored in CSV files (`mahasiswa.csv` and `absensi.csv`).
A **Node-RED Dashboard** provides a user-friendly interface for RFID card registration, attendance monitoring, and system status notifications. 
This approach enables a faster, more accurate, and efficient attendance process compared to traditional manual methods.

## Components
- ESP32 DevKit
- RC522 RFID Module (MFRC522)
- RFID Cards
- Traffic Light LED Module (Red, Yellow, Green)
- Buzzer
- Female-to-Female Jumper Wires
- USB Cable
- BOX X4
- Laptop / PC

## Software and Libraries
- Arduino IDE
- Node.js
- Node-RED
- Node-RED Dashboard
- Mosquitto MQTT Broker
- MFRC522 Library
- WiFi Library for ESP32
- PubSubClient Library
- Microsoft Excel (for viewing CSV data)
- CSV Files (`mahasiswa.csv` and `absensi.csv`)

## Features
- Register RFID card
- Attendance recording
- send data to Node-RED

## Wiring
<img width="621" height="1089" alt="image" src="https://github.com/user-attachments/assets/2573cb70-0e3b-491e-b474-64749313baa4" />

## Pin Connections
|  ESP32	 |  RFID-RC522 |
|----------|-------------|
|  3.3 V	 |     3.3V    |
|  GPIO04  |	   RST     |
|   GND	   |     GND     |
|  GPIO19  |   	 MISO    |
|  GPIO23	 |     MOSI    |
|  GPIO18	 |     SCK     |
|  GPIO21	 |     SDA     |

|  ESP32   |   	LED   |
|----------|----------|
|   GND    |   	GND   |
|  GPIO27  |     R    |
|  GPIO14	 |     Y    |
|  GPIO13	 |     G    |

|  ESP 32	 |  BUZZER  |
|----------|----------|
|  GPIO25  |   RED    |
|   GND	   |  BLACK   |

## RFID Registration Flowchart
<img width="266" height="1177" alt="image" src="https://github.com/user-attachments/assets/c4f35b66-d184-4b2f-8ae4-7879e02e41ce" />

## RFID Attendance Flowchart
<img width="372" height="1156" alt="image" src="https://github.com/user-attachments/assets/b99e59b0-7e33-47e2-8198-02582f0c2426" />

## How the RFID Registration System Works
1. The administrator logs in to the Node-RED Dashboard.
2. The administrator enters the student's information, including **Name**, **Student ID (NPM)**, and **Class**, then clicks the **Register** button.
3. Node-RED temporarily stores the student data, enables **registration mode (`registerMode`)**, and prompts the user to tap an RFID card.
4. The student places an RFID card on the **MFRC522** reader.
5. The ESP32 reads the card's **UID (Unique Identifier)** and sends it to Node-RED through the **MQTT** protocol.
6. Node-RED checks whether the UID already exists in `mahasiswa.csv`.
7. If the UID is already registered:
   - Node-RED sends the `daftar_gagal` status to the ESP32.
   - The ESP32 activates the **red LED** and **buzzer**.
   - The dashboard displays **"Card is already registered."**
   - Registration mode is disabled.
8. If the UID is not registered:
   - Node-RED combines the UID with the student's information.
   - The data is stored in `mahasiswa.csv`.
   - Node-RED sends the `daftar_berhasil` status to the ESP32.
   - The ESP32 activates the **green LED** and **buzzer**.
   - The dashboard displays **"Card registered successfully."**
   - Registration mode is disabled and temporary data is cleared.
9. The system returns to standby mode and is ready for the next RFID card registration.

## How the RFID Attendance System Works
1. The user taps an RFID card on the **MFRC522** reader.
2. The ESP32 reads the card's **UID**.
3. The UID is transmitted to Node-RED through the **MQTT** protocol over Wi-Fi.
4. Node-RED searches for the UID in `mahasiswa.csv`.
5. If the UID is not found:
   - Node-RED sends the `ditolak` status to the ESP32.
   - The ESP32 activates the **red LED** and **buzzer** to indicate that the card is not registered.
6. If the UID is found:
   - Node-RED retrieves the corresponding student information.
   - Attendance data, including **UID**, **Name**, **Student ID (NPM)**, **Class**, **Date**, and **Time**, is stored in `absensi.csv`.
   - Node-RED sends the `berhasil` status to the ESP32.
   - The ESP32 activates the **green LED** and **buzzer** to indicate successful attendance.
7. The system returns to standby mode and waits for the next RFID card.

## System Limitations
- The system requires a stable Wi-Fi connection for communication between the ESP32, Mosquitto MQTT Broker, and Node-RED.
- The system depends on a computer or server running Mosquitto MQTT Broker and Node-RED. If the server is unavailable, the registration and attendance functions cannot operate.
- Only RFID cards that have been registered in `mahasiswa.csv` can be used for attendance.
- Student and attendance records are stored in CSV files (`mahasiswa.csv` and `absensi.csv`), so the system does not provide the security and scalability of a database management system such as MySQL or PostgreSQL.
- The Node-RED Dashboard is only accessible within the same local network, and remote access over the Internet is not supported.

## Result
<img width="228" height="302" alt="image" src="https://github.com/user-attachments/assets/1659fb35-a742-4230-ab7a-488e79b47018" />
<img width="235" height="300" alt="image" src="https://github.com/user-attachments/assets/d31cd327-860e-4cbf-b7d8-89eacc7a5cf1" />
<img width="210" height="281" alt="image" src="https://github.com/user-attachments/assets/f126287f-c696-4df0-af5c-c1a9d494258b" />

For detailed installation and configuration instructions, please refer to the **Documentation** folder.

## Author
Naufal Anugrah Pratama

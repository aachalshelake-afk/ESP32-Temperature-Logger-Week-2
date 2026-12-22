ESP32 Temperature Logger

Project: ESP32 Temperature Logger
Week: 2
Author: Aachal Shelake

Project Overview

The ESP32 Temperature Logger is an embedded systems project that measures temperature and humidity using a DHT22 sensor and stores the readings in flash memory.

The project is developed and simulated using Wokwi.

Hardware Components

- ESP32 DevKit
- DHT22 Temperature and Humidity Sensor

Pin Connections

DHT22| ESP32
VCC| 3V3
GND| GND
DATA| GPIO 15

Features

1. Temperature and Humidity Monitoring: Reads sensor data every 2 seconds.
2. Ring Buffer: Stores the latest 15 sensor readings in memory.
3. Timestamp: Uses millis() and NTP time for recording timestamps.
4. WiFi Connectivity: Connects ESP32 to WiFi.
5. Flash Storage: Uses LittleFS to store readings.
6. CSV Logging: Saves temperature and humidity records in a CSV file.
7. Data Persistence: Previously saved records can be read after a software restart.

Technologies Used

- C++ / Arduino Framework
- ESP32
- DHT22 Sensor
- WiFi
- NTP
- LittleFS
- Wokwi Simulator

Testing

The project was tested in Wokwi.

A software restart test confirmed that previously saved CSV readings could be retrieved after restarting the ESP32.

Learning Outcomes

- Understanding ESP32 GPIO interfacing.
- Working with temperature and humidity sensors.
- Implementing a circular ring buffer.
- Using millis() for time tracking.
- Understanding NTP time synchronization.
- Working with flash memory and LittleFS.
- Saving and retrieving data using CSV files.

Output

The Serial Monitor displays:

- Temperature
- Humidity
- Millisecond timestamp
- Date and time
- Ring buffer records
- Previously saved CSV data

Project Files

- "sketch.ino" – Main ESP32 program.
- "diagram.json" – Circuit diagram and connections.
- "libraries.txt" – Required library information.
- "partitions.csv" – ESP32 flash partition configuration.

Wokwi Simulation

"Click here to view the ESP32 Temperature Logger project" (https://wokwi.com/projects/484124393486494721)

Author: Aachal shelake

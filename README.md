ESP32 Temperature Logger – Week 2

Project Overview

This project is an ESP32-based Temperature and Humidity Logger using a DHT22 sensor. It reads temperature and humidity data and stores the readings in the ESP32 flash memory using the LittleFS file system.

Components Used

- ESP32 DevKit V4
- DHT22 Temperature and Humidity Sensor
- Wokwi Simulator

Pin Connections

DHT22 Sensor| ESP32
VCC| 3V3
GND| GND
SDA| GPIO 15

Features

- Reads temperature and humidity using the DHT22 sensor.
- Collects sensor readings every 2 seconds.
- Uses a Ring Buffer to store up to 15 readings.
- Displays readings on the Serial Monitor.
- Saves collected data in a file named "log.txt".
- Uses LittleFS to store data in ESP32 flash memory.
- Displays previously saved data when the ESP32 starts.

Software and Libraries

- Arduino C++
- DHT Sensor Library
- LittleFS File System
- Wokwi Simulator

Project Files

- "sketch.ino" – Main ESP32 program.
- "diagram.json" – Circuit diagram and connections.
- "libraries.txt" – Required library information.
- "partitions.csv" – ESP32 flash partition configuration.

Wokwi Simulation

Click here to view the project.
[https://wokwi.com/projects/483907963669649409]

Working Principle

1. The ESP32 initializes the DHT22 sensor.
2. The sensor reads temperature and humidity values.
3. The readings are stored in a Ring Buffer.
4. The Serial Monitor displays the collected readings.
5. When the buffer becomes full, the readings are saved to "log.txt" using LittleFS.
6. Previously saved data is displayed when the ESP32 restarts.

Output

Temperature and Humidity readings on Serial Monitor.
Data stored in ESP32 Flash Memory.
Saved readings displayed after restart.
What I Learned

- Interfacing the DHT22 sensor with ESP32.
- Reading temperature and humidity data.
- Understanding Ring Buffer implementation.
- Using LittleFS for flash memory storage.
- Working with files in an embedded system.
- Creating and testing ESP32 projects using Wokwi.

Simulation

This project was developed and tested using the Wokwi ESP32 Simulator.

Project: ESP32 Temperature Logger
Week: 2

Author
Aachal Shelake

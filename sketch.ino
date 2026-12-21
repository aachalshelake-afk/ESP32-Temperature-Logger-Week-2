
#include "DHT.h"
#include <math.h>
#include "FS.h"
#include <LittleFS.h>

// DHT22 Sensor Setup
#define DHTPIN 15
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// Ring Buffer Setup
struct Reading {
  float temp;
  float hum;
  unsigned long timestamp;
};

const int BUFFER_SIZE = 15;

Reading logBuffer[BUFFER_SIZE];

int head = 0;
int count = 0;

// Save Buffer Data to LittleFS
bool saveToFile() {

  File file = LittleFS.open("/log.txt", FILE_APPEND);

  if (!file) {
    Serial.println("Failed to open file!");
    return false;
  }

  for (int i = 0; i < count; i++) {

    file.print(logBuffer[i].timestamp);
    file.print(",");

    file.print(logBuffer[i].temp);
    file.print(",");

    file.println(logBuffer[i].hum);
  }

  file.close();

  Serial.println("Data saved to Flash!");

  return true;
}

// Setup Function
void setup() {

  Serial.begin(115200);

  dht.begin();

  // Start LittleFS
  if (!LittleFS.begin(true)) {

    Serial.println("LittleFS Mount Failed!");
    return;
  }

  Serial.println("LittleFS Mounted Successfully!");

  // Read Previously Saved Data
  File file = LittleFS.open("/log.txt", FILE_READ);

  if (file) {

    Serial.println("--- Saved Data from Flash ---");

    while (file.available()) {
      Serial.write(file.read());
    }

    file.close();

  } else {

    Serial.println("No saved file found!");
  }
}

// Main Loop
void loop() {

  // Check if Buffer is Full
  if (count == BUFFER_SIZE) {

    if (saveToFile()) {

      head = 0;
      count = 0;

    } else {

      delay(2000);
      return;
    }
  }

  // Wait for Sensor
  delay(2000);

  // Read Sensor Data
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Check Sensor Reading
  if (isnan(temperature) || isnan(humidity)) {

    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // Store Data in Buffer
  logBuffer[head].temp = temperature;
  logBuffer[head].hum = humidity;
  logBuffer[head].timestamp = millis();

  head = (head + 1) % BUFFER_SIZE;

  count++;

  // Display Buffer Readings
  Serial.println("--- Current Buffer Readings ---");

  for (int i = 0; i < count; i++) {

    Serial.print("Index ");
    Serial.print(i);

    Serial.print(": Temp = ");
    Serial.print(logBuffer[i].temp);

    Serial.print(" C, Hum = ");
    Serial.print(logBuffer[i].hum);

    Serial.print(" %, Time = ");
    Serial.print(logBuffer[i].timestamp);

    Serial.println(" ms");
  }

  Serial.print("Total Readings: ");
  Serial.println(count);
}

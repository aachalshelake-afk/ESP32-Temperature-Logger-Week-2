
#include <WiFi.h>
#include <time.h>
#include <DHT.h>
#include "FS.h"
#include <LittleFS.h>
#include <math.h>
#include <string.h>
#include "esp_partition.h"

// WiFi Setup
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// DHT22 Setup
#define DHTPIN 15
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// Ring Buffer
struct Reading {
  float temp;
  float hum;
  unsigned long timestamp;
  time_t epoch;
  char dateTime[25];
};

const int BUFFER_SIZE = 15;
Reading logBuffer[BUFFER_SIZE];

int head = 0;
int count = 0;

// Timing
unsigned long previousMillis = 0;
const unsigned long interval = 2000;

// Status
bool fsReady = false;
bool ntpReady = false;

// File
const char* logFile = "/log.csv";

// Check SPIFFS Partition
void checkPartition() {

  Serial.println("\n--- Flash Partition Check ---");

  const esp_partition_t* partition =
    esp_partition_find_first(
      ESP_PARTITION_TYPE_DATA,
      ESP_PARTITION_SUBTYPE_DATA_SPIFFS,
      "spiffs"
    );

  if (partition == NULL) {
    Serial.println("SPIFFS partition NOT FOUND!");
    return;
  }

  Serial.println("SPIFFS partition FOUND!");

  Serial.print("Label: ");
  Serial.println(partition->label);

  Serial.print("Address: 0x");
  Serial.println(partition->address, HEX);

  Serial.print("Size: ");
  Serial.print(partition->size);
  Serial.println(" bytes");
}

// Connect WiFi and NTP
void connectWiFi() {

  Serial.println("\nConnecting to WiFi...");

  WiFi.begin(ssid, password, 6);

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED &&
         attempts < 30) {

    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("\nWiFi Connected!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    configTime(
      19800,
      0,
      "pool.ntp.org",
      "time.google.com"
    );

    struct tm timeinfo;

    Serial.println("Syncing NTP...");

    if (getLocalTime(&timeinfo, 15000)) {

      ntpReady = true;
      Serial.println("NTP Time Synchronized!");

    } else {

      Serial.println("NTP Sync Failed!");
    }

  } else {

    Serial.println("\nWiFi Connection Failed!");
  }
}

// Get Date and Time
void getDateTime(Reading &reading) {

  reading.epoch = 0;

  strcpy(reading.dateTime, "NTP_NOT_SYNCED");

  struct tm timeinfo;

  if (WiFi.status() == WL_CONNECTED &&
      getLocalTime(&timeinfo, 1000)) {

    reading.epoch = time(nullptr);

    strftime(
      reading.dateTime,
      sizeof(reading.dateTime),
      "%Y-%m-%d %H:%M:%S",
      &timeinfo
    );
  }
}

// Initialize LittleFS
bool initializeFS() {

  Serial.println("\nInitializing LittleFS...");

  // First try mounting without formatting
  if (!LittleFS.begin(false)) {

    Serial.println("LittleFS Mount Failed!");
    Serial.println("Trying filesystem format...");

    // Format only if mounting fails
    if (!LittleFS.format()) {

      Serial.println("LittleFS Format Failed!");
      return false;
    }

    Serial.println("LittleFS Format Successful!");

    // Try mounting again
    if (!LittleFS.begin(false)) {

      Serial.println("LittleFS Mount Failed Again!");
      return false;
    }
  }

  Serial.println("LittleFS Mounted Successfully!");

  // Create CSV file if it does not exist
  if (!LittleFS.exists(logFile)) {

    File file = LittleFS.open(logFile, FILE_WRITE);

    if (!file) {

      Serial.println("File creation failed!");
      return false;
    }

    file.println(
      "Millis,Epoch,DateTime,Temperature,Humidity"
    );

    file.close();

    Serial.println("CSV file created!");
  }

  return true;
}

// Save Reading to LittleFS
bool saveToFile(const Reading &reading) {

  File file = LittleFS.open(logFile, FILE_APPEND);

  if (!file) {

    Serial.println("Failed to open log file!");
    return false;
  }

  file.print(reading.timestamp);
  file.print(",");

  file.print((long)reading.epoch);
  file.print(",");

  file.print(reading.dateTime);
  file.print(",");

  file.print(reading.temp, 2);
  file.print(",");

  file.println(reading.hum, 2);

  file.close();

  Serial.println("Reading saved to LittleFS!");

  return true;
}

// Read Previously Saved Data
void readSavedData() {

  File file = LittleFS.open(logFile, FILE_READ);

  if (!file) {

    Serial.println("No saved file found!");
    return;
  }

  Serial.println("\n--- Previously Saved Data ---");

  while (file.available()) {

    Serial.write(file.read());
  }

  file.close();

  Serial.println("\n--- End of Saved Data ---");
}

// Display Ring Buffer
void displayBuffer() {

  Serial.println("\n--- Ring Buffer Readings ---");

  int start =
    (head - count + BUFFER_SIZE) % BUFFER_SIZE;

  for (int i = 0; i < count; i++) {

    int index = (start + i) % BUFFER_SIZE;

    Serial.print("Index: ");
    Serial.println(index);

    Serial.print("Temperature: ");
    Serial.print(logBuffer[index].temp);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(logBuffer[index].hum);
    Serial.println(" %");

    Serial.print("Millis: ");
    Serial.println(logBuffer[index].timestamp);

    Serial.print("Date & Time: ");
    Serial.println(logBuffer[index].dateTime);

    Serial.println("----------------------");
  }

  Serial.print("Total Buffer Readings: ");
  Serial.println(count);
}

// Setup
void setup() {

  Serial.begin(115200);

  delay(500);

  dht.begin();

  Serial.println("\nESP32 Temperature Logger");
  Serial.println("========================");

  // Check Flash Partition
  checkPartition();

  // Initialize Flash Storage
  fsReady = initializeFS();

  if (fsReady) {

    readSavedData();
  }

  // Connect WiFi and NTP
  connectWiFi();

  Serial.println("\nSystem Ready!");
  Serial.println("Type R to restart ESP32.");
}

// Main Loop
void loop() {

  // Software Restart Test
  if (Serial.available()) {

    char command = Serial.read();

    if (command == 'R' || command == 'r') {

      Serial.println("Restarting ESP32...");

      delay(500);

      ESP.restart();
    }
  }

  unsigned long currentMillis = millis();

  // Read every 2 seconds
  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    // Read DHT22
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    if (isnan(temperature) || isnan(humidity)) {

      Serial.println("DHT22 Reading Failed!");
      return;
    }

    // Store in Ring Buffer
    Reading &newReading = logBuffer[head];

    newReading.temp = temperature;
    newReading.hum = humidity;
    newReading.timestamp = currentMillis;

    // Get NTP Date and Time
    getDateTime(newReading);

    // Move Circular Buffer Pointer
    head = (head + 1) % BUFFER_SIZE;

    if (count < BUFFER_SIZE) {

      count++;
    }

    // Display Latest Reading
    Serial.println("\n=== NEW SENSOR READING ===");

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    Serial.print("Millis: ");
    Serial.println(newReading.timestamp);

    Serial.print("Date & Time: ");
    Serial.println(newReading.dateTime);

    // Save to Flash
    if (fsReady) {

      if (!saveToFile(newReading)) {

        Serial.println("Data Saving Failed!");
      }

    } else {

      Serial.println("LittleFS unavailable!");
    }

    // Display Current Buffer
    displayBuffer();
  }
}

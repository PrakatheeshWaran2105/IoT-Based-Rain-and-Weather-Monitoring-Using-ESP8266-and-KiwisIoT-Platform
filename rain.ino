
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>
#include <DHT.h>

// WiFi Credentials
const char* ssid = "wifi name ";
const char* pass = "wifi password ";

// KiwisIoT Dashboard Topic ID
const char* topic = "DASHBOARD ID";

// Sensor Pins
#define RAIN_PIN D1
#define DHT_PIN  D4
#define DHT_TYPE DHT11

// Initialize Sensors
DHT dht(DHT_PIN, DHT_TYPE);

// Initialize KiwisIoT
KiwisIoT kiwisiot(ssid, pass, topic);

// Timing
unsigned long previousMillis = 0;
const unsigned long interval = 5000;

void setup() {
  Serial.begin(115200);

  pinMode(RAIN_PIN, INPUT);

  dht.begin();

  Serial.println();
  Serial.println("Rain and Weather Monitoring");
  Serial.println("Connecting to KiwisIoT...");

  kiwisiot.begin();

  Serial.println("System Started!");
}

void loop() {

  // Keep KiwisIoT connection running
  kiwisiot.run();

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    // Read Rain Sensor
    int rainValue = digitalRead(RAIN_PIN);

    // Most FC-37 / YL-83 digital outputs are active LOW
    String rainStatus;

    if (rainValue == LOW) {
      rainStatus = "RAIN DETECTED";
    } else {
      rainStatus = "NO RAIN";
    }

    // Read DHT11
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    Serial.println("----------------------");

    Serial.print("Rain Status: ");
    Serial.println(rainStatus);

    if (!isnan(temperature) && !isnan(humidity)) {

      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.println(" C");

      Serial.print("Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");

      // Send data to KiwisIoT
      kiwisiot.send("0", rainStatus);
      kiwisiot.send("1", String(temperature, 1));
      kiwisiot.send("2", String(humidity, 1));

      Serial.println("Data sent to KiwisIoT!");

    } else {
      Serial.println("DHT11 Sensor Read Error!");
    }
  }
}

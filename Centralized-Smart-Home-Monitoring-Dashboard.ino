
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <DHT.h>
#include <ArduinoJson.h>

// ==================================================
// 1. WIFI SETTINGS
// ==================================================

const char* WIFI_SSID = "wifiname ";
const char* WIFI_PASSWORD = "wifipassword";

// ==================================================
// 2. KIWISIOT SETTINGS
// ==================================================

// Enter your actual dashboard ID
const char* KIWISIOT_DASHBOARD_ID = "dash_ID";

// Enter your device token/API key
const char* KIWISIOT_DEVICE_TOKEN = "YOUR_DEVICE_TOKEN";

// Enter the actual API endpoint provided by KiwisIoT
const char* KIWISIOT_API_URL = "YOUR_API_ENDPOINT";

// ==================================================
// 3. SENSOR PIN SETTINGS
// ==================================================

#define SOIL_PIN A0

#define DHT_PIN D4
#define DHT_TYPE DHT11
// Change DHT11 to DHT22 if required

#define LDR_PIN D5

#define TRIG_PIN D6
#define ECHO_PIN D7

DHT dht(DHT_PIN, DHT_TYPE);

// ==================================================
// 4. CALIBRATION SETTINGS
// ==================================================

// Calibrate these values using your soil probe.
const int SOIL_DRY = 850;
const int SOIL_WET = 400;

// Distance from fixed ultrasonic sensor to
// plant reference point before growth measurement.
const float INITIAL_DISTANCE_CM = 30.0;

// Set HIGH or LOW according to your LDR module.
const int LDR_BRIGHT_STATE = HIGH;

// ==================================================
// 5. TIMING
// ==================================================

unsigned long previousMillis = 0;

const unsigned long SENSOR_INTERVAL = 5000;

// ==================================================
// 6. SENSOR VARIABLES
// ==================================================

int soilRaw = 0;
int soilMoisture = 0;

float temperature = NAN;
float humidity = NAN;

int lightRaw = 0;
String lightStatus = "Unknown";

float plantDistance = -1;
float plantGrowth = -1;

// ==================================================
// 7. WIFI CONNECTION
// ==================================================

void connectWiFi() {

  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  Serial.println("Connecting to WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED && attempts < 30) {

    delay(500);
    Serial.print(".");

    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("\nWiFi Connected!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

  } else {

    Serial.println("\nWiFi connection failed!");
  }
}

// ==================================================
// 8. SOIL MOISTURE READING
// ==================================================

void readSoilMoisture() {

  long total = 0;

  for (int i = 0; i < 10; i++) {

    total += analogRead(SOIL_PIN);
    delay(10);
  }

  soilRaw = total / 10;

  soilMoisture = map(
    soilRaw,
    SOIL_DRY,
    SOIL_WET,
    0,
    100
  );

  soilMoisture = constrain(soilMoisture, 0, 100);
}

// ==================================================
// 9. DHT SENSOR READING
// ==================================================

void readDHT() {

  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (!isnan(temp) && !isnan(hum)) {

    temperature = temp;
    humidity = hum;

  } else {

    Serial.println("DHT reading failed!");
  }
}

// ==================================================
// 10. LDR LIGHT READING
// ==================================================

void readLight() {

  lightRaw = digitalRead(LDR_PIN);

  if (lightRaw == LDR_BRIGHT_STATE) {

    lightStatus = "Bright";

  } else {

    lightStatus = "Dark";
  }
}

// ==================================================
// 11. ULTRASONIC DISTANCE
// ==================================================

float readDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(
    ECHO_PIN,
    HIGH,
    30000
  );

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2.0;
}

// ==================================================
// 12. PLANT GROWTH ESTIMATION
// ==================================================

void readPlantGrowth() {

  plantDistance = readDistance();

  if (plantDistance > 0) {

    plantGrowth = INITIAL_DISTANCE_CM - plantDistance;

    if (plantGrowth < 0) {
      plantGrowth = 0;
    }
  }
}

// ==================================================
// 13. SERIAL MONITOR DISPLAY
// ==================================================

void displaySensorData() {

  Serial.println("\n========== KIWISIOT PLANT MONITOR ==========");

  Serial.print("Dashboard ID: ");
  Serial.println(KIWISIOT_DASHBOARD_ID);

  Serial.print("Soil Raw: ");
  Serial.println(soilRaw);

  Serial.print("Soil Moisture: ");
  Serial.print(soilMoisture);
  Serial.println("%");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println("%");

  Serial.print("Light: ");
  Serial.println(lightStatus);

  if (plantDistance > 0) {

    Serial.print("Plant Distance: ");
    Serial.print(plantDistance);
    Serial.println(" cm");

    Serial.print("Estimated Growth Change: ");
    Serial.print(plantGrowth);
    Serial.println(" cm");

  } else {

    Serial.println("Plant distance unavailable");
  }

  Serial.println("============================================");
}

// ==================================================
// 14. CREATE JSON DATA
// ==================================================

String createJSON() {

  StaticJsonDocument<512> doc;

  doc["dashboard_id"] = KIWISIOT_DASHBOARD_ID;
  doc["device"] = "ESP8266";
  doc["project"] = "Smart Plant Growth Monitoring";

  doc["soil_raw"] = soilRaw;
  doc["soil_moisture"] = soilMoisture;

  if (!isnan(temperature)) {
    doc["temperature"] = temperature;
  } else {
    doc["temperature"] = nullptr;
  }

  if (!isnan(humidity)) {
    doc["humidity"] = humidity;
  } else {
    doc["humidity"] = nullptr;
  }

  doc["light_raw"] = lightRaw;
  doc["light_status"] = lightStatus;

  if (plantDistance > 0) {

    doc["plant_distance_cm"] = plantDistance;
    doc["plant_growth_cm"] = plantGrowth;

  } else {

    doc["plant_distance_cm"] = nullptr;
    doc["plant_growth_cm"] = nullptr;
  }

  String jsonData;

  serializeJson(doc, jsonData);

  return jsonData;
}

// ==================================================
// 15. SEND DATA TO KIWISIOT
// ==================================================

void sendToKiwisIoT(String jsonData) {

  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("WiFi not connected. Upload skipped.");
    return;
  }

  // Do not attempt upload with placeholder details.
  if (String(KIWISIOT_API_URL) == "YOUR_API_ENDPOINT" ||
      String(KIWISIOT_DEVICE_TOKEN) == "YOUR_DEVICE_TOKEN") {

    Serial.println("KiwisIoT API details not configured.");
    Serial.println("JSON is available in Serial Monitor.");
    return;
  }

  WiFiClientSecure client;

  // Testing only. Configure certificate validation
  // before using this system in production.
  client.setInsecure();

  HTTPClient http;

  if (!http.begin(client, KIWISIOT_API_URL)) {

    Serial.println("HTTP connection failed!");
    return;
  }

  http.addHeader("Content-Type", "application/json");

  // Example authentication format.
  // Change this if KiwisIoT uses another method.
  http.addHeader(
    "Authorization",
    String("Bearer ") + KIWISIOT_DEVICE_TOKEN
  );

  int httpCode = http.POST(jsonData);

  Serial.print("KiwisIoT HTTP Response: ");
  Serial.println(httpCode);

  if (httpCode > 0) {

    Serial.println("Server response:");
    Serial.println(http.getString());

  } else {

    Serial.println("Upload failed:");
    Serial.println(http.errorToString(httpCode));
  }

  http.end();
}

// ==================================================
// 16. SETUP
// ==================================================

void setup() {

  Serial.begin(115200);

  delay(1000);

  pinMode(LDR_PIN, INPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  dht.begin();

  Serial.println("\nKIWISIOT SMART PLANT MONITORING");

  connectWiFi();
}

// ==================================================
// 17. MAIN LOOP
// ==================================================

void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= SENSOR_INTERVAL) {

    previousMillis = currentMillis;

    readSoilMoisture();

    readDHT();

    readLight();

    readPlantGrowth();

    displaySensorData();

    String jsonData = createJSON();

    Serial.println("\nKIWISIOT JSON DATA:");

    Serial.println(jsonData);

    sendToKiwisIoT(jsonData);
  }
}

#include <Arduino.h>
#include <WiFi.h>
#include <WebSocketsServer.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* ssid = "PHD1 2.4";
const char* password = "Andrew1Laura2";
const String apiUrl = "http://adamnet.ca/arduino/log2/log.php"; // API URL to log data to MySQL



WebSocketsServer webSocket = WebSocketsServer(81);  // WebSocket port

// Variable to store incoming data
String receivedData = "";

// Variables for sensor simulation (temp, humidity, light)
float temp = 0.0;
float hum = 0.0;
int light = 0;
String source = "ESP32-Sim";


// WebSocket event handler
void webSocketEvent(uint8_t num, WStype_t type, uint8_t *payload, size_t length) {
  switch (type) {
    case WStype_TEXT:
      // Convert payload to string and store it
      receivedData = String((char*)payload);
      Serial.print("Received data: ");
      Serial.println(receivedData);
      break;
    default:
      break;
  }
}

// Function to generate random data for temp, hum, and light
void generateRandomData() {
  temp = random(180, 300) / 10.0; // Random temperature between 18.0 and 30.0°C
  hum = random(300, 800) / 10.0; // Random humidity between 30.0 and 80.0%
  light = random(0, 1024); // Random light intensity between 0 and 1023
  source = "ESP32-Sim"; // Hardcoded source name
  Serial.print("Generated data: Temp = ");
  Serial.print(temp);
  Serial.print("°C, Hum = ");
  Serial.print(hum);
  Serial.print("%, Light = ");
  Serial.print(light);
  Serial.print(", Source = ");
  Serial.println(source);
}

// Function to send data to the MySQL database via HTTP POST
void logToMySQL(float temp, float hum, int light, String source) {
  HTTPClient http;
  String serverPath = apiUrl + "?temp=" + String(temp) + "&hum=" + String(hum) + "&light=" + String(light) + "&source=" + source;
  
  http.begin(serverPath); // Specify the URL

  http.addHeader("Content-Type", "application/x-www-form-urlencoded");

  // Send the request
  int httpResponseCode = http.GET();

  // Check the response code
  if (httpResponseCode > 0) {
    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);
  } else {
    Serial.print("Error on HTTP request: ");
    Serial.println(httpResponseCode);
  }

  // Free resources
  http.end();
}




void setup() {
  Serial.begin(9600);
  delay(1000);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

   Serial.println(WiFi.localIP());

  // Start the WebSocket server
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
}

void loop() {
  // Handle WebSocket communication
  webSocket.loop();
   delay(15000);  
  // Generate random data for testing
  generateRandomData();

  // If there's new data, send it to the MySQL database via an HTTP API
  if (receivedData != "1") {
    logToMySQL(temp, hum, light, source);
    Serial.println("log data");
    receivedData = ""; // Reset the data after sending it
  }

  // Optional: Add a delay between logging (every 5 seconds for example)
  delay(15000);  
}



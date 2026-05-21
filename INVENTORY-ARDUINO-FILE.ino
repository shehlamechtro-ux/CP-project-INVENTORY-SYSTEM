#include <WiFi.h>
#include <HTTPClient.h>

// --- WiFi Configuration ---
const char* ssid = "YOUR_WIFI_SSID";            // Change to your WiFi name
const char* password = "YOUR_WIFI_PASSWORD";    // Change to your WiFi password

// --- PC Server Configuration ---
const char* serverIP = "192.168.1.100";         // Change to your PC's IP address
const int serverPort = 8080;                    // Port where PC server is listening
const char* username = "admin";                 // Pre-configured username
const char* userPassword = "1234";              // Pre-configured password

// --- Product ID to send ---
String productID = "P001";                      // Change this to any product ID you want to search

// --- Timing ---
unsigned long lastSendTime = 0;
const unsigned long sendInterval = 5000;        // Send every 5 seconds (change as needed)

void sendProductKey() {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        
        // Build URL with query parameters
        String url = "http://";
        url += serverIP;
        url += ":";
        url += serverPort;
        url += "/api/search?username=";
        url += username;
        url += "&password=";
        url += userPassword;
        url += "&product_id=";
        url += productID;
        
        http.begin(url);
        int httpCode = http.GET();
        
        if (httpCode > 0) {
            String payload = http.getString();
            Serial.println("Server response: " + payload);
        } else {
            Serial.println("Error sending request: " + String(httpCode));
        }
        http.end();
    } else {
        Serial.println("WiFi not connected!");
    }
}

void setup() {
    Serial.begin(115200);
    Serial.println("\nESP32 WiFi Scanner Starting (No GPIO)...");
    
    // Connect to WiFi
    WiFi.begin(ssid, password);
    Serial.print("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    
    // Optional: Send first product ID immediately after connection
    delay(2000);
    sendProductKey();
}

void loop() {
    // Send product ID periodically
    if (millis() - lastSendTime >= sendInterval) {
        lastSendTime = millis();
        sendProductKey();
    }
    delay(100);
}
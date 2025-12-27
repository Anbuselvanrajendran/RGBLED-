#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// WiFi Credentials
const char* ssid = "SJIT-Boys-Hostel-First-Floor";
const char* password = "Sjit@Boys&bh1"; 
// Static IP Configuration
IPAddress staticIP(172,16,16,83);
IPAddress gateway(172,16,16,1);
IPAddress subnet(255, 255, 255, 0);
IPAddress dns(8, 8, 8, 8);

// Web Server on port 80
ESP8266WebServer server(80);

// Define LED Pins
#define RED_LED    D1
#define GREEN_LED  D6
#define BLUE_LED   D7

// Timer variables
unsigned long redTimer = 0, greenTimer = 0, blueTimer = 0;
bool redActive = false, greenActive = false, blueActive = false;

void setup() {
    Serial.begin(115200);
    
    pinMode(RED_LED, OUTPUT);
    pinMode(GREEN_LED, OUTPUT);
    pinMode(BLUE_LED, OUTPUT);
    
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BLUE_LED, LOW);

    WiFi.disconnect();
    WiFi.config(staticIP, gateway, subnet, dns);
    WiFi.begin(ssid, password);

    Serial.print("Connecting to WiFi...");
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.print(".");
    }

    Serial.println("\nConnected to WiFi!");
    Serial.print("ESP8266 Static IP Address: ");
    Serial.println(WiFi.localIP());

    // Setup URL handlers
    server.on("/", handleRoot);
    server.on("/color", handleColorRequest);

    server.begin();
    Serial.println("Server started.");
}

void loop() {
    server.handleClient();
    handleTimers();  // Check LED timers
}

// Webpage UI
void handleRoot() {
    String page = "<html><head><title>RGB LED Control</title></head><body>";
    page += "<h2>RGB LED Controller</h2>";
    page += "<a href='/color?color=red&state=on'><button>Red ON</button></a>";
    page += "<a href='/color?color=red&state=off'><button>Red OFF</button></a>";
    page += "<a href='/color?color=red&time=5'><button>Red ON for 5s</button></a><br>";

    page += "<a href='/color?color=green&state=on'><button>Green ON</button></a>";
    page += "<a href='/color?color=green&state=off'><button>Green OFF</button></a>";
    page += "<a href='/color?color=green&time=5'><button>Green ON for 5s</button></a><br>";

    page += "<a href='/color?color=blue&state=on'><button>Blue ON</button></a>";
    page += "<a href='/color?color=blue&state=off'><button>Blue OFF</button></a>";
    page += "<a href='/color?color=blue&time=5'><button>Blue ON for 5s</button></a><br>";

    page += "</body></html>";

    server.send(200, "text/html", page);
}

// Handle HTTP Requests from MIT App Inventor & Webpage
void handleColorRequest() {
    if (!server.hasArg("color")) {
        server.send(400, "text/plain", "Invalid Request");
        return;
    }

    String color = server.arg("color");
    int ledPin = -1;

    if (color == "red") ledPin = RED_LED;
    else if (color == "green") ledPin = GREEN_LED;
    else if (color == "blue") ledPin = BLUE_LED;
    
    if (ledPin == -1) {
        server.send(400, "text/plain", "Invalid Color");
        return;
    }

    // Handle ON/OFF
    if (server.hasArg("state")) {
        String state = server.arg("state");

        if (state == "on") {
            digitalWrite(ledPin, LOW);
            server.send(200, "text/plain", color + " LED turned ON");
        } 
        else if (state == "off") {
            digitalWrite(ledPin, HIGH);
            server.send(200, "text/plain", color + " LED turned OFF");
        } 
        else {
            server.send(400, "text/plain", "Invalid State");
        }
    }
    // Handle Timer
    else if (server.hasArg("time")) {
        int duration = server.arg("time").toInt();
        
        if (duration > 0) {
            digitalWrite(ledPin, LOW);
            
            if (color == "red") {
                redTimer = millis() + (duration * 1000);
                redActive = true;
            } 
            else if (color == "green") {
                greenTimer = millis() + (duration * 1000);
                greenActive = true;
            } 
            else if (color == "blue") {
                blueTimer = millis() + (duration * 1000);
                blueActive = true;
            }

            server.send(200, "text/plain", color + " LED turned ON for " + String(duration) + " seconds");
        } 
        else {
            server.send(400, "text/plain", "Invalid Time Value");
        }
    }
    else {
        server.send(400, "text/plain", "Invalid Request");
    }
}

// Check timers and turn off LEDs automatically
void handleTimers() {
    unsigned long currentMillis = millis();

    if (redActive && currentMillis >= redTimer) {
        digitalWrite(RED_LED, HIGH);
        redActive = false;
    }

    if (greenActive && currentMillis >= greenTimer) {
        digitalWrite(GREEN_LED, HIGH);
        greenActive = false;
    }

    if (blueActive && currentMillis >= blueTimer) {
        digitalWrite(BLUE_LED, HIGH);
        blueActive = false;
    }
}

ESP8266 RGB LED Web Controller

Control Red, Green, and Blue LEDs using a web browser or MIT App Inventor. You can turn LEDs ON, OFF, or ON for a specific duration.

Features

Control Red, Green, and Blue LEDs individually.

Turn LEDs ON/OFF instantly.

Timer-based LED control (turn ON for a few seconds).

Works via web browser or HTTP requests.

Hardware

ESP8266 (NodeMCU / Wemos D1 Mini)

RGB LEDs or separate Red, Green, Blue LEDs

220Ω resistors

Breadboard and jumper wires

Pin Connections

Red LED → D1

Green LED → D6

Blue LED → D7

Common cathode → GND

Software

Arduino IDE with ESP8266 board support

Libraries: ESP8266WiFi, ESP8266WebServer

Setup

Enter your WiFi credentials in the code.

(Optional) Set static IP if needed.

Upload code to ESP8266.

Open Serial Monitor to see the IP address.

Access via browser: http://<ESP_IP>/

Example

Turn Red LED ON for 5 seconds:

http://<ESP_IP>/color?color=red&time=5

Future Improvements

PWM for LED brightness and color mixing

Add authentication for security

Extend to control more devices

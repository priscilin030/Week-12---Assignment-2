/*
  DN1010 Experimental Interaction, Priscilla Lin 2026
  Week 12 - Physical / Remote Computing
  ESP32-C3 Server LED Control
  Turn on/off built-in LED over web server.
  No additional components.
*/

// ====== Reference Libraries ======
#include <WiFi.h>

// ====== Network Credentials ======
const char* ssid     = "ESP32-Access-Pris"; // changed the network name
const char* password = "codingsucks";  // changed to an amazing and creative password

// ====== Network Settings ======
WiFiServer server(80);
String header;            // variable stores HTTP request
String LED_state = "ON"; // variable stores current LED state (on/off)

// ====== Assign LED Pin ======
#define OUTPUT_LED 8

void setup() {
  // ====== Setup Serial Monitor ======
  Serial.begin(115200);

  // ====== Setup LED ======
  pinMode(OUTPUT_LED, OUTPUT); 
  digitalWrite(OUTPUT_LED, LOW); // turn LED on

  // ====== Setup ESP as Access Point ======
  Serial.print("Setting AP (Access Point)…");
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("IP Address: ");
  Serial.println(IP);
  server.begin();
}

void loop(){
  WiFiClient client = server.available();   // listen for incoming clients
  if (client) {                             // if a new client connects
    Serial.println("New Client");   
    String currentLine = "";
    while (client.connected()) {
      if (client.available()) {             // if there's bytes to read from the client
        char c = client.read();             // read a byte
        Serial.write(c);
        header += c;
        if (c == '\n') {
          if (currentLine.length() == 0) {
            // ====== Setup Webpage ======
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();
            
            // ====== Turn LED On/Off ======
            if (header.indexOf("GET /8/on") >= 0) {
              Serial.println("LED on");
              LED_state = "ON";
              digitalWrite(OUTPUT_LED, LOW);
            } else if (header.indexOf("GET /8/off") >= 0) {
              Serial.println("LED off");
              LED_state = "OFF";
              digitalWrite(OUTPUT_LED, HIGH);
            } 
            
            // ====== Display HTML Webpage ======
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            
            // ====== CSS for On/Off Buttons ====== 
            // changed the font to a serif font
            // changed the off button to neon pink and the on button to neon green
            // chnaged the size of the button to become bigger and the spacing between each subject the same
            client.println("<style>html { font-family: Georgia (serif); display: inline-block; margin: 5px auto; text-align: center;}");
            client.println(".button { background-color: #E31087; border: none; color: white; padding: 20px 50px;");
            client.println("text-decoration: none; font-size: 35px; margin: 5px; cursor: pointer;}");
            client.println(".button2 {background-color: #10E341;}</style></head>");
            
            // ====== Webpage Title ======
            // changed the header to match the name of the file
            client.println("<body><h1>ESP32C3_SERVERLED</h1>");
            
            // ====== Display Current State of Button ======
            client.println("<p>LED State - " + LED_state + "</p>"); 
            if (LED_state=="OFF") {
              client.println("<p><a href=\"/8/on\"><button class=\"button\">ON</button></a></p>");
            } else {
              client.println("<p><a href=\"/8/off\"><button class=\"button button2\">OFF</button></a></p>");
            } 
            
            client.println(); // HTTP response ends with another blank line
            break;            // break out of the while loop
          } else {
            currentLine = "";
          }
        } else if (c != '\r') {
          currentLine += c;
        }
      }
    }
    header = "";   // clear the header variable
    client.stop(); // close the connection
    Serial.println("Client disconnected.");
    Serial.println("");
  }
}

// Through this assignment, I learnt how to connect these codes to external devices
// This will be a useful skill to create interactive works using light
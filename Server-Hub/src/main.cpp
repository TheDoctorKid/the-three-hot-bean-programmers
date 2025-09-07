#include <WiFi.h>

// Hub AP credentials
const char *ssid = "Plantnet_Hub";
const char *password = "password";

WiFiServer server(80);

void setup() {
  Serial.begin(9600);

  // Start Access Point
  WiFi.softAP(ssid, password);
  Serial.println("Access Point started");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  // Start server
  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    Serial.println("New client connected");
    while (client.connected()) {
      if (client.available()) {
        String data = client.readStringUntil('\n');
        Serial.print("Received: ");
        Serial.println(data);
      }
    }
    client.stop();
    Serial.println("Client disconnected");
  }
}

#include <WiFi.h>
#include <string.h>

class Transmitter {
  private:
    // Hub AP credentials
    const char* ssid = "Plantnet_Hub";
    const char* password = "password";

    const char* host = "192.168.4.1";  // Hub IP
    const int port = 80;
    int personal_id = -1;

    WiFiClient client;

  public:
    void networkSetup(int id) {
      personal_id = id;

      // Connect to Hub
      WiFi.begin(ssid, password);
      while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
      }
      Serial.println("\nConnected to Hub");
    }

    void tramsmitData(String data) {
      if (client.connect(host, port)) {
        String report = "Sensor: " + String(personal_id) + " reports: " + data;
        client.println(report);
        Serial.println("Sent: " + data);
        client.stop();
      }
  }
};
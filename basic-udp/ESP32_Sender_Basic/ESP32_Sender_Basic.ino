
#include <WiFi.h>
#include <WiFiUdp.h>

const char* ssid = "ReliableUDP_Lab";
const char* password = "network123";

WiFiUDP udp;

IPAddress receiverIP(192, 168, 4, 2);
const int receiverPort = 5005;

const int totalMessages = 100;
int sequence = 1;

unsigned long experimentStart = 0;
bool experimentFinished = false;

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println("Basic UDP Access Point started!");
  Serial.println(WiFi.softAPIP());

  udp.begin(5006);

  Serial.println("Waiting for receiver...");

  while (WiFi.softAPgetStationNum() == 0) {
    delay(100);
  }

  delay(5000);
}

void loop() {
  if (experimentFinished) return;

  if (sequence == 1) {
    experimentStart = millis();
  }

  String message = "SEQ=" + String(sequence) +
                   ";DATA=Hello from ESP32";

  udp.beginPacket(receiverIP, receiverPort);
  udp.print(message);
  udp.endPacket();

  Serial.println("Sent: " + message);

  if (sequence >= totalMessages) {
    unsigned long elapsed = millis() - experimentStart;

    Serial.println("\n===== BASIC UDP SENDER RESULTS =====");
    Serial.println("Original messages: 100");
    Serial.println("Transmission attempts: 100");
    Serial.println("Retransmissions: 0");
    Serial.println("Confirmed deliveries: Unknown");

    Serial.print("Completion time: ");
    Serial.print(elapsed / 1000.0);
    Serial.println(" seconds");

    Serial.println("====================================");

    experimentFinished = true;
    return;
  }

  sequence++;
  delay(100);
}

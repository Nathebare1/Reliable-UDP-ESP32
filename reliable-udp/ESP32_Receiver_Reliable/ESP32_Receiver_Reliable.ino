
#include <WiFi.h>
#include <WiFiUdp.h>

const char* ssid = "ReliableUDP_Lab";
const char* password = "network123";

WiFiUDP udp;

const int localPort = 5005;

int lastSequence = -1;
bool simulateLoss = true;
int lastDroppedSequence = -1;
int uniqueReceived = 0;
int duplicates = 0;
int dataLosses = 0;
int ackLosses = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.mode(WIFI_STA);

  // Static IP address for predictable communication
  WiFi.config(
    IPAddress(192, 168, 4, 2),
    IPAddress(192, 168, 4, 1),
    IPAddress(255, 255, 255, 0)
  );

  WiFi.begin(ssid, password);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected to Access Point!");
  Serial.print("Receiver IP: ");
  Serial.println(WiFi.localIP());

  udp.begin(localPort);
  Serial.println("UDP receiver listening...");
}

void loop() {
  int packetSize = udp.parsePacket();

  if (packetSize > 0) {
    char buffer[256];
    int len = udp.read(buffer, sizeof(buffer) - 1);

    if (len <= 0) return;

    buffer[len] = '\0';
    String message = String(buffer);

    int end = message.indexOf(";");

    if (message.startsWith("SEQ=") && end > 4) {

      int seq = message.substring(4, end).toInt();

      // Simulate DATA loss
      if (simulateLoss && seq % 7 == 0 &&
          seq != lastDroppedSequence) {

        lastDroppedSequence = seq;
        dataLosses++;

        Serial.println("Simulated DATA loss: SEQ=" + String(seq));
        return;
      }

      // Detect duplicates
      if (seq == lastSequence) {
        duplicates++;
        Serial.println("Duplicate detected: SEQ=" + String(seq));

      } else {
        uniqueReceived++;
        lastSequence = seq;

        Serial.println("New packet received: " + message);

        // Simulate ACK loss
        if (simulateLoss && seq % 5 == 0) {
          ackLosses++;
          Serial.println("Simulated ACK loss: SEQ=" + String(seq));
          return;
        }
      }

      // Send acknowledgment
      String ack = "ACK=" + String(seq);

      udp.beginPacket(udp.remoteIP(), udp.remotePort());
      udp.print(ack);
      udp.endPacket();

      Serial.println("Sent: " + ack);

      // Display experimental results
      if (seq == 100) {
        Serial.println("\n===== RECEIVER RESULTS =====");

        Serial.println("Unique messages received: " + String(uniqueReceived));
        Serial.println("Duplicates detected: " + String(duplicates));
        Serial.println("Simulated DATA losses: " + String(dataLosses));
        Serial.println("Simulated ACK losses: " + String(ackLosses));

        Serial.print("Delivery rate: ");
        Serial.print(100.0 * uniqueReceived / 100);
        Serial.println("%");

        Serial.println("============================");
      }
    }
  }
}

#include <WiFi.h>
#include <WiFiUdp.h>

const char* ssid = "ReliableUDP_Lab";
const char* password = "network123";

WiFiUDP udp;

IPAddress receiverIP(192, 168, 4, 2);
const int receiverPort = 5005;

int sequence = 1;
const int totalMessages = 100;

int totalAttempts = 0;
int confirmedDeliveries = 0;
int failedDeliveries = 0;
int retransmissions = 0;

unsigned long experimentStart = 0;
bool experimentFinished = false;

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.mode(WIFI_AP);

  if (!WiFi.softAP(ssid, password)) {
    Serial.println("Access Point failed!");
    return;
  }

  Serial.println("Access Point started!");
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  udp.begin(5006);
}

void loop() {

  if (experimentFinished) return;

  if (sequence == 1) {
    experimentStart = millis();
  }

  String message = "SEQ=" + String(sequence) +
                   ";DATA=Hello from ESP32";

  bool acknowledged = false;
  int attempts = 0;
  const int maxAttempts = 5;

  while (!acknowledged && attempts < maxAttempts) {

    attempts++;
    totalAttempts++;

    if (attempts > 1) {
      retransmissions++;
    }

    udp.beginPacket(receiverIP, receiverPort);
    udp.print(message);
    udp.endPacket();

    Serial.println("Sent: " + message +
                   " | Attempt: " + String(attempts));

    unsigned long startTime = millis();

    while (millis() - startTime < 1000) {

      int packetSize = udp.parsePacket();

      if (packetSize > 0) {
        char buffer[100];
        int len = udp.read(buffer, sizeof(buffer) - 1);

        if (len <= 0) continue;

        buffer[len] = '\0';
        String ack = String(buffer);

        if (ack == "ACK=" + String(sequence)) {
          acknowledged = true;
          Serial.println("Received: " + ack);
          break;
        }
      }

      delay(1);
    }

    if (!acknowledged) {
      Serial.println("Timeout: No ACK received");
    }
  }

  if (acknowledged) {
    confirmedDeliveries++;
    Serial.println("Delivery confirmed!");
  } else {
    failedDeliveries++;
    Serial.println("Delivery unconfirmed: Retry limit reached");
  }

  if (sequence >= totalMessages) {

    unsigned long elapsed = millis() - experimentStart;

    Serial.println("\n===== EXPERIMENT RESULTS =====");

    Serial.println("Original messages: " + String(totalMessages));
    Serial.println("Total attempts: " + String(totalAttempts));
    Serial.println("Confirmed deliveries: " + String(confirmedDeliveries));
    Serial.println("Unconfirmed deliveries: " + String(failedDeliveries));
    Serial.println("Retransmissions: " + String(retransmissions));

    Serial.print("Confirmed delivery rate: ");
    Serial.print(100.0 * confirmedDeliveries / totalMessages);
    Serial.println("%");

    Serial.print("Completion time: ");
    Serial.print(elapsed / 1000.0);
    Serial.println(" seconds");

    Serial.println("==============================");

    experimentFinished = true;
    return;
  }

  sequence++;
  delay(100);
}

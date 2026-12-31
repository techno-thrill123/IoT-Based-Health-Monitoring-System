#include <ESP8266WiFi.h>
#include <PulseSensorPlayground.h> 
#include "ThingSpeak.h"

const char* ssid = "manasa";
const char* password = "Bujji@23";

WiFiClient client;

unsigned long myChannelNumber = 2202285;
const char* myWriteAPIKey = "INO2L43DR89YHAVN";

unsigned long lastTime = 0;
unsigned long timerDelay = 100;

int heartpulseBPM;
int pulseCount = 0;

void setup() {
  Serial.begin(9600);
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);
}

void loop() {
  if ((millis() - lastTime) > timerDelay) {
    if (WiFi.status() != WL_CONNECTED) {
      Serial.print("Attempting to connect");
      while (WiFi.status() != WL_CONNECTED) {
        WiFi.begin(ssid, password);
        delay(5000);
      }
      Serial.println("\nConnected.");
    }

    heartpulseBPM = analogRead(D0);
    Serial.print("Heart rate: ");
    heartpulseBPM = heartpulseBPM / 12;
    Serial.println(heartpulseBPM);

    if (heartpulseBPM > 550) { // Replace 'threshold' with your desired threshold value
      pulseCount++;
    }

    int bpm = pulseCount * 6;
    ThingSpeak.setField(2, bpm);

    int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);

    if (x == 200) {
      Serial.println("Channel update successful.");
    } else {
      Serial.println("Problem updating channel. HTTP error code " + String(x));
    }

    lastTime = millis();
  }
}


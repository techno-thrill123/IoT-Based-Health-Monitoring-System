
#include <ESP8266WiFi.h>
#include <PulseSensorPlayground.h> 
#include "ThingSpeak.h"



const char* ssid = "manasa";   // your network SSID (name)
const char* password = "Bujji@23";   // your network password


WiFiClient  client;

unsigned long myChannelNumber = 2202285;
const char * myWriteAPIKey = "INO2L43DR89YHAVN";

// Timer variables
unsigned long lastTime = 0;
unsigned long timerDelay = 100;


int heartpulseBPM;   //pulse sensor 

String myStatus = "";




void setup() {
  Serial.begin(9600);  //Initialize serial
  
  
  WiFi.mode(WIFI_STA);   
  ThingSpeak.begin(client);  // Initialize ThingSpeak
}

void loop() {
  if ((millis() - lastTime) > timerDelay) {
    
    // Connect or reconnect to WiFi
    if(WiFi.status() != WL_CONNECTED){
      Serial.print("Attempting to connect");
      while(WiFi.status() != WL_CONNECTED){
        WiFi.begin(ssid, password); 
        delay(5000);     
      } 
      Serial.println("\nConnected.");
    }

    
    heartpulseBPM = analogRead(D0);
    Serial.print("Heart rate:");
    heartpulseBPM=heartpulseBPM/12;
    Serial.println(heartpulseBPM);
    

    
    
    
    
    // set the fields with the values
    //ThingSpeak.setField(1, mq7Value);
    ThingSpeak.setField(2, heartpulseBPM);
   // ThingSpeak.setField(3, mq135Value);

    
    // Write to ThingSpeak. There are up to 8 fields in a channel, allowing you to store up to 8 different
    // pieces of information in a channel.  Here, we write to field 1.
    int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);

    if(x == 200){
      Serial.println("Channel update successful.");
    }
    else{
      Serial.println("Problem updating channel. HTTP error code " + String(x));
    }
    lastTime = millis();
  }
}
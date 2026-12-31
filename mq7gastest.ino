
#include <ESP8266WiFi.h>
#include "ThingSpeak.h"
#include <LiquidCrystal_I2C.h> //later to be put



const char* ssid = "manasa";   // your network SSID (name)
const char* password = "Bujji@23";   // your network password


WiFiClient  client;

unsigned long myChannelNumber = 2202285;
const char * myWriteAPIKey = "INO2L43DR89YHAVN";

// Timer variables
unsigned long lastTime = 0;
unsigned long timerDelay = 100;

// Variable to hold temperature readings
//int mq7Value;
int mq135Value;
//int heartpulseBPM;   //pulse sensor 
//uncomment if you want to get temperature in Fahrenheit
//float mq7;
String myStatus = "";

// LCD I2C display variables
//LiquidCrystal_I2C lcd(0x27, 16, 2);

// Define variables for testing menu
//const int timeout = 1000; // Define timeout of 10 sec
//long time0;


void setup() {
  Serial.begin(9600);  //Initialize serial
  //initBME(); 

  //lcd.begin();      // Initialize the LCD display
  //lcd.init();
  //lcd.backlight();       // Enable LCD backlight
  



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

    mq135Value = analogRead(1);
    Serial.print("Mq 135 value:");
    Serial.println(mq135Value);
   
    ThingSpeak.setField(3, mq135Value);

    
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
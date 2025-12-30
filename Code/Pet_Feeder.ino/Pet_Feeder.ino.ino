#include <WiFi.h>
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"
#include <ESP32Servo.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <LiquidCrystal_PCF8574.h>

// WiFi and MQTT credentials
#define WIFI_SSID "YOUR_WIFI_NAME"        // <--- Update this
#define WIFI_PASS "YOUR_WIFI_PASSWORD"    // <--- Update this
#define MQTT_SERV "io.adafruit.com"
#define MQTT_PORT 1883
#define MQTT_NAME "YOUR_ADAFRUIT_USERNAME" // <--- Update this
#define MQTT_PASS "YOUR_ADAFRUIT_KEY"      // <--- Update this

// NTP client setup
WiFiUDP ntpUDP;
const long utcOffsetInSeconds = 19800; // IST offset: 5 hours 30 minutes (5*60*60 + 30*60)
NTPClient timeClient(ntpUDP, "pool.ntp.org", utcOffsetInSeconds, 60000);

// LCD setup
LiquidCrystal_PCF8574 lcd(0x27); // Adjust the address if needed

// Set up MQTT and WiFi clients
WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, MQTT_SERV, MQTT_PORT, MQTT_NAME, MQTT_PASS);
Adafruit_MQTT_Subscribe iep = Adafruit_MQTT_Subscribe(&mqtt, MQTT_NAME "/f/iep");

// Servo setup
Servo servo;
int SERVO_PIN = 25;    // The pin which the servo is attached to (update to suitable pin for ESP32)
int CLOSE_ANGLE = 0;   // The closing angle of the servo motor arm
int OPEN_ANGLE = 90;   // Updated opening angle of the servo motor arm

// Function prototypes
void MQTT_connect();
void open_door();
void close_door();

// Variables for time and feeding
int hh, mm, ss;
int feed_hour = 0;
int feed_minute = 0;
boolean feed = true; // condition for alarm

void setup() {
  Serial.begin(115200);
  Wire.begin();
  lcd.begin(16, 2); // Initialize with the dimensions of the display (16 columns, 2 rows)
  lcd.setBacklight(255); // Turn on the backlight
  lcd.print("Starting...");

  // Connect to WiFi
  Serial.print("\n\nConnecting to WiFi... ");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected!");
  lcd.clear();
  lcd.print("WiFi connected!");

  // Initialize NTP Client
  timeClient.begin();

  // Subscribe to the MQTT feed
  mqtt.subscribe(&iep);

  // Attach the servo
  servo.attach(SERVO_PIN);
  servo.write(CLOSE_ANGLE);
}

void loop() {
  MQTT_connect();
  timeClient.update();

  // Get the current time
  hh = timeClient.getHours();
  mm = timeClient.getMinutes();
  ss = timeClient.getSeconds();

  // Display the time on the LCD
  lcd.setCursor(0, 0);
  lcd.print("Time:");
  lcd.print(hh);
  lcd.print(":");
  lcd.print(mm);
  lcd.print(":");
  lcd.print(ss);

  // Check for MQTT messages
  Adafruit_MQTT_Subscribe *subscription;
  while ((subscription = mqtt.readSubscription(5000))) {
    if (subscription == &iep) {
      Serial.println((char*) iep.lastread);

      if (!strcmp((char*) iep.lastread, "on")) {
        open_door();
        delay(2000); // Updated delay
        close_door();
      }
      if (!strcmp((char*) iep.lastread, "Morning")) {
        feed_hour = 10;
        feed_minute = 30; 
      }
      if (!strcmp((char*) iep.lastread, "Afternoon")) {
        feed_hour = 13;
        feed_minute = 30; 
      }
      if (!strcmp((char*) iep.lastread, "Evening")) {
        feed_hour = 18;
        feed_minute = 30; 
      }
    }
  }

  // Check for feeding time
  if (hh == feed_hour && mm == feed_minute && feed == true) { 
    open_door();
    delay(2000); // Updated delay
    close_door();
    feed = false; 
  }
}

void MQTT_connect() {
  int8_t ret;

  // Stop if already connected
  if (mqtt.connected()) {
    return;
  }

  uint8_t retries = 3;
  while ((ret = mqtt.connect()) != 0) { // connect will return 0 for connected
    mqtt.disconnect();
    delay(5000);  // wait 5 seconds
    retries--;
    if (retries == 0) {
      while (1);
    }
  }
}

void open_door() {
  servo.write(OPEN_ANGLE);   // Send the command to the servo motor to open the trap door
}

void close_door() {
  servo.write(CLOSE_ANGLE);  // Send the command to the servo motor to close the servo motor arm
}

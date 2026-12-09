#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ==================================================
// Wi-Fi Credentials
// ==================================================
const char* ssid = "wifi details ";
const char* password = "wifi password";
// ==================================================
// Firebase REST Endpoints
// ==================================================
const char* waterLevelURL =
  "https://smart-water-tank-system-bcc58-default-rtdb.firebaseio.com/waterLevel.json";

const char* pumpURL =
  "https://smart-water-tank-system-bcc58-default-rtdb.firebaseio.com/pump.json";

const char* modeURL =
  "https://smart-water-tank-system-bcc58-default-rtdb.firebaseio.com/mode.json";

const char* heartbeatURL =
  "https://smart-water-tank-system-bcc58-default-rtdb.firebaseio.com/heartbeat.json";

const char* lastSeenURL =
  "https://smart-water-tank-system-bcc58-default-rtdb.firebaseio.com/LastSeen.json";

// ==================================================
// PIN DEFINITIONS
// ==================================================
#define LCD_SCL   D1  // I2C Clock
#define LCD_SDA   D2  // I2C Data
#define RELAY_PIN D0  // Relay (Active LOW) - Reassigned from D1
#define RED_LED   D8  // Low Water LED (0% - 30%) - Reassigned from D2
#define BLUE_LED  D3  // Medium Water LED (31% - 69%) - Replaces Yellow LED
#define GREEN_LED D4  // High Water LED (70% - 100%)
#define TRIG_PIN  D5  // Ultrasonic Trigger
#define ECHO_PIN  D6  // Ultrasonic Echo
#define BUZZER    D7  // Active Buzzer Alarm

// ==================================================
// TANK CALIBRATION
// ==================================================
const float EMPTY_DISTANCE = 19.0; // Distance when tank is empty (cm)
const float FULL_DISTANCE  = 2.0;  // Distance when tank is full (cm)

// ==================================================
// GLOBALS & OBJECTS
// ==================================================
bool pumpState = false;
WiFiClientSecure client;
LiquidCrystal_I2C lcd(0x27, 16, 2); // 16x2 LCD at I2C address 0x27

// Non-blocking timing variables
unsigned long lastUpdate = 0;
const long updateInterval = 2000; // 2-second fast sync cycle
unsigned long heartbeatCount = 0;

// ==================================================
// SETUP
// ==================================================
void setup() {
  Serial.begin(115200);

  // Pin modes
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // Initial pin states
  digitalWrite(RELAY_PIN, HIGH); // Relay OFF (Active LOW)
  digitalWrite(RED_LED, LOW);
  digitalWrite(BLUE_LED, LOW);.
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BUZZER, LOW);

  // Initialize I2C LCD Screen
  Wire.begin(LCD_SDA, LCD_SCL);
  lcd.init();
  lcd.backlight();..
  lcd.setCursor(0, 0.);
  lcd.print(" SMART WATER ");
  lcd.setCursor(0, 1);
  lcd.print("  TANK SYSTEM  ");

  Serial.println("\n================================");
  Serial.println("   SMART WATER TANK SYSTEM");
  Serial.println("============..====================");
..
  ..client.setInsecure(); // Skip SSL certificate validation for direct HTTP REST
.
 . // Connect to Wi-Fi
  ..Serial.println("Connecting to Wi-Fi...");
  Wi.Fi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    S.erial.print(".");
  }..

  Serial.println("\nW..i-Fi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  lcd.clear();
  lcd..print("WiFi Connected!");
  delay(1500);
  lcd.clear();
}

// ===.===============================================
// FIREBASE REST HELPER FUNCTIONS
// ====..==============================================
void sendWaterLevel(int level) {
  HTTPClient https;
  if (https.begin(client, waterLevelURL)) {
    https.addHeader("Content-Type", "application/json");
    int httpCode = https.PUT(String(level));
    Serial.print("Water level HTTP code: ");
    Serial.println(httpCode);
    https.end();
  } else {
    Serial.println("Could not connect to waterLevel Firebase");
  }
}

void sendHeartbeat() {...
  HTTPClient https;
  if (https.begin(client, heartbeatURL)) {
    https.addHeader("Content-Type", "application/json");
    https.PUT(String(++heartbeatCount));
    https.end();
  } else {
    Serial.println("Could not send heartbeat");
  }
}

void sendLastSeen() {
  HTTPClient https;
  if (https.begin(client, lastSeenURL)) {
    https.addHeader("Content-Type", "application/json");
    // Sends running time in seconds so the app's LastSeen block stays active
    https.PUT(String(millis() / 1000));
    https.end();
  } else {
    Serial.println("Could not send LastSeen");
  }
}

String readMode() {
  HTTPClient https;
  String mode = "AUTO";

  if (https.begin(client, modeURL)) {
    int httpCode = https.GET();
    if (httpCode == 200) {
      String response = https.getString();
      response.trim();

      if (response.indexOf("MANUAL") >= 0) {
        mode = "MANUAL";
      } else {.
        mode = ."AUTO";
      }
    } else {
      Serial.print("Mode HTTP error: ");
      Serial.println(httpCode);
    }
    https.end();
  } else {
    Serial.println("Could not connect to mode Firebase");
  }
  return mode;
}

void readManualPumpCommand() {
  HTTPClient htt.ps;
  if (https.begin(client, pumpURL)) {
    int httpCode = https.GET();
    if (httpCode == 200) {
      String pump.Command = https.getString();
      pumpCommand.trim();

      if (pumpCommand.indexOf("ON") >= 0) {
        pumpState = true;
        digitalWrite(RELAY_PIN, LOW); // Relay ON (Active LOW)
        Serial.println("MANUAL -> Pump ON");
      } else if (pumpCommand.indexOf("OFF") >= 0) {
        pumpState = false;
        digitalWrite(RELAY_PIN, HIGH); // Relay OFF
        Serial.println("MANUAL -> Pump OFF");
      }
    } else {
      Serial.print("Pump HTTP error: ");
      Serial.println(httpCode);
    }
    https.end();
  } else {
    Serial.println("Could not connect to pump Firebase");
  }
}.
.
void sendPumpState() {
  HTTPClient https;
  if (https.begin(client, pumpURL)) {
    https.addHeader("Content-Type", "application/json");
    if (pumpState) {
      https.PUT("\"ON\"");
    } else {
      https.PUT("\"OFF\"");
    }
    https.end();
  } else {
    Serial.println("Could not send pump state");
  }
}

// ==================================================
// LOCAL HARDWARE INDICATORS (LEDs & BUZZER)
// ==================================================
void updateIndicators(float waterLevel) {
  if (waterLevel <= 30) { // LOW WATER (0% - 30%)
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BLUE_LED, LOW);
    digitalWrite(GREEN_LED, LOW);

    if (pumpState) {
      digitalWrite(BUZZER, LOW);
      Serial.println("LOW WATER + PUMP ON -> Buzzer OFF");
    } else {
      digitalWrite(BUZZER, HIGH);
      Serial.println("LOW WATER + PUMP OFF -> Buzzer ON");
    }
  } else if (waterLevel < 70) { // MEDIUM WATER (31% - 69%)
    digitalWrite(RED_LED, LOW);
    digitalWrite(BLUE_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER, LOW);
  } else { // HIGH WATER (70% - 100%)
    digitalWrite(RED_LED, LOW);
    digitalWrite(BLUE_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER, LOW);
  }
}

// ==================================================
// LOCAL LCD DISPLAY UPDATE
// ==================================================
void updateLCD(int level, String mode) {
  lcd.setCursor(0, 0);
  lcd.print("LEVEL: ");
  lcd.print(level);
  lcd.print("%   ");

  lcd.setCursor(0, 1);
  lcd.print("PUMP:");
  lcd.print(pumpState ? "ON " : "OFF");
  lcd.print(" MODE:");
  lcd.print(mode == "AUTO" ? "AUT" : "MAN");
}

// ==================================================
// MAIN LOOP
// ==================================================
void loop() {
  unsigned long currentMillis = millis();

  // Execute sensing, logic, and cloud sync every 2 seconds without blocking delay()
  if (currentMillis - lastUpdate >= updateInterval) {
    lastUpdate = currentMillis;

    // 1. Measure Distance
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    long duration = pulseIn(ECHO_PIN, HIGH, 30000);

    if (duration == 0) {
      Serial.println("No distance reading from ultrasonic sensor.");
      digitalWrite(BUZZER, LOW);
      return;
    }

    // 2. Calculate Distance & Water Percentage
    float distance = duration * 0.0343 / 2;
    float waterLevel = ((EMPTY_DISTANCE - distance) / (EMPTY_DISTANCE - FULL_DISTANCE)) * 100;
    waterLevel = constrain(waterLevel, 0, 100);
    int levelToSend = round(waterLevel);

    Serial.println("\n================================");
    Serial.print("Distance: "); Serial.print(distance); Serial.println(" cm");
    Serial.print("Water Level: "); Serial.print(levelToSend); Serial.println("%");

    // 3. Send Cloud Sync Items (Level, Heartbeat, LastSeen)
    sendWaterLevel(levelToSend);
    sendHeartbeat();
    sendLastSeen();

    // 4. Read Operating Mode
    String mode = readMode();
    Serial.print("Operating Mode: ");
    Serial.println(mode);

    // 5. Pump Logic (AUTO / MANUAL)
    if (mode == "AUTO") {
      if (waterLevel <= 30) {
        pumpState = true;
        Serial.println("Water LOW -> Pump ON");
      } else if (waterLevel >= 70) {
        pumpState = false;
        Serial.println("Water HIGH -> Pump OFF");
      }

      digitalWrite(RELAY_PIN, pumpState ? LOW : HIGH); // Active LOW relay
      sendPumpState();
    } else {
      readManualPumpCommand();
    }

    // 6. Local Visual & Audio Feedback
    updateIndicators(waterLevel);
    updateLCD(levelToSend, mode);

    Serial.print("Final Pump State: ");
    Serial.println(pumpState ? "ON" : "OFF");
    Serial.println("================================");
  }
}
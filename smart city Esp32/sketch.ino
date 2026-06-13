/* * Smart City Emergency Response & Safety Management System
 * Architecture by: Senior IoT Engineer
 */

// --- BLYNK CREDENTIALS (REPLACE THESE) ---
#define BLYNK_TEMPLATE_ID "TMPL3c4a_DTDW"
#define BLYNK_TEMPLATE_NAME "smart city system"
#define BLYNK_AUTH_TOKEN "IrIha0WQpKhiL-20S9x7wto7i4uw32dF"

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <ESP32Servo.h>

// --- WIFI CREDENTIALS (WOKWI DEFAULT) ---
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

// --- PIN DEFINITIONS ---
#define OLED_SDA 21
#define OLED_SCL 22
#define DHT_PIN 15
#define TRIG_PIN 5
#define ECHO_PIN 18
#define MQ2_PIN 34
#define SERVO_PIN 13
#define RELAY_PIN 12
#define BUZZER_PIN 14
#define BTN_PIN 4
#define RED_LED 2
#define GREEN_LED 0

// --- CONSTANTS & OBJECTS ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define DHTTYPE DHT22
DHT dht(DHT_PIN, DHTTYPE);
Servo barrierServo;
BlynkTimer timer;

// --- GLOBAL VARIABLES ---
float temperature = 0.0;
int gasValue = 0;
long distance = 0;
bool buttonPressed = false;

String parkingStatus = "Available";
String airStatus = "Safe";
String fireStatus = "Normal";
String barrierStatus = "Closed";
String cityStatus = "NORMAL";

void setup() {
  Serial.begin(115200);

  // Pin Modes
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BTN_PIN, INPUT_PULLUP);

  // Initial States
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);

  // Servo Setup
  barrierServo.attach(SERVO_PIN);
  barrierServo.write(0); // Closed initially

  // DHT & OLED Setup
  dht.begin();
  Wire.begin(OLED_SDA, OLED_SCL);
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  display.clearDisplay();
  display.setTextColor(WHITE);

  // Blynk Connection
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Setup Timer for non-blocking execution (every 1 second)
  timer.setInterval(1000L, mainSystemLoop);
}

void loop() {
  Blynk.run();
  timer.run();
}

// --- SENSOR READING FUNCTION ---
void readSensors() {
  // 1. Temperature
  temperature = dht.readTemperature();
  if (isnan(temperature)) temperature = 0.0;

  // 2. Gas
  gasValue = analogRead(MQ2_PIN);

  // 3. Distance (HC-SR04)
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  distance = duration * 0.034 / 2;

  // 4. Button
  buttonPressed = (digitalRead(BTN_PIN) == LOW);
}

// --- LOGIC & EVALUATION FUNCTION ---
void evaluateConditions() {
  bool isCityEmergency = (gasValue > 600 && temperature > 35.0);
  bool isFireAlert = (temperature > 35.0);
  bool isPollutionAlert = (gasValue > 600);
  bool isParkingFull = (distance < 10);

  // Reset Actuators before evaluation
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RELAY_PIN, LOW);
  int servoPos = 0;
  
  // 1. City Emergency Mode (Highest Priority)
  if (isCityEmergency) {
    cityStatus = "EMERGENCY";
    fireStatus = "Fire Alert";
    airStatus = "Pollution Alert";
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(RELAY_PIN, HIGH);
    servoPos = 90;
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
  } 
  // 2. Citizen Emergency Button
  else if (buttonPressed) {
    cityStatus = "EMERGENCY";
    digitalWrite(BUZZER_PIN, HIGH);
    servoPos = 90;
    // Keep other statuses as is, process parking LEDs normally
    processParking(isParkingFull);
  }
  // 3. Individual Alerts
  else {
    // Air Quality Logic
    if (isPollutionAlert) {
      airStatus = "Pollution Alert";
      digitalWrite(BUZZER_PIN, HIGH);
    } else {
      airStatus = "Safe";
    }

    // Fire Risk Logic
    if (isFireAlert) {
      fireStatus = "Fire Alert";
      digitalWrite(BUZZER_PIN, HIGH);
      digitalWrite(RELAY_PIN, HIGH);
    } else {
      fireStatus = "Normal";
    }

    // Parking Logic
    processParking(isParkingFull);

    // Set City Status
    if (isPollutionAlert || isFireAlert) {
      cityStatus = "WARNING";
    } else {
      cityStatus = "NORMAL";
    }
  }

  // Update Servo
  barrierServo.write(servoPos);
  barrierStatus = (servoPos == 90) ? "Open" : "Closed";
}

void processParking(bool isFull) {
  if (isFull) {
    parkingStatus = "Full";
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
  } else {
    parkingStatus = "Available";
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
  }
}

// --- OLED DISPLAY FUNCTION ---
void updateOLED() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0,0);
  
  if (cityStatus == "EMERGENCY") {
    display.setTextSize(2);
    display.println("EMERGENCY!");
    display.setTextSize(1);
    display.println("EVACUATE AREA");
    if(buttonPressed) display.println("Citizen Reported!");
  } else {
    display.print("Status: "); display.println(cityStatus);
    display.print("Parking: "); display.println(parkingStatus);
    display.print("Gas: "); display.println(airStatus);
    display.print("Temp: "); display.print(temperature, 1); display.println(" C");
    display.print("Barrier: "); display.println(barrierStatus);
  }
  display.display();
}

// --- BLYNK CLOUD SYNC ---
void updateBlynk() {
  Blynk.virtualWrite(V0, temperature);
  Blynk.virtualWrite(V1, gasValue);
  Blynk.virtualWrite(V2, distance);
  Blynk.virtualWrite(V3, parkingStatus);
  Blynk.virtualWrite(V4, airStatus);
  Blynk.virtualWrite(V5, fireStatus);
  Blynk.virtualWrite(V6, barrierStatus);
  Blynk.virtualWrite(V7, cityStatus);
  
  // Update Emergency LED widget in Blynk
  int alertLevel = (cityStatus == "EMERGENCY" || cityStatus == "WARNING") ? 1 : 0;
  Blynk.virtualWrite(V8, alertLevel * 255); // Turn Blynk LED on/off
  Blynk.virtualWrite(V9, digitalRead(RELAY_PIN)); // Relay Status
}

// --- MAIN LOOP RUNNER ---
void mainSystemLoop() {
  readSensors();
  evaluateConditions();
  updateOLED();
  updateBlynk();
}
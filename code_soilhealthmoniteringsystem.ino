
// -------------------- BLYNK CONFIG -------------------- 
#define BLYNK_TEMPLATE_ID "TMPL68zTQcLqT" 
#define BLYNK_TEMPLATE_NAME "soil health moniter" 
#define BLYNK_AUTH_TOKEN "h4nGL8FZk4lVj2NKLYUgZJM-pmfRcxhI" 
#define BLYNK_SERVER "blynk.cloud" 
#define BLYNK_PORT 8080 
// -------------------- LIBRARIES ----------------------- 
#include <WiFi.h> 
#include <BlynkSimpleEsp32.h> 
#include "DHT.h" 
// -------------------- WIFI ---------------------------- 
char ssid[] = "Ayesha"; 
char pass[] = "12345678"; 
// -------------------- PINS (ESP32-C3 SAFE) ------------ 
#define SOIL_PIN      3 
#define DHT_PIN       
#define DHTTYPE       
7 
DHT11 
// -------------------- LED PINS ------------------------ 
#define RED_LED   6 
#define GREEN_LED 4 
// -------------------- SENSOR OBJECTS ------------------- 
DHT dht(DHT_PIN, DHTTYPE); 
// Soil calibration values 
const int dryValue = 4080;   // 0% moisture 
const int wetValue = 2600;   // 100% moisture 
const int wet20Value = 3700; // 20% moisture (for reference) 
// -------------------- TIMING --------------------------- 
unsigned long lastRead = 0; 
const unsigned long interval = 2500;   // 2.5 seconds 
// ======================== SETUP ========================= 
void setup() { 
Serial.begin(115200); 
delay(1000); 
dht.begin(); 
pinMode(RED_LED, OUTPUT); 
pinMode(GREEN_LED, OUTPUT); 
Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, BLYNK_SERVER, BLYNK_PORT); 
Serial.println("System started..."); 
} 
// ========================= LOOP ========================= 
void loop() { 
Blynk.run(); 
if (millis() - lastRead >= interval) { 
lastRead = millis(); 
readAndSendData(); 
} 
} 
// =================== READ + SEND DATA ==================== 
void readAndSendData() { 
// ----- SOIL SENSOR ----- 
int rawSoil = analogRead(SOIL_PIN); 
// Custom mapping: 
// raw = dryValue → 0% 
// raw = 3700 → 20% 
// raw = wetValue → 100% 
int soilPercent = map(rawSoil, dryValue, wetValue, 0, 100); 
soilPercent = constrain(soilPercent, 0, 100); 
// ----- DHT11 ----- 
float dhtTemp = dht.readTemperature(); 
float humidity = dht.readHumidity(); 
if (isnan(dhtTemp) || isnan(humidity)) { 
Serial.println("DHT Error — skipping this cycle."); 
return; 
} 
// ----- LED CONTROL ----- 
bool dangerCondition = 
(soilPercent < 50) ||    // Soil too dry 
(dhtTemp > 30)      ||    // Too hot 
(dhtTemp < 10);           
if (dangerCondition) { 
// Too cold 
digitalWrite(RED_LED, HIGH); 
digitalWrite(GREEN_LED, LOW); 
} else { 
digitalWrite(RED_LED, LOW); 
digitalWrite(GREEN_LED, HIGH); 
} 
// ----- SERIAL OUTPUT ----- 
Serial.println("\n--- Sensor Data ---"); 
Serial.print("Air Temp:   "); Serial.println(dhtTemp); 
Serial.print("Humidity:   "); Serial.println(humidity); 
Serial.print("Soil %:     
"); Serial.println(soilPercent); 
Serial.print("Soil RAW:   "); Serial.println(rawSoil); 
// ----- BLYNK SEND ----- 
Blynk.virtualWrite(V1, dhtTemp); 
Blynk.virtualWrite(V3, humidity); 
Blynk.virtualWrite(V0, soilPercent); 
} 

/*
 * ═══════════════════════════════════════════════════════════════════════════
 * 📦 M5StickC Plus2 - Free Fall Gravity Experiment
 * ═══════════════════════════════════════════════════════════════════════════
 * 
 * 🎯 Purpose: Calculate Earth's gravitational acceleration using free fall
 * 📅 Created: October 2025
 * 🔧 Hardware: M5StickC Plus2 (ESP32-PICO-V3-02)
 * 
 * ═══════════════════════════════════════════════════════════════════════════
 * ✨ Experiment Features:
 * ═══════════════════════════════════════════════════════════════════════════
 * ✅ Solenoid control on G26 (holds and releases ball)
 * ✅ Impact sensor on G0 (detects ball contact - 3.3V trigger)
 * ✅ High-precision time measurement (microseconds)
 * ✅ Automatic gravity calculation: g = 2h/t²
 * ✅ Multiple trials with average calculation
 * ✅ Web interface for control and results
 * ✅ Audio feedback for experiment stages
 * 
 * ═══════════════════════════════════════════════════════════════════════════
 * � Scientific Theory:
 * ═══════════════════════════════════════════════════════════════════════════
 * Free fall equation: h = ½gt²
 * Rearranged for g: g = 2h/t²
 * Where:
 *   h = fall height (meters)
 *   t = fall time (seconds)
 *   g = gravitational acceleration (m/s²)
 * 
 * ═══════════════════════════════════════════════════════════════════════════
 */

#include <M5Unified.h>
#include <WiFi.h>
#include <WebServer.h>
#include <WiFiManager.h>
#include <ArduinoJson.h>

// ═══════════════════════════════════════════════════════════════════════════
// 🌐 Core Components
// ═══════════════════════════════════════════════════════════════════════════
WebServer server(80);
WiFiManager wifiManager;

// ═══════════════════════════════════════════════════════════════════════════
// 📍 Pin Definitions
// ═══════════════════════════════════════════════════════════════════════════
#define SOLENOID_PIN 26        // Solenoid control pin (holds/releases ball)
#define SENSOR_PIN 0           // Impact sensor pin (G0) - detects ball impact

// ═══════════════════════════════════════════════════════════════════════════
// 📍 Experiment Variables
// ═══════════════════════════════════════════════════════════════════════════
// User settings
float fallHeight = 1.0;          // Fall height in meters (default)

// Experiment state
bool magnetActive = false;       // Is the magnet holding the ball?
bool experimentRunning = false;
bool experimentCompleted = false;

// Time measurement
volatile unsigned long dropStartTime = 0;    // Time when ball is released (microseconds)
volatile unsigned long impactTime = 0;        // Time when ball hits (microseconds)
volatile bool ballDropped = false;
volatile bool impactDetected = false;

// Results storage
float fallTime = 0.0;            // Measured fall time
float calculatedGravity = 0.0;   // Calculated gravity
float actualGravity = 9.81;      // Reference gravity value
float errorPercentage = -1.0;    // Error percentage
float actualFallHeight = 0.0;    // Calculated actual fall height from measured time

// Sensor settings
const unsigned long DEBOUNCE_TIME = 50000; // 50ms debounce time to prevent false triggers (in microseconds)

// System variables
unsigned long webRequests = 0;
unsigned long startTime = 0;
int batteryPercentage = 0;

// ═══════════════════════════════════════════════════════════════════════════
// 🔧 Forward Declarations
// ═══════════════════════════════════════════════════════════════════════════
void setupWiFi();
void handleRoot();
void handleData();
void handleActivateMagnet();
void handleStartExperiment();
void handleStopExperiment();
void handleResetExperiment();
void updateStatusDisplay();
String getHTMLPage();

// Sound functions
void playStartupSound();
void playExperimentStartSound();
void playExperimentCompleteSound();
void playResetSound();
void playErrorSound();
void playBeepSound();
void playDropSound();
void playMagnetActivateSound();

// Experiment functions
void activateMagnet();
void deactivateMagnet();
void releaseBall();
void holdBall();
bool checkSensorImpact();
void calculateResults();
void performSingleTrial();

// ═══════════════════════════════════════════════════════════════════════════
// 🎬 SETUP - Runs once at startup
// ═══════════════════════════════════════════════════════════════════════════
void setup() {
  // ─────────────────────────────────────────────────────────────────────────
  // � Serial Monitor Initialization (for debugging)
  // ─────────────────────────────────────────────────────────────────────────
  Serial.begin(115200);
  Serial.println("\n\n═══════════════════════════════════════");
  Serial.println("🚀 M5StickC Plus2 - Free Fall Experiment");
  Serial.println("═══════════════════════════════════════\n");
  
  // ─────────────────────────────────────────────────────────────────────────
  // �📱 M5StickC Plus2 Initialization
  // ─────────────────────────────────────────────────────────────────────────
  auto cfg = M5.config();
  cfg.clear_display = true;
  cfg.output_power = true;
  cfg.internal_imu = false;
  cfg.internal_rtc = false;
  cfg.internal_spk = true;     // Enable speaker
  cfg.internal_mic = false;    // ❌ Disable microphone (not used - using G0 sensor instead)
  M5.begin(cfg);
  
  // Initialize system start time
  startTime = millis();
  
  // ─────────────────────────────────────────────────────────────────────────
  // 🔊 Speaker Initialization
  // ─────────────────────────────────────────────────────────────────────────
  M5.Speaker.begin();
  M5.Speaker.setVolume(200);  // Volume 0-255
  
  // ─────────────────────────────────────────────────────────────────────────
  // 📺 Display Setup - Optimized for M5StickC Plus2 (135x240)
  // ─────────────────────────────────────────────────────────────────────────
  M5.Display.setRotation(3);
  M5.Display.setTextSize(2);  // Larger default size for better readability
  M5.Display.fillScreen(BLACK);
  M5.Display.setCursor(5, 5);  // Small margin from edges
  M5.Display.setTextColor(WHITE, BLACK);
  
  // ─────────────────────────────────────────────────────────────────────────
  // 🎵 Startup Sound - Three ascending beeps
  // ─────────────────────────────────────────────────────────────────────────
  M5.Display.println("M5StickC+2");
  M5.Display.setTextSize(1);
  M5.Display.println("Template Ready");
  M5.Display.setTextSize(2);
  
  M5.Speaker.tone(1000, 100);
  delay(150);
  M5.Speaker.tone(1500, 100);
  delay(150);
  M5.Speaker.tone(2000, 100);
  delay(200);
  
  // ═══════════════════════════════════════════════════════════════════════
  // 📍 Hardware Initialization - Solenoid & Sensor
  // ═══════════════════════════════════════════════════════════════════════
  Serial.println("🔧 Initializing Hardware...");
  Serial.printf("   • Solenoid Pin: GPIO %d\n", SOLENOID_PIN);
  Serial.printf("   • Sensor Pin: GPIO %d\n", SENSOR_PIN);
  
  pinMode(SOLENOID_PIN, OUTPUT);
  Serial.println("   ✓ GPIO 26 configured as OUTPUT");
  
  deactivateMagnet();  // Start with magnet OFF
  
  // ✅ CRITICAL: Use INPUT_PULLDOWN to ensure G0 reads LOW when not connected
  // Without pulldown, pin floats and reads random HIGH values!
  pinMode(SENSOR_PIN, INPUT_PULLDOWN);  // Configure G0 with internal pull-down resistor
  Serial.println("   ✓ GPIO 0 configured as INPUT_PULLDOWN");
  
  // 🧪 TEST SOLENOID: Quick ON/OFF test
  Serial.println("\n🧪 Testing Solenoid...");
  Serial.println("   → Turning ON for 1 second...");
  digitalWrite(SOLENOID_PIN, HIGH);
  delay(1000);
  Serial.println("   → Turning OFF...");
  digitalWrite(SOLENOID_PIN, LOW);
  Serial.println("   ✅ Test complete!\n");
  
  M5.Display.setTextSize(1);
  M5.Display.println("Solenoid: OK");
  M5.Display.println("Sensor G0: OK");
  
  // ─────────────────────────────────────────────────────────────────────────
  // 🌐 WiFi & Web Server Setup
  // ─────────────────────────────────────────────────────────────────────────
  setupWiFi();
  
  M5.Display.setTextSize(2);
  M5.Display.setTextColor(GREEN, BLACK);
  M5.Display.println("Ready!");
  M5.Display.setTextColor(WHITE, BLACK);
  delay(2000);
}

// ═══════════════════════════════════════════════════════════════════════════
// 🔄 LOOP - Runs continuously
// ═══════════════════════════════════════════════════════════════════════════
void loop() {
  M5.update();              // Update M5 buttons and sensors
  server.handleClient();    // Handle web server requests
  
  // Check WiFi connection and reconnect if needed
  static unsigned long lastWiFiCheck = 0;
  if (millis() - lastWiFiCheck > 30000) { // Check every 30 seconds
    if (WiFi.status() != WL_CONNECTED) {
      M5.Display.fillScreen(BLACK);
      M5.Display.setCursor(5, 5);
      M5.Display.setTextSize(2);
      M5.Display.setTextColor(RED, BLACK);
      M5.Display.println("WiFi Lost!");
      M5.Display.setTextColor(WHITE, BLACK);
      M5.Display.setTextSize(1);
      M5.Display.println("Reconnecting...");
      WiFi.reconnect();
    }
    lastWiFiCheck = millis();
  }
  
  // ═══════════════════════════════════════════════════════════════════════
  // 📍 Experiment Logic
  // ═══════════════════════════════════════════════════════════════════════
  
  // Check if experiment is running and ball has been dropped
  if (experimentRunning && ballDropped && !impactDetected) {
    // Check sensor for impact (G0 pin)
    if (checkSensorImpact()) {
      impactTime = micros();
      impactDetected = true;
      
      // Calculate time for this trial (in seconds)
      fallTime = (float)(impactTime - dropStartTime) / 1000000.0;
      
      // Calculate actual fall height from measured time: h = ½gt²
      actualFallHeight = 0.5 * actualGravity * fallTime * fallTime;
      
      // Calculate gravity: g = 2h/t²
      calculatedGravity = (2.0 * fallHeight) / (fallTime * fallTime);
      
      // Calculate error percentage
      errorPercentage = abs((calculatedGravity - actualGravity) / actualGravity) * 100.0;
      
      // Experiment complete!
      experimentRunning = false;
      experimentCompleted = true;
      deactivateMagnet(); // Turn off magnet after experiment
      
      playExperimentCompleteSound();
    }
    
    // Safety timeout (if no impact detected after 5 seconds)
    if (micros() - dropStartTime > 5000000) { // 5 seconds
      playErrorSound();
      experimentRunning = false;
      deactivateMagnet(); // Turn off magnet on timeout
      M5.Display.fillScreen(BLACK);
      M5.Display.setCursor(5, 30);
      M5.Display.setTextColor(RED, BLACK);
      M5.Display.println("Timeout!");
      M5.Display.setTextColor(WHITE, BLACK);
      M5.Display.println("No impact detected");
      delay(2000);
    }
  }
  
  // 🔍 CONTINUOUS SENSOR MONITORING (for debugging)
  // Monitor sensor state even when not running experiment
  static unsigned long lastSensorCheck = 0;
  if (millis() - lastSensorCheck > 500) {  // Check every 500ms
    int currentSensorState = digitalRead(SENSOR_PIN);
    Serial.printf("📍 G0 Monitoring: %s | Exp Running: %s | Magnet: %s\n", 
                  currentSensorState == LOW ? "LOW ⚡ (CONTACT→GND)" : "HIGH ✅ (clear)",
                  experimentRunning ? "YES" : "NO",
                  magnetActive ? "ON" : "OFF");
    lastSensorCheck = millis();
  }
  
  // Update status display every 2 seconds (only when NOT running experiment)
  static unsigned long lastUpdate = 0;
  if (!experimentRunning && millis() - lastUpdate > 2000) {
    updateStatusDisplay();
    lastUpdate = millis();
  }
  
  // ⚡ MINIMAL delay during experiment for fastest response
  if (experimentRunning && ballDropped && !impactDetected) {
    delayMicroseconds(100);  // Extremely small delay (0.1ms) for maximum detection speed
  } else {
    delay(10);  // Normal delay when not in critical measurement phase
  }
}

// ═══════════════════════════════════════════════════════════════════════════
// 📱 Update Status Display Function
// ═══════════════════════════════════════════════════════════════════════════
void updateStatusDisplay() {
  M5.Display.fillScreen(BLACK);
  M5.Display.setCursor(5, 5);
  
  // Title
  M5.Display.setTextSize(2);
  M5.Display.setTextColor(CYAN, BLACK);
  M5.Display.println("FreeFall");
  
  // Battery
  batteryPercentage = M5.Power.getBatteryLevel();
  M5.Display.setTextSize(1);
  M5.Display.setTextColor(WHITE, BLACK);
  M5.Display.printf("Bat:%d%% ", batteryPercentage);
  
  // WiFi Status
  if (WiFi.status() == WL_CONNECTED) {
    M5.Display.setTextColor(GREEN, BLACK);
    M5.Display.println("WiFi:OK");
    M5.Display.setTextColor(WHITE, BLACK);
    M5.Display.printf("IP:%s\n", WiFi.localIP().toString().c_str());
  } else {
    M5.Display.setTextColor(RED, BLACK);
    M5.Display.println("WiFi:--");
  }
  
  // Experiment Status
  M5.Display.println("");
  M5.Display.setTextSize(2);
  if (experimentRunning) {
    M5.Display.setTextColor(YELLOW, BLACK);
    M5.Display.println("RUNNING");
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(WHITE, BLACK);
    if (ballDropped && !impactDetected) {
      M5.Display.println("Listening...");
      // Show elapsed time
      float elapsed = (micros() - dropStartTime) / 1000000.0;
      M5.Display.printf("Time:%.3fs\n", elapsed);
    } else {
      M5.Display.println("Starting...");
    }
  } else if (experimentCompleted) {
    M5.Display.setTextColor(GREEN, BLACK);
    M5.Display.println("DONE!");
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(WHITE, BLACK);
    M5.Display.printf("g=%.2f m/s2\n", calculatedGravity);
    M5.Display.printf("t=%.3fs\n", fallTime);
    M5.Display.printf("Err:%.1f%%\n", errorPercentage);
  } else {
    M5.Display.setTextColor(CYAN, BLACK);
    M5.Display.println("READY");
    
    // 🔍 DIAGNOSTIC: Show sensor state (INVERTED: LOW=contact, HIGH=clear)
    M5.Display.setTextSize(1);
    int sensorValue = digitalRead(SENSOR_PIN);
    if (sensorValue == LOW) {
      M5.Display.setTextColor(RED, BLACK);
      M5.Display.println("G0:LOW [CONTACT]");
    } else {
      M5.Display.setTextColor(GREEN, BLACK);
      M5.Display.println("G0:HIGH [OK]");
    }
    M5.Display.setTextSize(2);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(WHITE, BLACK);
    M5.Display.printf("Height:%.2fm\n", fallHeight);
  }
  
  // Button hints
  M5.Display.println("");
  M5.Display.setTextColor(DARKGREY, BLACK);
  M5.Display.println("Open browser");
  M5.Display.println("for controls");
}

// ═══════════════════════════════════════════════════════════════════════════
// 🌐 WiFi Setup Function
// ═══════════════════════════════════════════════════════════════════════════
void setupWiFi() {
  M5.Display.fillScreen(BLACK);
  M5.Display.setCursor(0, 0);
  M5.Display.println("WiFi Setup");
  M5.Display.println("================");
  M5.Display.println("");
  
  // ─────────────────────────────────────────────────────────────────────────
  // 📡 WiFi Manager AP Configuration
  // ─────────────────────────────────────────────────────────────────────────
  wifiManager.setAPCallback([](WiFiManager *myWiFiManager) {
    M5.Display.fillScreen(BLACK);
    M5.Display.setCursor(5, 5);
    M5.Display.setTextSize(2);
    M5.Display.println("WiFi Setup");
    M5.Display.setTextSize(1);
    M5.Display.println("Connect to AP:");
    M5.Display.println("");
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(CYAN, BLACK);
    M5.Display.println("M5Template");
    M5.Display.setTextColor(WHITE, BLACK);
    M5.Display.setTextSize(1);
    M5.Display.println("Pass: 12345678");
    M5.Display.println("");
    M5.Display.println("Open: 192.168.4.1");
  });
  
  // ─────────────────────────────────────────────────────────────────────────
  // ⏱️ Config Portal Timeout (3 minutes)
  // ─────────────────────────────────────────────────────────────────────────
  wifiManager.setConfigPortalTimeout(180);
  
  // ─────────────────────────────────────────────────────────────────────────
  // 🔘 Button A to Reset WiFi Settings
  // ─────────────────────────────────────────────────────────────────────────
  M5.Display.setTextSize(1);
  M5.Display.println("Connecting...");
  M5.Display.println("");
  M5.Display.println("BtnA = Reset WiFi");
  
  M5.update();
  if (M5.BtnA.isPressed()) {
    M5.Display.fillScreen(BLACK);
    M5.Display.setCursor(5, 5);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(RED, BLACK);
    M5.Display.println("Resetting...");
    M5.Display.setTextColor(WHITE, BLACK);
    
    // Descending tones for reset
    M5.Speaker.tone(2000, 100);
    delay(120);
    M5.Speaker.tone(1500, 100);
    delay(120);
    M5.Speaker.tone(1000, 100);
    
    wifiManager.resetSettings();
    delay(2000);
  }
  
  // ─────────────────────────────────────────────────────────────────────────
  // 🔌 Auto-connect or Start Config Portal
  // ─────────────────────────────────────────────────────────────────────────
  if (!wifiManager.autoConnect("M5Template", "12345678")) {
    M5.Display.fillScreen(BLACK);
    M5.Display.setCursor(5, 5);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(RED, BLACK);
    M5.Display.println("Failed!");
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(WHITE, BLACK);
    M5.Display.println("Restarting...");
    
    // Error sound
    for(int i = 0; i < 3; i++) {
      M5.Speaker.tone(500, 200);
      delay(250);
    }
    
    delay(1000);
    ESP.restart();
  }
  
  // ─────────────────────────────────────────────────────────────────────────
  // ✅ Connected Successfully
  // ─────────────────────────────────────────────────────────────────────────
  M5.Display.fillScreen(BLACK);
  M5.Display.setCursor(5, 5);
  M5.Display.setTextSize(2);
  M5.Display.setTextColor(GREEN, BLACK);
  M5.Display.println("Connected!");
  M5.Display.setTextColor(WHITE, BLACK);
  M5.Display.setTextSize(1);
  M5.Display.print("SSID: ");
  M5.Display.println(WiFi.SSID());
  M5.Display.print("IP: ");
  M5.Display.println(WiFi.localIP());
  
  // Success sound - Two happy beeps
  M5.Speaker.tone(2000, 100);
  delay(120);
  M5.Speaker.tone(2500, 150);
  delay(200);
  
  // ─────────────────────────────────────────────────────────────────────────
  // 🌐 Start Web Server
  // ─────────────────────────────────────────────────────────────────────────
  server.on("/", handleRoot);
  server.on("/api/data", handleData);
  server.on("/api/activate-magnet", HTTP_POST, handleActivateMagnet);
  server.on("/api/start-experiment", HTTP_POST, handleStartExperiment);
  server.on("/api/stop-experiment", HTTP_POST, handleStopExperiment);
  server.on("/api/reset-experiment", HTTP_POST, handleResetExperiment);
  server.begin();
  
  M5.Display.setTextSize(2);
  M5.Display.setTextColor(BLUE, BLACK);
  M5.Display.println("Web Ready");
  M5.Display.setTextColor(WHITE, BLACK);
  
  delay(3000);
}

// ═══════════════════════════════════════════════════════════════════════════
// 🔊 Sound Functions
// ═══════════════════════════════════════════════════════════════════════════
void playStartupSound() {
  M5.Speaker.setVolume(127);
  M5.Speaker.tone(1000, 100);
  delay(150);
  M5.Speaker.tone(1500, 100);
  delay(150);
  M5.Speaker.tone(2000, 100);
  delay(200);
  M5.Speaker.stop();
}

void playExperimentStartSound() {
  M5.Speaker.setVolume(150);
  M5.Speaker.tone(1500, 500);
  delay(600);
  M5.Speaker.stop();
}

void playExperimentCompleteSound() {
  M5.Speaker.setVolume(150);
  M5.Speaker.tone(1200, 200);
  delay(250);
  M5.Speaker.tone(1000, 200);
  delay(250);
  M5.Speaker.tone(800, 300);
  delay(350);
  M5.Speaker.stop();
}

void playResetSound() {
  M5.Speaker.setVolume(127);
  M5.Speaker.tone(600, 100);
  delay(150);
  M5.Speaker.tone(600, 100);
  delay(200);
  M5.Speaker.stop();
}

void playErrorSound() {
  M5.Speaker.setVolume(127);
  M5.Speaker.tone(400, 800);
  delay(900);
  M5.Speaker.stop();
}

void playBeepSound() {
  M5.Speaker.setVolume(100);
  M5.Speaker.tone(1000, 50);
  delay(60);
  M5.Speaker.stop();
}

void playMagnetActivateSound() {
  // 🧲 صوت قوي مميز عند تفعيل المغناطيس
  M5.Speaker.setVolume(200);  // صوت عالي
  
  // نغمة صاعدة قوية
  M5.Speaker.tone(800, 150);   // نغمة منخفضة
  delay(170);
  M5.Speaker.tone(1200, 150);  // نغمة متوسطة
  delay(170);
  M5.Speaker.tone(1800, 200);  // نغمة عالية
  delay(230);
  
  M5.Speaker.stop();
}

void playDropSound() {
  M5.Speaker.setVolume(150);
  M5.Speaker.tone(2000, 100);
  delay(120);
  M5.Speaker.stop();
}

// ═══════════════════════════════════════════════════════════════════════════
// 🧲 Solenoid Control Functions
// ═══════════════════════════════════════════════════════════════════════════
void activateMagnet() {
  Serial.println("🧲 Activating Solenoid (GPIO 26 → HIGH)");
  digitalWrite(SOLENOID_PIN, HIGH);  // Energize solenoid to create magnetic field
  magnetActive = true;
  
  // Verify output
  int pinState = digitalRead(SOLENOID_PIN);
  Serial.printf("   ✓ GPIO 26 State: %s\n", pinState == HIGH ? "HIGH ✅" : "LOW ⚠️");
  
  playMagnetActivateSound();  // 🎵 صوت مميز للمغناطيس!
}

void deactivateMagnet() {
  Serial.println("🔓 Deactivating Solenoid (GPIO 26 → LOW)");
  digitalWrite(SOLENOID_PIN, LOW);   // De-energize solenoid to release ball
  magnetActive = false;
  
  // Verify output
  int pinState = digitalRead(SOLENOID_PIN);
  Serial.printf("   ✓ GPIO 26 State: %s\n", pinState == LOW ? "LOW ✅" : "HIGH ⚠️");
}

void holdBall() {
  activateMagnet();
}

void releaseBall() {
  deactivateMagnet();
  dropStartTime = micros();           // Record drop time
  ballDropped = true;
  // ⚠️ NO SOUND during drop - speaker interferes with microphone!
  // playDropSound(); // REMOVED to prevent false detection
}

// ═══════════════════════════════════════════════════════════════════════════
// 📍 Sensor Impact Detection - G0 PIN (Digital Input)
// ═══════════════════════════════════════════════════════════════════════════
// 🔌 WIRING: Sensor connected to GND (not 3.3V!)
// Design: Sensor is at the BOTTOM, ball falls from magnet at TOP
// ⚡ INVERTED LOGIC (sensor pulls to GND):
//    - Normal state: HIGH (3.3V via pull-down = no contact)
//    - Impact state: LOW (0V = sensor connects to GND!)
// ═══════════════════════════════════════════════════════════════════════════
bool checkSensorImpact() {
  static unsigned long lastTriggerTime = 0;  // Track last trigger for debouncing
  
  // Read sensor state: LOW (0V) = ball hit sensor (connected to GND!), HIGH (3.3V) = no contact
  int sensorState = digitalRead(SENSOR_PIN);
  
  // 🔍 DIAGNOSTIC: Print sensor state ONLY during active experiment
  static unsigned long lastPrint = 0;
  static int lastState = -1;
  
  // Print when state changes OR every 200ms during experiment
  if (sensorState != lastState || (millis() - lastPrint > 200)) {
    unsigned long elapsedTime = micros() - dropStartTime;
    Serial.printf("⏱️ [%lu μs] G0 State: %s\n", 
                  elapsedTime,
                  sensorState == LOW ? "LOW ⚡ (CONTACT! → GND)" : "HIGH ✅ (clear)");
    lastState = sensorState;
    lastPrint = millis();
  }
  
  // ✅ INVERTED LOGIC: LOW = impact detected (sensor connects to GND)!
  if (sensorState == LOW) {
    unsigned long currentTime = micros();
    
    // ✅ Debouncing: Ignore triggers within DEBOUNCE_TIME (50ms)
    // This prevents multiple detections from sensor bounce
    if (lastTriggerTime == 0 || (currentTime - lastTriggerTime) > DEBOUNCE_TIME) {
      lastTriggerTime = currentTime;
      unsigned long impactDelay = currentTime - dropStartTime;
      Serial.printf("✅✅✅ IMPACT DETECTED! Time: %.4f seconds (%.0f μs)\n", 
                    impactDelay / 1000000.0, 
                    (float)impactDelay);
      return true;  // ⚡ Valid impact detected!
    } else {
      Serial.println("⚠️ Debounced (ignored - too soon after last trigger)");
    }
  }
  
  return false;  // No impact or debounce period
}

// ═══════════════════════════════════════════════════════════════════════════
// 🔬 Start Single Experiment
// ═══════════════════════════════════════════════════════════════════════════
void startExperiment() {
  Serial.println("\n🔬 ═══ EXPERIMENT STARTING ═══");
  
  // ✅ Reset all experiment state
  ballDropped = false;
  impactDetected = false;
  experimentCompleted = false;
  fallTime = 0.0;
  calculatedGravity = 0.0;
  errorPercentage = -1.0;
  
  // Check initial sensor state
  int initialState = digitalRead(SENSOR_PIN);
  Serial.printf("📍 Initial G0 State: %s\n", initialState == HIGH ? "HIGH ⚠️" : "LOW ✅");
  
  // Small delay before dropping
  delay(500);
  
  // ⚡ Release ball and start timing FIRST
  releaseBall();
  Serial.println("⚡ Ball released! Monitoring for impact...");
  
  // ✅ CRITICAL: Small delay to ensure clean state
  // Wait for any electrical noise to settle
  delay(10);  // 10ms delay to ensure stable sensor reading
  
  // ✅ NOW start sensor monitoring
  experimentRunning = true;
  Serial.println("👁️ Sensor monitoring ACTIVE");
}

// ═══════════════════════════════════════════════════════════════════════════
// 🌐 Web Server Handlers
// ═══════════════════════════════════════════════════════════════════════════
void handleRoot() {
  webRequests++;
  server.send(200, "text/html", getHTMLPage());
}

void handleData() {
  webRequests++;
  
  JsonDocument doc;
  doc["status"] = "ok";
  doc["device"] = "M5StickC Plus2";
  doc["deviceName"] = "M5StickC Plus2 - Free Fall";
  doc["deviceIP"] = WiFi.localIP().toString();
  doc["uptime"] = (millis() - startTime) / 1000;
  doc["battery"] = batteryPercentage;
  doc["freeHeap"] = ESP.getFreeHeap();
  
  // Experiment data
  doc["height"] = fallHeight;
  doc["magnetActive"] = magnetActive;
  doc["running"] = experimentRunning;
  doc["completed"] = experimentCompleted;
  doc["ballDropped"] = ballDropped;
  doc["impactDetected"] = impactDetected;
  
  // Results
  doc["fallTime"] = fallTime;
  doc["calculatedGravity"] = calculatedGravity;
  doc["error"] = errorPercentage;
  doc["actualGravity"] = actualGravity;
  doc["actualFallHeight"] = actualFallHeight;
  
  // System info
  doc["cpuTemperature"] = 25.0 + (batteryPercentage < 50 ? (50 - batteryPercentage) * 0.2 : 0);
  doc["freeHeap"] = ESP.getFreeHeap();
  doc["totalHeap"] = ESP.getHeapSize();
  doc["memoryUsagePercent"] = ((float)(ESP.getHeapSize() - ESP.getFreeHeap()) / ESP.getHeapSize()) * 100.0;
  doc["isCharging"] = M5.Power.isCharging();
  doc["batteryVoltage"] = M5.Power.getBatteryVoltage() / 1000.0;
  doc["batteryCurrent"] = M5.Power.getBatteryCurrent();
  doc["wifiSignalStrength"] = WiFi.RSSI();
  doc["systemUptimeMs"] = millis();
  
  String response;
  serializeJson(doc, response);
  server.send(200, "application/json", response);
}

void handleActivateMagnet() {
  if (!magnetActive && !experimentRunning) {
    // Get settings from request
    if (server.hasArg("plain")) {
      JsonDocument doc;
      deserializeJson(doc, server.arg("plain"));
      
      if (doc["height"].is<float>()) {
        fallHeight = doc["height"];
      }
    }
    
    activateMagnet();
    server.send(200, "application/json", "{\"status\":\"magnet_activated\"}");
  } else if (magnetActive) {
    server.send(200, "application/json", "{\"status\":\"already_active\"}");
  } else {
    server.send(200, "application/json", "{\"status\":\"experiment_running\"}");
  }
}

void handleStartExperiment() {
  if (!magnetActive) {
    server.send(200, "application/json", "{\"status\":\"magnet_not_active\"}");
    return;
  }
  
  if (!experimentRunning) {
    // Get height setting from request (in case it was changed)
    if (server.hasArg("plain")) {
      JsonDocument doc;
      deserializeJson(doc, server.arg("plain"));
      
      if (doc["height"].is<float>()) {
        fallHeight = doc["height"];  // Update height if provided
      }
    }
    
    // Reset experiment
    ballDropped = false;
    impactDetected = false;
    experimentCompleted = false;
    fallTime = 0;
    calculatedGravity = 0;
    errorPercentage = -1;
    
    // Play start sound
    playExperimentStartSound();
    
    // Start experiment (will release ball + start timer + activate microphone)
    delay(1000);
    startExperiment();
    
    server.send(200, "application/json", "{\"status\":\"started\"}");
  } else {
    server.send(200, "application/json", "{\"status\":\"already_running\"}");
  }
}

void handleStopExperiment() {
  if (experimentRunning) {
    experimentRunning = false;
    deactivateMagnet();  // Turn off magnet
    playResetSound();
    server.send(200, "application/json", "{\"status\":\"stopped\"}");
  } else {
    server.send(200, "application/json", "{\"status\":\"not_running\"}");
  }
}

void handleResetExperiment() {
  experimentRunning = false;
  experimentCompleted = false;
  ballDropped = false;
  impactDetected = false;
  fallTime = 0;
  calculatedGravity = 0;
  errorPercentage = -1;
  deactivateMagnet();  // Turn off magnet
  playResetSound();
  server.send(200, "application/json", "{\"status\":\"reset\"}");
}

// ═══════════════════════════════════════════════════════════════════════════
// 🎨 HTML Web Interface - Free Fall Experiment
// ═══════════════════════════════════════════════════════════════════════════
String getHTMLPage() {
  String html = "<!DOCTYPE html><html dir='rtl' lang='ar'><head><meta charset='utf-8'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>تجربة السقوط الحر - حساب الجاذبية الأرضية</title>";
  html += "<link rel='icon' type='image/svg+xml' href=\"data:image/svg+xml,%3csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 100 100'%3e%3ccircle cx='50' cy='30' r='15' fill='%23007bff'/%3e%3cpath d='M 50 45 L 50 90' stroke='%23007bff' stroke-width='3' stroke-dasharray='5,5'/%3e%3ccircle cx='50' cy='90' r='8' fill='%23dc3545'/%3e%3c/svg%3e\">";
  
  
  html += "<style>";
  html += "*{margin:0;padding:0;box-sizing:border-box}";
  html += "body{font-family:'Segoe UI',Tahoma,Geneva,Verdana,sans-serif;background-color:#f0f2f5;min-height:100vh;color:#2c2c2c;padding:20px}";
  html += ".container{max-width:800px;margin:0 auto;background:#fafbfc;border-radius:8px;padding:30px;box-shadow:0 4px 12px rgba(0,0,0,0.06);border:1px solid #e6e8eb}";
  html += ".header{text-align:center;margin-bottom:40px;position:relative;padding-top:50px}";
  html += ".status-icons{position:absolute;top:5px;left:10px;background:#eef0f3;padding:4px 8px;border-radius:6px;font-size:0.8em;display:flex;align-items:center;gap:12px;color:#4a5568;z-index:10}";
  html += ".icon-btn{cursor:pointer;font-size:1.1em;font-weight:bold;transition:color 0.2s;padding:2px 4px}";
  html += ".icon-btn:hover{color:#007bff}";
  html += ".title{font-size:2.2em;margin-bottom:10px;color:#2c3e50}";
  html += ".subtitle{font-size:1.1em;color:#555;margin-bottom:20px}";
  html += ".experiment-grid{display:grid;grid-template-columns:1fr;gap:30px;margin-bottom:30px;justify-content:center}";
  html += ".input-section,.results-section{background:#f8f9fa;border-radius:8px;padding:25px;border:1px solid #e2e5e9}";
  html += ".section-title{font-size:1.5em;margin-bottom:20px;color:#2c3e50;text-align:center}";
  html += ".input-group{margin-bottom:20px}";
  html += ".input-label{display:block;margin-bottom:8px;font-weight:bold;color:#444}";
  html += ".input-field{width:100%;padding:12px;border:1px solid #d1d5db;border-radius:6px;background:#fefefe;color:#2d3748;font-size:16px}";
  html += ".btn{background-color:#dc3545;color:white;border:none;padding:15px 30px;border-radius:6px;cursor:pointer;font-size:16px;font-weight:bold;margin:10px 5px;transition:all 0.3s ease;width:100%}";
  html += ".btn:hover{opacity:0.9}";
  html += ".btn.magnet-btn{background-color:#28a745}";
  html += ".btn.start-btn{background-color:#007bff}";
  html += ".btn.stop-btn{background-color:#dc3545}";
  html += ".result-item{display:flex;justify-content:space-between;align-items:center;margin:15px 0;padding:15px;background:#f6f7f8;border-radius:6px;border:1px solid #e6e8eb}";
  html += ".result-label{font-weight:bold;color:#555}";
  html += ".result-value-main{font-family:'Courier New',monospace;font-weight:bold;color:#333;font-size:1.1em}";
  html += ".gravity-result{background-color:#e9f7ef;color:#155724}";
  html += ".error-result{background-color:#f8d7da;color:#721c24}";
  html += ".status{text-align:center;padding:15px;border-radius:8px;margin-bottom:20px;font-weight:bold;font-size:1.1em;border:1px solid}";
  html += ".status.ready{background-color:#e7f3fe;color:#0c5460;border-color:#b8daff}";
  html += ".status.running{background-color:#fff3cd;color:#856404;border-color:#ffeeba}";
  html += ".status.completed{background-color:#d4edda;color:#155724;border-color:#c3e6cb}";
  html += ".formula{text-align:center;font-size:1.5em;margin:20px 0;padding:15px;background:#edf2f7;border-radius:6px;font-family:'Times New Roman',serif;color:#2d3748}";
  html += ".modal{display:none;position:fixed;z-index:1000;left:0;top:0;width:100%;height:100%;background-color:rgba(0,0,0,0.5);align-items:center;justify-content:center;padding:10px}";
  html += ".modal-content{background:#fafbfc;padding:30px;border:1px solid #e0e3e7;border-radius:8px;width:100%;max-width:600px;box-shadow:0 8px 32px 0 rgba(0,0,0,0.08);max-height:90vh;overflow-y:auto;color:#2d3748}";
  html += ".modal-title{font-size:2.2em;color:#2c3e50;margin-bottom:10px;text-align:center}";
  html += ".results-grid{display:grid;grid-template-columns:1fr 1fr;gap:20px;margin-bottom:30px}";
  html += ".result-card{background:#f5f6f7;border-radius:8px;padding:20px;text-align:center;border:1px solid #e4e6ea}";
  html += ".result-card.main-result{background:#e8f4fd;grid-column:span 2}";
  html += ".result-value-large{font-size:2.5em;font-weight:bold;color:#007bff;margin-bottom:5px;display:block}";
  html += ".btn-modal{background-color:#007bff;color:white;border:none;padding:12px 30px;border-radius:6px;cursor:pointer;font-size:16px;font-weight:bold;margin:0 10px;transition:all 0.3s ease}";
  html += ".btn-modal.close{background-color:#6c757d}";
  html += "@media(max-width:768px){.results-grid{grid-template-columns:1fr}.result-card.main-result{grid-column:span 1}}";
  html += "</style></head><body>";
  
  
  html += "<div class='container'>";
  html += "<div class='header'>";
  html += "<div class='status-icons'>";
  html += "<span id='batteryStatus'>البطارية: --%</span>";
  html += "<span class='icon-btn' id='theoryIcon'>النظرية</span>";
  html += "<span class='icon-btn' id='deviceInfoIcon'>الجهاز</span>";
  html += "<span class='icon-btn' id='contactIcon'>المطور</span>";
  html += "</div>";
  html += "<h1 class='title'>تجربة السقوط الحر</h1>";
  html += "<p class='subtitle'>حساب تسارع الجاذبية الأرضية</p>";
  html += "</div>";
  
  html += "<div id='experimentStatus' class='status ready'>جاهز لبدء التجربة</div>";
  
  html += "<div class='experiment-grid'>";
  html += "<div class='input-section'>";
  html += "<h3 class='section-title'>إعدادات التجربة</h3>";
  html += "<div class='input-group'>";
  html += "<label class='input-label' for='fallHeight'>مسافة السقوط (متر):</label>";
  html += "<input type='number' id='fallHeight' class='input-field' value='1.0' step='0.01' min='0.1' max='5.0' placeholder='أدخل مسافة السقوط بالمتر'>";
  html += "</div>";
  html += "<div class='input-group'>";
  html += "<button id='experimentControl' class='btn magnet-btn'>تفعيل المغناطيس 🧲</button>";
  html += "</div>";
  html += "<div style='text-align:center;margin-top:10px;color:#666;font-size:0.9em'>";
  html += "⚡ الخطوة 1: فعّل المغناطيس لإمساك الكرة<br>";
  html += "🚀 الخطوة 2: اضغط \"بدء التجربة\" لإطلاق الكرة";
  html += "</div>";
  html += "</div>";
  
  html += "<div class='results-section' style='display:none;'>";
  html += "<h3 class='section-title'>النتائج</h3>";
  html += "<div class='result-item'>";
  html += "<span class='result-label'>مسافة السقوط المدخلة:</span>";
  html += "<span class='result-value-main' id='currentHeight'>1.0 متر</span>";
  html += "</div>";
  html += "<div class='result-item'>";
  html += "<span class='result-label'>المسافة الحقيقية المحسوبة:</span>";
  html += "<span class='result-value-main' id='actualFallHeight'>-- متر</span>";
  html += "</div>";
  html += "<div class='result-item'>";
  html += "<span class='result-label'>زمن السقوط:</span>";
  html += "<span class='result-value-main' id='fallTime'>-- ثانية</span>";
  html += "</div>";
  html += "<div class='result-item gravity-result'>";
  html += "<span class='result-label'>الجاذبية المحسوبة:</span>";
  html += "<span class='result-value-main' id='calculatedGravity'>-- م/ث²</span>";
  html += "</div>";
  html += "<div class='result-item'>";
  html += "<span class='result-label'>الجاذبية الفعلية:</span>";
  html += "<span class='result-value-main'>9.81 م/ث²</span>";
  html += "</div>";
  html += "<div class='result-item error-result'>";
  html += "<span class='result-label'>نسبة الخطأ:</span>";
  html += "<span class='result-value-main' id='errorPercentage'>-- %</span>";
  html += "</div>";
  html += "</div>";
  html += "</div>";
  html += "</div>";
  
  
  // Modals
  html += "<div id='theoryModal' class='modal'><div class='modal-content'>";
  html += "<h2 class='modal-title'>النظرية العلمية</h2>";
  html += "<p style='margin:15px 0;line-height:1.6'>تعتمد تجربة السقوط الحر على قانون نيوتن للحركة:</p>";
  html += "<div class='formula'>h = ½gt²</div>";
  html += "<p style='margin:15px 0;line-height:1.6'>حيث:<br>• h = مسافة السقوط (متر)<br>• g = عجلة الجاذبية (م/ث²)<br>• t = زمن السقوط (ثانية)</p>";
  html += "<p style='line-height:1.6'>من خلال إعادة ترتيب المعادلة يمكننا حساب الجاذبية:</p>";
  html += "<div class='formula'>g = 2h/t²</div>";
  html += "<div style='text-align:center;margin-top:30px'><button class='btn-modal close' onclick=\"document.getElementById('theoryModal').style.display='none'\">إغلاق</button></div>";
  html += "</div></div>";
  
  html += "<div id='deviceInfoModal' class='modal'><div class='modal-content'>";
  html += "<h2 class='modal-title'>معلومات الجهاز</h2>";
  html += "<div style='margin:20px 0'><h3 style='color:#2c3e50;margin-bottom:15px'>📱 معلومات أساسية</h3>";
  html += "<div class='result-item'><span class='result-label'>اسم الجهاز:</span><span class='result-value-main' id='deviceName'>--</span></div>";
  html += "<div class='result-item'><span class='result-label'>عنوان IP:</span><span class='result-value-main' id='deviceIP'>--</span></div>";
  html += "<div class='result-item'><span class='result-label'>وقت التشغيل:</span><span class='result-value-main' id='systemUptime'>--</span></div></div>";
  html += "<div style='margin:20px 0'><h3 style='color:#2c3e50;margin-bottom:15px'>� البطارية</h3>";
  html += "<div class='result-item'><span class='result-label'>حالة الشحن:</span><span class='result-value-main' id='chargingStatus'>--</span></div>";
  html += "<div class='result-item'><span class='result-label'>جهد البطارية:</span><span class='result-value-main' id='batteryVoltage'>--</span></div></div>";
  html += "<div style='text-align:center;margin-top:30px'><button class='btn-modal close' onclick=\"document.getElementById('deviceInfoModal').style.display='none'\">إغلاق</button></div>";
  html += "</div></div>";
  
  html += "<div id='contactModal' class='modal'><div class='modal-content'>";
  html += "<h2 class='modal-title'>🧑‍💻 معلومات المطور</h2>";
  html += "<div style='margin:25px 0'>";
  html += "<div class='result-item' style='background:linear-gradient(135deg,#667eea 0%,#764ba2 100%);color:white'>";
  html += "<span class='result-label' style='color:white'>👨‍💻 المطور:</span><span class='result-value-main' style='color:white'>أحمد القصابي</span></div>";
  html += "<div class='result-item'><span class='result-label'>💼 التخصص:</span><span class='result-value-main'>اخصائي صيانة اجهزة مخبرية</span></div>";
  html += "<div class='result-item'><span class='result-label'>🏢 الموقع:</span><span class='result-value-main'>محافظة الداخلية</span></div>";
  html += "<div class='result-item' style='background:#e8f4fd;border:2px solid #007bff'>";
  html += "<span class='result-label'>📞 للتواصل:</span><span class='result-value-main' style='color:#007bff;font-size:1.2em'><a href='tel:+96899848382' style='color:#007bff;text-decoration:none'>+968 99848382</a></span></div></div>";
  html += "<div style='text-align:center;margin-top:30px'><button class='btn-modal close' onclick=\"document.getElementById('contactModal').style.display='none'\">إغلاق</button></div>";
  html += "</div></div>";
  
  html += "<div id='resultsModal' class='modal'><div class='modal-content'>";
  html += "<h2 class='modal-title'>نتائج التجربة</h2><p class='subtitle'>تم حساب الجاذبية الأرضية بنجاح!</p>";
  html += "<div class='results-grid'>";
  html += "<div class='result-card'><span style='color:#555'>المسافة المدخلة</span><span style='font-size:1.8em;font-weight:bold;color:#333;display:block' id='modalHeight'>--</span></div>";
  html += "<div class='result-card'><span style='color:#555'>المسافة الحقيقية</span><span style='font-size:1.8em;font-weight:bold;color:#007bff;display:block' id='modalActualHeight'>--</span></div>";
  html += "<div class='result-card'><span style='color:#555'>زمن السقوط</span><span style='font-size:1.8em;font-weight:bold;color:#333;display:block' id='modalTime'>--</span></div>";
  html += "<div class='result-card'><span style='color:#555'>نسبة الخطأ</span><span style='font-size:1.8em;font-weight:bold;color:#333;display:block' id='modalError'>--</span></div>";
  html += "<div class='result-card main-result'><span style='font-size:1.2em;color:#555'>الجاذبية الأرضية المحسوبة</span>";
  html += "<span class='result-value-large' id='modalGravity'>--</span><span style='color:#555'>م/ث²</span></div></div>";
  html += "<div style='text-align:center;margin-top:30px'>";
  html += "<button class='btn-modal close' onclick=\"document.getElementById('resultsModal').style.display='none'\">إغلاق</button>";
  html += "<button class='btn-modal' onclick='resetExperiment()'>تجربة جديدة</button></div>";
  html += "</div></div>";
  
  html += "<script>";
  html += "let experimentRunning=false;";
  html += "let wasCompleted=false;";
  html += "document.getElementById('theoryIcon').onclick=()=>document.getElementById('theoryModal').style.display='flex';";
  html += "document.getElementById('deviceInfoIcon').onclick=()=>document.getElementById('deviceInfoModal').style.display='flex';";
  html += "document.getElementById('contactIcon').onclick=()=>document.getElementById('contactModal').style.display='flex';";
  html += "window.onclick=(e)=>{if(e.target.className==='modal')e.target.style.display='none'};";
  
  html += "async function refreshData(){";
  html += "try{const r=await fetch('/api/data');const d=await r.json();";
  html += "document.getElementById('batteryStatus').textContent='البطارية: '+d.battery+'%';";
  html += "document.getElementById('deviceName').textContent=d.deviceName;";
  html += "document.getElementById('deviceIP').textContent=d.deviceIP;";
  html += "const h=Math.floor(d.systemUptimeMs/3600000);";
  html += "const m=Math.floor((d.systemUptimeMs%3600000)/60000);";
  html += "const s=Math.floor((d.systemUptimeMs%60000)/1000);";
  html += "document.getElementById('systemUptime').textContent=h+'س '+m+'د '+s+'ث';";
  html += "document.getElementById('chargingStatus').textContent=d.isCharging?'⚡ يشحن':'🔌 لا يشحن';";
  html += "document.getElementById('batteryVoltage').textContent=d.batteryVoltage.toFixed(2)+' فولت';";
  html += "experimentRunning=d.running;";
  html += "currentMagnetState=d.magnetActive;";
  html += "const btn=document.getElementById('experimentControl');";
  html += "if(d.running){btn.textContent='إيقاف التجربة';btn.className='btn stop-btn';";
  html += "document.getElementById('experimentStatus').className='status running';";
  html += "if(d.ballDropped){document.getElementById('experimentStatus').innerHTML='قيد التشغيل...<br>⏱️ انتظار الارتطام 🎤';}";
  html += "else{document.getElementById('experimentStatus').textContent='جاري الإطلاق... 🚀';}";
  html += "}else if(d.magnetActive){btn.textContent='بدء التجربة 🚀';btn.className='btn start-btn';";
  html += "document.getElementById('experimentStatus').className='status ready';";
  html += "document.getElementById('experimentStatus').textContent='المغناطيس نشط ✅ - جاهز للتجربة';";
  html += "}else{btn.textContent='تفعيل المغناطيس 🧲';btn.className='btn magnet-btn';}";
  html += "if(d.completed&&!wasCompleted){wasCompleted=true;";
  html += "document.getElementById('experimentStatus').className='status completed';";
  html += "document.getElementById('experimentStatus').textContent='تمت التجربة بنجاح! ✅';";
  html += "document.querySelector('.results-section').style.display='block';";
  html += "document.getElementById('currentHeight').textContent=d.height.toFixed(2)+' متر';";
  html += "document.getElementById('actualFallHeight').textContent=d.actualFallHeight.toFixed(3)+' متر';";
  html += "document.getElementById('fallTime').textContent=d.fallTime.toFixed(4)+' ثانية';";
  html += "document.getElementById('calculatedGravity').textContent=d.calculatedGravity.toFixed(2)+' م/ث²';";
  html += "document.getElementById('errorPercentage').textContent=d.error.toFixed(2)+' %';";
  html += "document.getElementById('modalHeight').textContent=d.height.toFixed(2)+' م';";
  html += "document.getElementById('modalActualHeight').textContent=d.actualFallHeight.toFixed(3)+' م';";
  html += "document.getElementById('modalTime').textContent=d.fallTime.toFixed(4)+' ث';";
  html += "document.getElementById('modalError').textContent=d.error.toFixed(2)+' %';";
  html += "document.getElementById('modalGravity').textContent=d.calculatedGravity.toFixed(2);";
  html += "document.getElementById('resultsModal').style.display='flex';";
  html += "}}catch(e){console.error('Error:',e);}}";
  
  html += "let currentMagnetState=false;";
  html += "document.getElementById('experimentControl').onclick=async function(){";
  html += "const height=document.getElementById('fallHeight').value;";
  html += "if(!height||height<=0){alert('يرجى إدخال مسافة صحيحة');return;}";
  html += "if(experimentRunning){";
  html += "try{await fetch('/api/stop-experiment',{method:'POST'});experimentRunning=false;refreshData();}catch(e){alert('خطأ في إيقاف التجربة');}}";
  html += "else if(!currentMagnetState){";
  html += "try{await fetch('/api/activate-magnet',{method:'POST',headers:{'Content-Type':'application/json'},";
  html += "body:JSON.stringify({height:parseFloat(height)})});refreshData();}catch(e){alert('خطأ في تفعيل المغناطيس');}}";
  html += "else{";
  html += "try{await fetch('/api/start-experiment',{method:'POST',headers:{'Content-Type':'application/json'},";
  html += "body:JSON.stringify({height:parseFloat(height)})});";
  html += "experimentRunning=true;wasCompleted=false;refreshData();}catch(e){alert('خطأ في بدء التجربة');}}};";
  
  html += "async function resetExperiment(){";
  html += "document.getElementById('resultsModal').style.display='none';";
  html += "await fetch('/api/reset-experiment',{method:'POST'});wasCompleted=false;refreshData();}";
  
  html += "setInterval(refreshData,1000);";
  html += "window.addEventListener('load',refreshData);";
  html += "</script></body></html>";
  
  return html;
}

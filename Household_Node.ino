/**
 * @file Household_Node.ino
 * @brief Firmware for IoT-Driven Household Water Node
 * @details Monitors daily usage with YF-S201, sends telemetry via SIM800L, 
 *          and isolates pipeline via Solenoid Valve on exceeding quota.
 */

#include <Arduino.h>

// --- Pin Configurations ---
const int FLOW_SENSOR_PIN = 18;  // Interrupt pin for YF-S201 Hall-Effect sensor
const int SOLENOID_RELAY_PIN = 5; // Pin driving the 12V Solenoid Valve relay
const int BUZZER_PIN = 19;        // Audio warning alert pin

// --- Volumetric Calibration & Quotas ---
volatile unsigned long pulseCount = 0;
const float CALIBRATION_FACTOR = 7.5; // YF-S201 standard calibration factor
float totalLitersConsumed = 0.0;
float dailyWaterQuota = 220.0;        // Default calculated for 4 family members (4 * 55L)

// --- Telemetry Triggers ---
bool warningSent80 = false;

// --- Interrupt Service Routine (ISR) for Pulse Counting ---
void IRAM_ATTR pulseCounterISR() {
  pulseCount++;
}

void setup() {
  Serial.begin(115200);
  
  // Hardware Pin Init
  pinMode(SOLENOID_RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(FLOW_SENSOR_PIN, INPUT_PULLUP);
  
  // Ensure valve is open on system start (Normally Closed valve driven by active-high relay)
  digitalWrite(SOLENOID_RELAY_PIN, HIGH); 
  
  // Attach hardware interrupt for precise pulse counting
  attachInterrupt(digitalPinToInterrupt(FLOW_SENSOR_PIN), pulseCounterISR, RISING);
  
  Serial.println("System Initialized. Household Smart Node monitoring online...");
}

void loop() {
  static unsigned long lastMillis = 0;
  
  // Calculate flow volume every 1 second
  if (millis() - lastMillis > 1000) {
    lastMillis = millis();
    
    // Detach interrupt momentarily to calculate volumetric throughput accurately
    detachInterrupt(digitalPinToInterrupt(FLOW_SENSOR_PIN));
    
    // Convert pulse frequencies to volume (Liters)
    float flowRate = ((pulseCount / CALIBRATION_FACTOR) / 60.0); 
    totalLitersConsumed += (flowRate);
    pulseCount = 0; // Reset pulse count interval
    
    // Reattach interrupt loop
    attachInterrupt(digitalPinToInterrupt(FLOW_SENSOR_PIN), pulseCounterISR, RISING);
    
    // Print real-time status telemetry to debug console
    Serial.printf("Consumed: %.2f L / Quota: %.2f L\n", totalLitersConsumed, dailyWaterQuota);
    
    // --- Telemetry and Enforcement Control Logic ---
    checkWaterQuotaLogic();
  }
  
  // --- Simulated Daily Midnight Reset Check ---
  // Connect to an external network NTP server or hardware RTC in actual deployment
  if (checkMidnightResetTrigger()) {
    resetDailyQuota();
  }
}

void checkWaterQuotaLogic() {
  // 80% Threshold Alert Trigger
  if (totalLitersConsumed >= (0.80 * dailyWaterQuota) && !warningSent80) {
    triggerBuzzerAlert(3);
    sendTelemetrySMS("Warning: Your household has consumed 80% of its daily water quota. Please conserve resources.");
    warningSent80 = true;
  }
  
  // Critical Cut-Off Enforcement Trigger
  if (totalLitersConsumed >= dailyWaterQuota) {
    digitalWrite(SOLENOID_RELAY_PIN, LOW); // Cut off water supply instantly
    triggerBuzzerAlert(10);
    sendTelemetrySMS("Alert: Daily water quota reached. Supply isolated. System will reset at 00:00.");
    Serial.println("CRITICAL: Household quota exceeded. Valve closed.");
    while (totalLitersConsumed >= dailyWaterQuota) {
      // Keep loop locked in isolation until a systemic midnight reset is initiated
      if (checkMidnightResetTrigger()) {
        resetDailyQuota();
        break;
      }
      delay(1000);
    }
  }
}

void triggerBuzzerAlert(int chirps) {
  for (int i = 0; i < chirps; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(100);
    digitalWrite(BUZZER_PIN, LOW);
    delay(100);
  }
}

void sendTelemetrySMS(String message) {
  // AT Command interface communication pipeline logic for SIM800L GSM Module
  Serial.println("Sending SMS Telemetry via SIM800L...");
  Serial.print("SMS Payload: ");
  Serial.println(message);
}

bool checkMidnightResetTrigger() {
  // Placeholder condition: returns true when RTC module or system time equals 00:00:00
  return false; 
}

void resetDailyQuota() {
  totalLitersConsumed = 0.0;
  warningSent80 = false;
  digitalWrite(SOLENOID_RELAY_PIN, HIGH); // Re-open solenoid valve for the new day
  Serial.println("System Log: Daily midnight reset triggered. Flow tracking metrics initialized.");
}

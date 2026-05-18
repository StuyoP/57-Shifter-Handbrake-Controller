/*
 * 57UYO Sim Racing Handbrake and Sequential Shifter
 * Arduino Pro Micro
 * 
 * Hardware:
 * - Analog Handbrake: Pin A3
 * - Digital Button 1 (Sequential Up): Pin 2
 * - Digital Button 2 (Sequential Down): Pin 3
 * - Digital Button 3: (Null Gear if present) : Pin 4
 */

#include <Joystick.h>

// Feature enable/disable - set to true to enable, false to disable
const bool DEBUG_MODE = false;
const bool ENABLE_HANDBRAKE = true;
const bool ENABLE_BUTTON_1 = true;
const bool ENABLE_BUTTON_2 = true;
const bool ENABLE_BUTTON_3 = true;

// Pin definitions
const int HANDBRAKE_PIN = A3;
const int BUTTON_1_PIN = 3;
const int BUTTON_2_PIN = 2;
const int BUTTON_3_PIN = 4;

// Handbrake calibration values (adjust these based on your sensor)
const int HANDBRAKE_MIN = 186;  // Minimum analog reading, ebale debug mode to read your sensor and adjust
const int HANDBRAKE_MAX = 859;  // Maximum analog reading, ebale debug mode to read your sensor and adjust

// Debug settings
unsigned long lastDebugTime = 0;
const unsigned long DEBUG_INTERVAL = 100; // Print debug info every 100ms

// Debounce settings
const unsigned long DEBOUNCE_DELAY = 5; // milliseconds
unsigned long lastDebounceTime1 = 0;
unsigned long lastDebounceTime2 = 0;
unsigned long lastDebounceTime3 = 0;
bool lastButtonState1 = HIGH;
bool lastButtonState2 = HIGH;
bool lastButtonState3 = HIGH;
bool buttonState1 = HIGH;
bool buttonState2 = HIGH;
bool buttonState3 = HIGH;

// Create Joystick object
// Parameters: JOYSTICK_DEFAULT_REPORT_ID, JOYSTICK_TYPE_JOYSTICK,
// Button Count, Hat Switch Count, 
// X, Y, Z, Rx, Ry, Rz, Rudder, Throttle, Accelerator, Brake, Steering
Joystick_ Joystick(JOYSTICK_DEFAULT_REPORT_ID, JOYSTICK_TYPE_JOYSTICK,
                   3,    // Button count (increased to 3)
                   0,    // Hat switch count
                   false, false, false, // No X, Y, Z axes
                   false, false, false, // No Rx, Ry, Rz
                   false,               // No rudder
                   false,               // No throttle
                   false,               // No accelerator
                   true,                // Brake axis (for handbrake)
                   false);              // No steering

void setup() {
  // Initialize serial communication for debugging
  if (DEBUG_MODE) {
    Serial.begin(115200);
    while (!Serial && millis() < 3000); // Wait up to 3 seconds for serial
    Serial.println("=== Sim Racing Controller Debug ===");
    Serial.println("Handbrake calibration mode active");
    Serial.println("Format: Raw Value | Mapped Value");
    Serial.println("===================================");
  }
  
  // Initialize pins based on feature flags
  if (ENABLE_BUTTON_1) {
    pinMode(BUTTON_1_PIN, INPUT_PULLUP);
  }
  if (ENABLE_BUTTON_2) {
    pinMode(BUTTON_2_PIN, INPUT_PULLUP);
  }
  if (ENABLE_BUTTON_3) {
    pinMode(BUTTON_3_PIN, INPUT_PULLUP);
  }
  if (ENABLE_HANDBRAKE) {
    pinMode(HANDBRAKE_PIN, INPUT);
  }
  
  // Initialize Joystick library
  Joystick.begin();
  
  // Set brake axis range
  Joystick.setBrakeRange(-127, 127);
}

void loop() {
  // Read and process handbrake analog input (if enabled)
  if (ENABLE_HANDBRAKE) {
    int handbrakeRaw = analogRead(HANDBRAKE_PIN);
    
    // Constrain raw value to calibrated range
    int handbrakeConstrained = constrain(handbrakeRaw, HANDBRAKE_MIN, HANDBRAKE_MAX);
    
    // Map from calibrated range (186-859) to full output range (0-1023)
    int handbrakeValue = map(handbrakeConstrained, HANDBRAKE_MIN, HANDBRAKE_MAX, 127, -127);
    
    // Debug output
    if (DEBUG_MODE && (millis() - lastDebugTime) >= DEBUG_INTERVAL) {
      Serial.print("Handbrake - Raw: ");
      Serial.print(handbrakeRaw);
      Serial.print(" | Constrained: ");
      Serial.print(handbrakeConstrained);
      Serial.print(" | Mapped: ");
      Serial.print(handbrakeValue);
      Serial.print(" | Range: ");
      Serial.print(HANDBRAKE_MIN);
      Serial.print("-");
      Serial.println(HANDBRAKE_MAX);
      lastDebugTime = millis();
    }
    
    // Send to joystick brake axis
    Joystick.setBrake(handbrakeValue);
  }
  
  // Read button states with debouncing (if enabled)
  
  // Button 1
  if (ENABLE_BUTTON_1) {
    bool reading1 = digitalRead(BUTTON_1_PIN);
    
    if (reading1 != lastButtonState1) {
      lastDebounceTime1 = millis();
    }
    
    if ((millis() - lastDebounceTime1) > DEBOUNCE_DELAY) {
      if (reading1 != buttonState1) {
        buttonState1 = reading1;
        // Button is pressed when LOW (INPUT_PULLUP)
        Joystick.setButton(0, !buttonState1);
      }
    }
    lastButtonState1 = reading1;
  }
  
  // Button 2
  if (ENABLE_BUTTON_2) {
    bool reading2 = digitalRead(BUTTON_2_PIN);
    
    if (reading2 != lastButtonState2) {
      lastDebounceTime2 = millis();
    }
    
    if ((millis() - lastDebounceTime2) > DEBOUNCE_DELAY) {
      if (reading2 != buttonState2) {
        buttonState2 = reading2;
        // Button is pressed when LOW (INPUT_PULLUP)
        Joystick.setButton(1, !buttonState2);
      }
    }
    lastButtonState2 = reading2;
  }
  
  // Button 3
  if (ENABLE_BUTTON_3) {
    bool reading3 = digitalRead(BUTTON_3_PIN);
    
    if (reading3 != lastButtonState3) {
      lastDebounceTime3 = millis();
    }
    
    if ((millis() - lastDebounceTime3) > DEBOUNCE_DELAY) {
      if (reading3 != buttonState3) {
        buttonState3 = reading3;
        // Button is pressed when LOW (INPUT_PULLUP)
        Joystick.setButton(2, !buttonState3);
      }
    }
    lastButtonState3 = reading3;
  }
  
  // Small delay for stability
  delay(1);
}

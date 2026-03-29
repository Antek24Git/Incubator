#define HEATER_PIN 3 // PWM Pin 3

void setup() {
  pinMode(HEATER_PIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("testing in 2 seconds");
  delay(2000);
}

void loop() {
  // --- RAMP UP ---
  Serial.println(">>> Ramping UP (0 to 255)");
  for (int i = 0; i <= 255; i++) {
    analogWrite(HEATER_PIN, i);
    
    if (i % 51 == 0) { // Print every 20%
      Serial.print("Power: ");
      Serial.print((i * 100) / 255);
      Serial.println("%");
    }
    delay(40); // Takes ~10 seconds to reach max
  }

  // --- HOLD ---
  Serial.println("Holding for 5 seconds");
  delay(5000);

  // --- RAMP DOWN ---
  Serial.println("(255 to 0)");
  for (int i = 255; i >= 0; i--) {
    analogWrite(HEATER_PIN, i);
    
    if (i % 51 == 0) {
      Serial.print("Power: ");
      Serial.print((i * 100) / 255);
      Serial.println("%");
    }
    delay(40); // Takes ~10 seconds to turn off
  }

  // --- OFF PERIOD ---
  Serial.println("Waiting 5 seconds before next cycle");
  delay(5000);
}
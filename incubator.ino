#include <SevSegShift.h>
#include <DHT.h>

#define SHIFT_PIN_SHCP 6
#define SHIFT_PIN_STCP 5
#define SHIFT_PIN_DS   4
#define DHT_PIN 7
#define DHT_TYPE DHT11
#define BUZZER_PIN 13
// #define TRIGGER_PIN A1  // removed for now (test-only)

SevSegShift sevseg(SHIFT_PIN_DS, SHIFT_PIN_SHCP, SHIFT_PIN_STCP, 1, true);
DHT dht(DHT_PIN, DHT_TYPE);

float temp = 0, hum = 0, lastTemp = -1, lastHum = -1;
unsigned long lastRead = 0, noteStart = 0;
int currentNote = 0;
bool alarmActive = false;

// Megalovania alarm - plays when eggs go out of safe temperature/humidity range
// All frequencies halved (one octave down) to be less ear-destroying
const int melody[][2] = {
  // Low part 1
  {147,125},{147,125},{293,250},{220,375},{207,125},{196,250},{174,250},{147,125},{174,125},{196,125},
  {130,62},{130,62},{130,62},{130,62},{293,250},{220,375},{207,125},{196,250},{174,250},{147,125},{174,125},{196,125},
  {123,125},{123,125},{293,250},{220,375},{207,125},{196,250},{174,250},{147,125},{174,125},{196,125},
  {116,62},{116,62},{116,62},{116,62},{293,250},{220,375},{207,125},{196,250},{174,250},{147,125},{174,125},{196,125},
  // Low part 2
  {147,125},{147,125},{293,250},{220,375},{207,125},{196,250},{174,250},{147,125},{174,125},{196,125},
  {130,62},{130,62},{130,62},{130,62},{293,250},{220,375},{207,125},{196,250},{174,250},{147,125},{174,125},{196,125},
  {123,125},{123,125},{293,250},{220,375},{207,125},{196,250},{174,250},{147,125},{174,125},{196,125},
  {116,62},{116,62},{116,62},{116,62},{293,250},{220,375},{207,125},{196,250},{174,250},{147,125},{174,125},{196,125},
  // High part x1
  {293,125},{293,125},{587,250},{440,325},{415,125},{392,250},{349,250},{293,125},{349,125},{392,125},
  {261,125},{261,125},{587,250},{440,325},{415,125},{392,250},{349,250},{293,125},{349,125},{392,125},
  {247,125},{247,125},{587,250},{440,325},{415,125},{392,250},{349,250},{293,125},{349,125},{392,125},
  {233,125},{233,125},{587,250},{440,325},{415,125},{392,250},{349,250},{293,125},{349,125},{392,125},
  // Solo part 1
  {349,250},{349,125},{349,125},{349,250},{349,250},{293,250},{293,625},
  {349,250},{349,125},{349,125},{392,250},{415,250},{392,42},{415,42},{392,42},{349,125},{293,125},{349,125},{392,375},
  {349,250},{349,125},{349,125},{392,250},{415,125},{440,250},{523,250},{440,375},
  {587,250},{587,250},{587,125},{440,125},{587,125},{523,625},{784,500},
  // Solo part 2
  {440,250},{440,125},{440,125},{440,250},{440,250},{392,250},{392,625},
  {440,250},{440,125},{440,125},{440,250},{392,125},{440,250},{587,125},{440,125},{392,250},
  {587,250},{440,250},{392,250},{349,250},{523,250},{392,250},{349,250},{329,250},
  {233,250},{261,125},{293,125},{349,250},{523,1125},
  {0,0}
};

int noteCount = sizeof(melody) / sizeof(melody[0]) - 1;

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  // pinMode(TRIGGER_PIN, INPUT_PULLUP);
  byte numDigits = 4;
  byte digitPins[] = {12, 11, 10, 9};
  byte segmentPins[] = {0, 1, 2, 3, 4, 5, 6, 7};

  sevseg.begin(COMMON_ANODE, numDigits, digitPins, segmentPins, true, false, false, false);
  sevseg.setBrightness(100);
  dht.begin();
}

void loop() {
  bool triggered = false; // alarm input disabled for now

  if (triggered) {
    if (!alarmActive) {
      alarmActive = true;
      currentNote = 0;
      noteStart = millis();
      tone(BUZZER_PIN, melody[0][0]);
    }
    if (millis() - noteStart >= (unsigned long)melody[currentNote][1]) {
      noteStart = millis();
      currentNote++;
      if (currentNote >= noteCount) currentNote = 0;
      if (melody[currentNote][0] == 0)
        noTone(BUZZER_PIN);
      else
        tone(BUZZER_PIN, melody[currentNote][0]);
    }
  } else {
    if (alarmActive) {
      alarmActive = false;
      noTone(BUZZER_PIN);
    }
  }

  if (millis() - lastRead >= 10000) {
    lastRead = millis();
    float newTemp = dht.readTemperature();
    float newHum = dht.readHumidity();
    if (!isnan(newTemp) && !isnan(newHum)) {
      if (newTemp != lastTemp) { lastTemp = newTemp; temp = newTemp; Serial.print("Temp: "); Serial.print(temp); Serial.println("C"); }
      if (newHum != lastHum)  { lastHum = newHum;  hum = newHum;   Serial.print("Hum: ");  Serial.print(hum);  Serial.println("%"); }
    } else Serial.println("DHT fail");
  }

  sevseg.setNumber((int(temp) * 100) + int(hum));
  sevseg.refreshDisplay();
}

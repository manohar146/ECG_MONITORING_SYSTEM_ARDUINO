#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int ecgPin = A0;
const int loPlus = 2;
const int loMinus = 3;
const int ledPin = 6;
const int buzzerPin = 7;

const int threshold = 600;  // Adjust for your signal
bool pulseDetected = false;

unsigned long lastBeatTime = 0;
unsigned long currentBeatTime = 0;
int bpm = 0;

LiquidCrystal_I2C lcd(0x27, 16, 2);  // Adjust if needed

void setup() {
  pinMode(ecgPin, INPUT);
  pinMode(loPlus, INPUT);
  pinMode(loMinus, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("ECG Monitoring");
}

void loop() {
  if (digitalRead(loPlus) == 1 || digitalRead(loMinus) == 1) {
    Serial.println(512);
    lcd.setCursor(0, 1);
    lcd.print("Check Electrodes ");
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
    pulseDetected = false;
    return;
  }

  int ecgVal = analogRead(ecgPin);
  Serial.println(ecgVal);

  // Detect pulse
  if (ecgVal > threshold && !pulseDetected) {
    pulseDetected = true;

    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzerPin, HIGH);

    // Time between current and last beat
    currentBeatTime = millis();
    unsigned long interval = currentBeatTime - lastBeatTime;

    if (interval > 300 && interval < 2000) {  // Ignore noise or too fast/slow
      bpm = 60000 / interval;
      lastBeatTime = currentBeatTime;
    }

    // Show BPM status on LCD
    lcd.setCursor(0, 1);
    if (bpm > 100) {
      lcd.print("Pulse Rate: High ");
    } else if (bpm < 60) {
      lcd.print("Pulse Rate: Low  ");
    } else {
      lcd.print("Pulse Rate: Normal");
    }
  }

  // Reset detection flag when below threshold
  if (ecgVal < threshold - 50 && pulseDetected) {
    pulseDetected = false;
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }

  delay(20);
}

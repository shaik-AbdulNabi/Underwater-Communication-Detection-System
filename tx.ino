#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Ultrasonic pins
int trigPins[3] = {26, 14, 16};
int echoPins[3] = {25, 27, 17};

#define METAL_PIN 18
#define AVG_TIME_MS 100   // 100 ms averaging
#define SENSOR_GAP 120    // avoid cross-talk

int distNow[3], distPrev[3];
int speedNow[3], avgSpeed[3];
long speedSum[3];
int speedCount[3];

unsigned long serialTimer = 0;

// ---------- Distance ----------
int getDistanceCM(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(3);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long duration = pulseIn(echo, HIGH, 25000);
  if (duration <= 0) return -1;

  int d = (duration * 0.0343) / 2;
  if (d < 2 || d > 400) return -1;
  return d;
}

// ---------- 100 ms Average ----------
int getAverageDistance(int trig, int echo) {
  unsigned long start = millis();
  long sum = 0;
  int count = 0;

  while (millis() - start < AVG_TIME_MS) {
    int d = getDistanceCM(trig, echo);
    if (d > 0) {
      sum += d;
      count++;
    }
    delay(15);
  }

  if (count == 0) return -1;
  return sum / count;
}

void setup() {
  Serial.begin(1200);

  for (int i = 0; i < 3; i++) {
    pinMode(trigPins[i], OUTPUT);
    pinMode(echoPins[i], INPUT_PULLDOWN);
  }

  pinMode(METAL_PIN, INPUT);

  lcd.begin();
  lcd.backlight();
  lcd.print("Objects A B C");
  delay(1500);
  lcd.clear();

  // Initial baseline
  for (int i = 0; i < 3; i++) {
    distPrev[i] = getAverageDistance(trigPins[i], echoPins[i]);
    delay(SENSOR_GAP);
  }
}

void loop() {

  // -------- Measure Objects --------
  for (int i = 0; i < 3; i++) {
    distNow[i] = getAverageDistance(trigPins[i], echoPins[i]);

    if (distNow[i] > 0 && distPrev[i] > 0) {
      speedNow[i] = abs(distNow[i] - distPrev[i]) * 10; // cm/s (100ms)
      speedNow[i] = constrain(speedNow[i], 0, 999);

      speedSum[i] += speedNow[i];
      speedCount[i]++;
      avgSpeed[i] = speedSum[i] / speedCount[i];

      distPrev[i] = distNow[i];
    }
    delay(SENSOR_GAP);
  }

  int metal = digitalRead(METAL_PIN);

  // -------- LCD (Single Page) --------
  lcd.clear();
  lcd.print("A:");
  lcd.print(distNow[0]); lcd.print(",");
  lcd.print(speedNow[0]);

  lcd.print(" B:");
  lcd.print(distNow[1]); lcd.print(",");
  lcd.print(speedNow[1]);

  lcd.setCursor(0, 1);
  lcd.print("C:");
  lcd.print(distNow[2]); lcd.print(",");
  lcd.print(speedNow[2]);

  lcd.print(" M:");
  lcd.print(metal ? "1" : "0");

  // -------- Serial every 5 sec --------
  if (millis() - serialTimer > 5000) {
    Serial.println("---- OBJECT DATA ----");
    char name[3] = {'A', 'B', 'C'};
    for (int i = 0; i < 3; i++) {
      Serial.print("A"); Serial.print(name[i]);
      Serial.print(" D: "); Serial.print(distNow[i]);
      Serial.print(" S: "); Serial.print(speedNow[i]);
      
    }
    Serial.print(" M: ");
    Serial.println(metal ? "1" : "0");
    

    serialTimer = millis();
  }
}

#define BLYNK_TEMPLATE_ID "TMPL6swJ_l5cO"
#define BLYNK_TEMPLATE_NAME "aman"
#define BLYNK_AUTH_TOKEN "PI0LeRsk5nVU8BFvCMv80e0fOz9HyPsx"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Ultrasonic.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "wawa";
char pass[] = "sandi1234";

#define PIR_PIN 13
#define TRIG_PIN 14
#define ECHO_PIN 12
#define BUZZER_PIN 27
#define RED_LED_PIN 25
#define YELLOW_LED_PIN 33
#define GREEN_LED_PIN 32

Ultrasonic ultrasonic(TRIG_PIN, ECHO_PIN);
bool alarmEnabled = true;
unsigned long previousMillis = 0;
unsigned long ledDelay = 2000;
bool pirTriggered = false;
float distance = 0;

BLYNK_WRITE(V0) {
  alarmEnabled = param.asInt();
  resetAlarms();
}

void resetAlarms() {
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(YELLOW_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, LOW);
}

void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(YELLOW_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);

  Serial.begin(115200);
  Blynk.begin(auth, ssid, pass);
}

void loop() {
  Blynk.run();

  if (alarmEnabled) {
    checkPIR();
    checkDistance();
  } else {
    resetAlarms();
  }

  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= ledDelay && !pirTriggered) {
    resetAlarms();
  }
}

void checkPIR() {
  if (digitalRead(PIR_PIN) == HIGH) {
    Serial.println("Gerakan Terdeteksi!");
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(GREEN_LED_PIN, LOW);
    previousMillis = millis();
    pirTriggered = true;
  } else {
    pirTriggered = false;
    digitalWrite(RED_LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(GREEN_LED_PIN, HIGH);
  }

  if (pirTriggered && millis() - previousMillis >= 3000) {
    digitalWrite(RED_LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    previousMillis = millis();
  }
}

void checkDistance() {
  distance = ultrasonic.read();
  if (distance > 0 && distance < 400) {
    Blynk.virtualWrite(V2, distance);

    if (distance <= 100) {
      Serial.print("Objek mendekat dalam jarak ");
      Serial.print(distance);
      Serial.println(" cm!");
      digitalWrite(YELLOW_LED_PIN, HIGH);
    } else {
      digitalWrite(YELLOW_LED_PIN, LOW);
    }
  } else {
    Serial.println("Jarak tidak valid, coba lagi.");
  }
}
#include <Arduino.h>

// ---------------- Taster Pins ----------------
#define BTN1 16
#define BTN2 17
#define BTN3 22

volatile int mode = 0;         // aktueller Modus
volatile unsigned long lastInt = 0;  // für Entprellung

// ---------------- ISR-Funktionen ----------------
void IRAM_ATTR handleBtn1() {
  unsigned long now = millis();
  if (now - lastInt > 50) {   // einfache Entprellung (50ms)
    mode = 1;
    lastInt = now;
  }
}

void IRAM_ATTR handleBtn2() {
  unsigned long now = millis();
  if (now - lastInt > 50) {
    mode = 2;
    lastInt = now;
  }
}

void IRAM_ATTR handleBtn3() {
  unsigned long now = millis();
  if (now - lastInt > 50) {
    mode = 3;
    lastInt = now;
  }
}

// ---------------- Setup ----------------
void setup() {
  Serial.begin(115200);

  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);
  pinMode(BTN3, INPUT_PULLUP);

  // Interrupts für fallende Flanke (Taster nach GND)
  attachInterrupt(digitalPinToInterrupt(BTN1), handleBtn1, FALLING);
  attachInterrupt(digitalPinToInterrupt(BTN2), handleBtn2, FALLING);
  attachInterrupt(digitalPinToInterrupt(BTN3), handleBtn3, FALLING);

  Serial.println("Starte Programm. Drücke einen Taster...");
}

// ---------------- Loop ----------------
void loop() {
  static int lastMode = 0;

  if (mode != lastMode) {
    Serial.print("Modus gewechselt auf: ");
    Serial.println(mode);
    lastMode = mode;

    // hier kannst du später Aktionen für jeden Modus starten
    // z.B. verschiedene RGB- oder LCD-Anzeigen
  }
}

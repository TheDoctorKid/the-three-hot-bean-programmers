#include <Arduino.h>
#include <driver/ledc.h>
#include <Adafruit_NeoPixel.h>
#include <LiquidCrystal.h>

// ---------------- LCD ----------------
LiquidCrystal lcd(4, 5, 6, 7, 9, 10); // RS, E, D4, D5, D6, D7

// ---------------- Externe RGB ----------------
#define EXT_RED 22
#define EXT_GREEN 20
#define EXT_BLUE 19

// ---------------- Interne NeoPixel ----------------
#define INT_LED 8
#define NUM_LEDS 1
Adafruit_NeoPixel strip(NUM_LEDS, INT_LED, NEO_GRB + NEO_KHZ800);

// ---------------- 7-Segment über 74HC595 ----------------
int latch = 12;   // STCP
int clockPin = 11; // SHCP
int data = 13;   // DS

unsigned char table[] = {
  0x3f,0x06,0x5b,0x4f,0x66,
  0x6d,0x7d,0x07,0x7f,0x6f,
  0x77,0x7c,0x39,0x5e,0x79,0x71,0x00
};

// ---------------- Farben ----------------
int colors[][3] = {
  {255, 0, 0},     // Rot
  {0, 255, 0},     // Grün
  {0, 0, 255},     // Blau
  {255, 255, 0},   // Gelb
  {0, 255, 255},   // Cyan
  {255, 0, 255},   // Magenta
  {255, 255, 255}, // Weiß
  {0, 0, 0}        // Aus
};

// ---------------- Setup ----------------
void setup() {
  // LCD initialisieren
  lcd.begin(16, 2);
  lcd.print("Hello, world!");

  // externe RGB
  pinMode(EXT_RED, OUTPUT);
  pinMode(EXT_GREEN, OUTPUT);
  pinMode(EXT_BLUE, OUTPUT);

  // interne LED
  strip.begin();
  strip.show();

  // 7-Segment
  pinMode(latch, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(data, OUTPUT);
}

// ---------------- Loop ----------------
void loop() {
  int numColors = sizeof(colors) / sizeof(colors[0]);

  for (int i = 0; i < numColors - 1; i++) {
    fade(colors[i], colors[i+1], 50);
  }

  // Ziffern 0–9 auf 7-Segment durchlaufen
  for (int d = 0; d < 10; d++) {
    update7Seg(d);
    delay(300);
  }
}


// ---------------- Funktionen ----------------
void fade(int a[3], int b[3], int steps) {
  float stepR = (b[0] - a[0]) / (float)steps;
  float stepG = (b[1] - a[1]) / (float)steps;
  float stepB = (b[2] - a[2]) / (float)steps;

  for (int i = 0; i <= steps; i++) {
    int r = a[0] + stepR * i;
    int g = a[1] + stepG * i;
    int b_ = a[2] + stepB * i;

    // externe LED
    analogWrite(EXT_RED, r);
    analogWrite(EXT_GREEN, g);
    analogWrite(EXT_BLUE, b_);

    // interne LED
    strip.setPixelColor(0, strip.Color(r, g, b_));
    strip.show();

    // LCD Sekundenanzeige
    lcd.setCursor(0, 1);
    lcd.print("Time: ");
    lcd.print(millis() / 1000);
    lcd.print("s   ");

    delay(20);
  }
}

// 7-Segment Anzeige
void update7Seg(unsigned char num) {
  digitalWrite(latch, LOW);
  shiftOut(data, clockPin, MSBFIRST, table[num]);
  digitalWrite(latch, HIGH);
}

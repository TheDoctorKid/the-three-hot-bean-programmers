#include <Arduino.h>


// Pins für den Feuchtigkeitssensor
#define POWER_PIN  15
#define SIGNAL_PIN 4
// Pins für Ampel
#define GREEN 3
#define YELLOW 22
#define RED 23
// Pins für Treiber
#define IN3 14
#define IN4 13
#define EN34 27


int value = 0; // variable to store the sensor value

// Enum für die Farben der LED Ampel
enum trafficlight_state{
  Green, 
  Yellow,
  Red
};


// Funktion für das ansteuern der Ampel
void set_trafficlight(trafficlight_state state){
  if (state == Green){
    digitalWrite(GREEN, 1);
    digitalWrite(YELLOW, 0);
    digitalWrite(RED, 0);
  }
  else if (state == Yellow){
    digitalWrite(GREEN, 0);
    digitalWrite(YELLOW, 1);
    digitalWrite(RED, 0);
  }
  else{
    digitalWrite(GREEN, 0);
    digitalWrite(YELLOW, 0);
    digitalWrite(RED, 1);
  }
}


// Ampel anhand des Wasserstandes umschalten
void switch_trafficlight(int meassurement){
  if (meassurement < 150)
    set_trafficlight(Red);
  else if (meassurement < 375)
    set_trafficlight(Yellow);
  else 
    set_trafficlight(Green);
}

// Pumpe ansteuern
void pumpe(){     // wie parallel???
  digitalWrite(IN3, HIGH); // hier Hight für vorwärts
  digitalWrite(IN4, LOW);
  // Geschwindigkeit von max. 255
  //  ledcWrite(0, 100);
  // ledcWrite(ledChannel, 255); // 50% duty cycl
  // Dieser part startet die Pumpe 1s lang und stop sie dann 1s
  digitalWrite(EN34, HIGH);
  delay(1000);
  digitalWrite(EN34, LOW);
  delay(1000);
}




void setup() {
  Serial.begin(9600);
  pinMode(POWER_PIN, OUTPUT);
  // Ampel
  pinMode(GREEN, OUTPUT); // für Grün Ampel
  pinMode(YELLOW, OUTPUT); // für Gelb Ampel
  pinMode(RED, OUTPUT); // für Rot Ampel
  //digitalWrite(POWER_PIN, LOW); // turn the sensor OFF
  // Treiber
  pinMode(EN34, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

void loop() {
  // Pumpe zum laufen bekommen :(
  pumpe();

  // Sensor an- und ausschalten und Daten auslesen
    // Tino fragen
  digitalWrite(POWER_PIN, HIGH); 
  delay(10);                      
  value = analogRead(SIGNAL_PIN); // read the analog value from sensor
  digitalWrite(POWER_PIN, LOW);  

  // Ampel-LED an Sensorstand anpassen
  switch_trafficlight(value);

  // Feuchtigkeitsstand ausgeben lassen
  Serial.print("Sensor value: ");
  Serial.println(value);

  delay(1000);
}
#include <ESP32Servo.h>

Servo myservo;  // vytvoří objekt serva

int servoPin = 8;        // GPIO pin na ESP32-C3 SuperMini (oranžový/žlutý signální drát)
const int KROK = 10;     // Velikost kroku ve stupních na jedno stisknutí
int pos = 90;            // Výchozí pozice při startu (90° = střed, abys mohl jít na obě strany)

void setup() {
  Serial.begin(115200);  // Spuštění sériové komunikace

  // Počká max 3 sekundy na připojení Serial Monitoru (pro ESP32-C3 USB CDC)
  unsigned long start = millis();
  while (!Serial && (millis() - start < 3000)) {
    delay(10);
  }

  // Povolení standardních hardwarových časovačů pro ESP32-C3
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  
  myservo.setPeriodHertz(50);    // Standardní 50Hz frekvence pro digitální serva
  myservo.attach(servoPin, 500, 2500); 

  // Přesun na výchozí pozici při startu
  myservo.write(pos);
  
  Serial.println("--- Servo připraveno ---");
  Serial.print("Výchozí úhel: ");
  Serial.print(pos);
  Serial.println("°");
  Serial.println("Napiš 'x' (-10°) nebo 'y' (+10°) a stiskni Enter:");
}

void loop() {
  if (Serial.available() > 0) {
    char znak = Serial.read(); // Přečte přijatý znak

    if (znak == 'x' || znak == 'X') {
      pos -= KROK;
      if (pos < 0) {
        pos = 0; // Ochrana proti přetočení pod 0°
      }
      myservo.write(pos);
      Serial.print("Pohyb [-10°] -> Aktuální pozice: ");
      Serial.print(pos);
      Serial.println("°");
    } 
    else if (znak == 'y' || znak == 'Y') {
      pos += KROK;
      if (pos > 180) {
        pos = 180; // Ochrana proti přetočení nad 180°
      }
      myservo.write(pos);
      Serial.print("Pohyb [+10°] -> Aktuální pozice: ");
      Serial.print(pos);
      Serial.println("°");
    }
  }
}
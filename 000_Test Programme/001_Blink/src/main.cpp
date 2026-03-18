/*

███╗   ███╗███╗   ███╗
████╗ ████║████╗ ████║
██╔████╔██║██╔████╔██║
██║╚██╔╝██║██║╚██╔╝██║
██║ ╚═╝ ██║██║ ╚═╝ ██║
╚═╝     ╚═╝╚═╝     ╚═╝
F u t u r e F o r g e

https://mm-futureforge.de


============================================================
Projekt: ESP LED Test
Board: ESP32 DevKit V1 / ESP32-C3 / ESP8266 D1 Mini
============================================================

Funktion:
- Periodisches LED-Blinken

Konfiguration:
- #define LED_PIN Board auswählen
- platformio.ini Board auswählen
- UART Debugausgabe (115200 Baud)
- Low-Active LED Betrieb

*/

#include <Arduino.h>

// Beim ESP8266 D1 Mini liegt die interne LED meist auf GPIO 2
// #define LED_PIN 2

// Beim ESP32-C3 SuperMini liegt die interne LED meist auf GPIO 8
 #define LED_PIN 8

// Beim ESP32-DEVKIT V1 (32 Pin) liegt die interne LED meist auf GPIO 2
// #define LED_PIN 2


void setup() {
    // Startet die serielle Kommunikation
    Serial.begin(115200);
    delay(3000); 

    pinMode(LED_PIN, OUTPUT);
    Serial.println("System gestartet. Blink-Modus aktiv.");
}

void loop() {
    // LED Einschalten (Bei Low-Active: LOW = AN)
    digitalWrite(LED_PIN, LOW);
    Serial.println("LED ist AN");
    delay(1000);

    // LED Ausschalten (Bei Low-Active: HIGH = AUS)
    digitalWrite(LED_PIN, HIGH);
    Serial.println("LED ist AUS");
    delay(1000);
}
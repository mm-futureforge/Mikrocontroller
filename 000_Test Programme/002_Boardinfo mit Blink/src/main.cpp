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
Projekt: ESP Hardware Diagnose & LED Test
Board: ESP32 DevKit V1 / ESP32-C3 / ESP8266 D1 Mini
Framework: Arduino
============================================================

Funktion:
- Automatische Boarderkennung
- Ausgabe von Hardwareinformationen
- Statusanzeige über Onboard-LED
- Periodisches LED-Blinken

Konfiguration:
- LED_PIN automatische Plattformauswahl
- UART Debugausgabe (115200 Baud)
- Low-Active LED Betrieb

*/


#include <Arduino.h>

/* ---------------- BOARD DETECT > Automatische LED Pin Wahl ---------- */
#if defined(ARDUINO_ARCH_ESP32) && defined(CONFIG_IDF_TARGET_ESP32C3)
  // Wenn es ein ESP32-C3 ist (egal welches Board-Modell)
  #define LED_PIN 8

#elif defined(ARDUINO_ARCH_ESP8266)
  // Für D1 Mini und andere ESP8266
  #define LED_PIN 2

#else
  // Für das klassische ESP32 DevKit V1
  #define LED_PIN 2
  
#endif

#include <Arduino.h>

#if defined(ARDUINO_ARCH_ESP32)
#include <WiFi.h>
#elif defined(ARDUINO_ARCH_ESP8266)
#include <ESP8266WiFi.h>
#endif


void printESPDebugInfo() {

    Serial.println("\n========= ESP DEBUG INFO =========");

    /* -------- MAC Adresse -------- */
    Serial.print("MAC Adresse:        ");
    Serial.println(WiFi.macAddress());

    /* -------- Flash -------- */
    Serial.print("Flash Größe:        ");
    Serial.print(ESP.getFlashChipSize() / (1024 * 1024));
    Serial.println(" MB");

    /* -------- CPU -------- */
    Serial.print("CPU Frequenz:       ");
    Serial.print(ESP.getCpuFreqMHz());
    Serial.println(" MHz");

    /* -------- Heap -------- */
    Serial.print("Freier Heap:        ");
    Serial.print(ESP.getFreeHeap() / 1024);
    Serial.println(" KB");


#if defined(ARDUINO_ARCH_ESP32)

    /* -------- ESP32 spezifisch -------- */

    Serial.print("Chip Modell:        ");
    Serial.println(ESP.getChipModel());

    Serial.print("CPU Kerne:          ");
    Serial.println(ESP.getChipCores());

    Serial.print("Chip Revision:      ");
    Serial.println(ESP.getChipRevision());

    Serial.print("SDK Version:        ");
    Serial.println(ESP.getSdkVersion());

    Serial.print("Interne Temp:       ");
    Serial.print(temperatureRead(), 1);
    Serial.println(" °C");

    /* -------- PSRAM -------- */
    if(psramFound()) {
        Serial.print("PSRAM Größe:        ");
        Serial.print(ESP.getPsramSize() / (1024 * 1024));
        Serial.println(" MB");
    } else {
        Serial.println("PSRAM:              nicht vorhanden");
    }

    /* -------- ChipID -------- */
    uint64_t chipid = ESP.getEfuseMac();
    Serial.print("Chip ID:            ");
    Serial.printf("%04X%08X\n", (uint16_t)(chipid >> 32), (uint32_t)chipid);


#elif defined(ARDUINO_ARCH_ESP8266)

    /* -------- ESP8266 spezifisch -------- */

    Serial.println("Chip Typ:           ESP8266");

    Serial.print("SDK Version:        ");
    Serial.println(ESP.getSdkVersion());

    Serial.print("Core Version:       ");
    Serial.println(ESP.getCoreVersion());

    Serial.print("Chip ID:            ");
    Serial.println(ESP.getChipId(), HEX);

#endif

    Serial.println("==================================\n");
}
void setup() {
    Serial.begin(115200);
    delay(5000); 

    printESPDebugInfo();

    pinMode(LED_PIN, OUTPUT);
    delay(6000); 
    Serial.println("Blink-Modus aktiv Low-Active...");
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
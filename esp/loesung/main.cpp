// LÖSUNG – erst anschauen, wenn du es selbst versucht hast!
// Zum Ausprobieren: diese Datei nach src/main.cpp kopieren.
#include "werkzeugkiste.h"

void setup() {
  servoStarten(4);
  torwartBewegen(90);
  bluetoothStarten("Torwart");
  nachricht("Torwart ist bereit!");
}

void loop() {
  if (istVerbunden()) {
    lampeAn();
  } else {
    lampeAus();
  }

  if (neuerWinkelDa()) {
    torwartBewegen(empfangenerWinkel());
  }
}

// BONUS-Ideen:
// - Den Torwart nur zwischen 20 und 160 Grad bewegen (constrain).
// - Beim Start einmal links-rechts wackeln, als "Hallo".
// - Ohne Handy nach 10 Sekunden selbst zufällig hin und her springen.

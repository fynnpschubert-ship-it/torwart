// =====================================================================
//  DEIN PROGRAMM  –  hier entscheidest DU, was der Torwart tut.
//
//  Die Werkzeuge findest du in werkzeugkiste.h.
//  Setze sie in die richtige Reihenfolge ein. Jede Lücke = eine Zeile.
// =====================================================================
#include <Arduino.h>
#include "werkzeugkiste.h"

// ---------------------------------------------------------------------
// Kalibrierung: Servo-Werte, bei denen der Arm flach liegt.
// Die App schickt immer 0 bis 180 (die Abmachung bleibt gleich),
// hier rechnet der ESP auf DIESEN Servo um.
// ---------------------------------------------------------------------
const int SERVO_BEI_SLIDER_LINKS  = 168;  // Slider ganz links  -> Arm flach
const int SERVO_BEI_SLIDER_RECHTS = 0;    // Slider ganz rechts -> noch ca. 12° vor flach,
                                          // bis der Arm einen Zahn versetzt ist

// Rechnet den Slider-Wert (0..180) in den passenden Servo-Wert um.
// map() dreht die Richtung gleich mit um, weil 168 > 0 ist.
int sliderZuServo(int slider) {
  return map(slider, 0, 180, SERVO_BEI_SLIDER_LINKS, SERVO_BEI_SLIDER_RECHTS);
}

// setup() läuft EINMAL, wenn der ESP startet.
void setup() {
  // 1. Schalte den Servo an Pin 4 ein.
     servoStarten(4);
  // 2. Stell den Torwart in die Mitte.
  torwartBewegen(sliderZuServo(90));
  // 3. Mach den ESP für das Handy sichtbar, Name: "Torwart"
  bluetoothStarten("Torwart");
  // 4. Schreib eine Nachricht an den Computer, dass alles bereit ist.

}

// loop() läuft IMMER WIEDER, viele tausend Mal pro Sekunde.
void loop() {
  // 5. Wenn ein Handy verbunden ist: Lampe an. Sonst: Lampe aus.
if (istVerbunden()) {
    lampeAn();

      // 6. Wenn ein neuer Winkel vom Handy da ist:
  //    bewege den Torwart auf den empfangenen Winkel.
    if (neuerWinkelDa()) {
      torwartBewegen(sliderZuServo(empfangenerWinkel()));
    
    }
  } else {
    lampeAus();
  }




}

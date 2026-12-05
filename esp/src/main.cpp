// =====================================================================
//  DEIN PROGRAMM  –  hier entscheidest DU, was der Torwart tut.
//
//  Die Werkzeuge findest du in werkzeugkiste.h.
//  Setze sie in die richtige Reihenfolge ein. Jede Lücke = eine Zeile.
// =====================================================================
#include "werkzeugkiste.h"

// setup() läuft EINMAL, wenn der ESP startet.
void setup() {
  // 1. Schalte den Servo an Pin 4 ein.
     servoStarten(4);
  // 2. Stell den Torwart in die Mitte.
  torwartBewegen(177);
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
      torwartBewegen(empfangenerWinkel()*-1+168);
    
    }
  } else {
    lampeAus();
  }




}

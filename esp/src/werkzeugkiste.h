// =====================================================================
//  WERKZEUGKISTE  –  fertige Bausteine für den Torwart-Roboter
//
//  Hier steht nur, WAS jedes Werkzeug kann.
//  WIE es das macht, steht in werkzeugkiste.cpp (die musst du nicht
//  verstehen, darfst aber gerne reinschauen).
// =====================================================================
#pragma once

// ---------- Servo (der Motor, der den Torwart dreht) -----------------

// Schaltet den Servo am angegebenen Pin ein. Einmal beim Start aufrufen.
void servoStarten(int pin);

// Dreht den Torwart auf einen Winkel: 0 = links, 90 = Mitte, 180 = rechts.
void torwartBewegen(int winkel);

// ---------- Bluetooth (die Verbindung zum Handy) ----------------------

// Macht den ESP für das Handy sichtbar, unter dem angegebenen Namen.
void bluetoothStarten(const char* name);

// Ist gerade ein Handy verbunden?  Antwort: true (ja) oder false (nein)
bool istVerbunden();

// Hat das Handy seit dem letzten Mal einen neuen Winkel geschickt?
bool neuerWinkelDa();

// Gibt den Winkel zurück, den das Handy zuletzt geschickt hat (0 bis 180).
int empfangenerWinkel();

// ---------- Lampe (die kleine blaue LED auf dem Board) ----------------

void lampeAn();
void lampeAus();

// ---------- Sonstiges ------------------------------------------------

// Schreibt eine Nachricht in den "Serial Monitor" am Computer.
void nachricht(const char* text);

// Wartet die angegebene Zeit in Millisekunden (1000 = 1 Sekunde).
void warten(int millisekunden);

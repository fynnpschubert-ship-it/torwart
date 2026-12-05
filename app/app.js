// =====================================================================
//  DEINE APP  –  hier entscheidest DU, was beim Antippen passiert.
//
//  Die Werkzeuge findest du in werkzeugkiste.js.
//  Die ids der Knöpfe stehen in index.html: "verbinden", "regler", "mitte"
//  Jede Lücke = eine oder wenige Zeilen.
// =====================================================================


// 1. Wenn der Knopf "verbinden" angetippt wird: mit dem ESP verbinden.


// 2. Wenn der Schieberegler "regler" bewegt wird:
//    den Winkel anzeigen UND an den ESP senden.


// 3. Wenn der Knopf "mitte" angetippt wird:
//    Regler auf 90 stellen, 90 anzeigen und 90 senden.


// 4. Wenn sich der Verbindungs-Status ändert:
//    anzeigen, ob der ESP verbunden ist.



// ---------------------------------------------------------------------
// TIPP: So sieht eine Funktion aus, die du einem Werkzeug mitgeben kannst:
//
//   wennAngetippt("knopf-id", function () {
//     tuWas();
//     tuNochWas();
//   });
//
// Beim Schieberegler bekommt deine Funktion den Wert mitgeliefert:
//
//   wennBewegt("regler-id", function (wert) {
//     machWasMit(wert);
//   });
// ---------------------------------------------------------------------

// =====================================================================
//  DEINE APP  –  hier entscheidest DU, was beim Antippen passiert.
//
//  Die Werkzeuge findest du in werkzeugkiste.js.
//  Die ids der Knöpfe stehen in index.html: "verbinden", "regler", "mitte"
//  Jede Lücke = eine oder wenige Zeilen.
// =====================================================================

// 1.
wennAngetippt("verbinden", verbinden);

// 2.
wennBewegt("regler", function (winkel) {
  zeigeWinkel(winkel);
  winkelSenden(winkel);
});

// 3.
wennAngetippt("mitte", function () {
  setzeRegler("regler", 90);
  zeigeWinkel(90);
  winkelSenden(90);
});

// 4.
wennStatusSichAendert(function () {
  zeigeStatus(istVerbunden());
});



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

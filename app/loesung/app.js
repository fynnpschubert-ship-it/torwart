// LÖSUNG – erst anschauen, wenn du es selbst versucht hast!
// Zum Ausprobieren: Inhalt nach app/app.js kopieren.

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

// BONUS-Ideen:
// - Knöpfe "Links" und "Rechts" für 20° und 160° einbauen (index.html + app.js).
// - Handy kippen statt Schieberegler: window.addEventListener("deviceorientation", …)
// - Ein Zufalls-Modus: der Torwart springt alle 2 Sekunden woanders hin.

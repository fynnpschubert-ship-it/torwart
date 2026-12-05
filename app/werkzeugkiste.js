// =====================================================================
//  WERKZEUGKISTE für die Handy-App  –  fertige Bausteine
//
//  Hier stehen alle Werkzeuge, die du in app.js benutzen kannst.
//  Du musst nicht verstehen, WIE sie funktionieren, nur WAS sie tun.
//  (Reinschauen ist natürlich erlaubt!)
// =====================================================================

// ---------------------------------------------------------------------
// Die "Abmachung" mit dem ESP. Muss GENAU so wie in esp/src/werkzeugkiste.cpp
// stehen, sonst finden sich Handy und ESP nicht.
// ---------------------------------------------------------------------
const GERAETE_NAME = "Torwart";
const DIENST_UUID  = "8d3a0001-6c1e-4b8a-9f2d-3c5e7a1b0f42";
const WINKEL_UUID  = "8d3a0002-6c1e-4b8a-9f2d-3c5e7a1b0f42";

let geraet = null;
let kanal = null;
let sendetGerade = false;
let naechsterWinkel = null;
const statusBeobachter = [];

// =====================================================================
//  BLUETOOTH
// =====================================================================

// TUT: Zeigt die Geräteauswahl und verbindet mit dem ESP "Torwart".
//      Funktioniert nur nach einem Antippen (Chrome erlaubt es sonst nicht).
async function verbinden() {
  if (!navigator.bluetooth) {
    zeigeMeldung("Hier gibt es kein Web Bluetooth. Bitte Chrome auf Android benutzen.");
    return;
  }
  try {
    zeigeMeldung("Suche Torwart …");
    geraet = await navigator.bluetooth.requestDevice({
      filters: [{ name: GERAETE_NAME }],
      optionalServices: [DIENST_UUID]
    });
    geraet.addEventListener("gattserverdisconnected", () => {
      kanal = null;
      zeigeMeldung("Verbindung getrennt.");
      meldeStatus();
    });
    const server = await geraet.gatt.connect();
    const dienst = await server.getPrimaryService(DIENST_UUID);
    kanal = await dienst.getCharacteristic(WINKEL_UUID);
    zeigeMeldung("");
  } catch (fehler) {
    kanal = null;
    zeigeMeldung("Verbinden hat nicht geklappt: " + fehler.message);
  }
  meldeStatus();
}

// FRAGT: Ist der ESP gerade verbunden?  Antwort: true oder false
function istVerbunden() {
  return kanal !== null && geraet !== null && geraet.gatt.connected;
}

// TUT: Schickt einen Winkel (0 bis 180) an den ESP.
//      Kommen die Werte schneller als Bluetooth sie schafft, wird immer
//      nur der neueste geschickt. So hinkt der Torwart nicht hinterher.
async function winkelSenden(winkel) {
  naechsterWinkel = Math.max(0, Math.min(180, Math.round(Number(winkel))));
  if (sendetGerade || !istVerbunden()) return;
  sendetGerade = true;
  while (naechsterWinkel !== null && istVerbunden()) {
    const w = naechsterWinkel;
    naechsterWinkel = null;
    try {
      await kanal.writeValueWithoutResponse(new Uint8Array([w]));
    } catch (fehler) {
      console.warn("Senden fehlgeschlagen:", fehler);
    }
    await warten(30);
  }
  sendetGerade = false;
}

// TUT: Trennt die Verbindung zum ESP.
function trennen() {
  if (geraet && geraet.gatt.connected) geraet.gatt.disconnect();
}

// TUT: Merkt sich eine Funktion, die jedes Mal aufgerufen wird,
//      wenn die Verbindung entsteht oder abreißt.
function wennStatusSichAendert(funktion) {
  statusBeobachter.push(funktion);
  funktion();
}

// =====================================================================
//  BILDSCHIRM
// =====================================================================

// TUT: Ruft die Funktion auf, wenn der Knopf mit dieser id angetippt wird.
function wennAngetippt(id, funktion) {
  document.getElementById(id).addEventListener("click", () => funktion());
}

// TUT: Ruft die Funktion auf, wenn der Schieberegler mit dieser id bewegt wird.
//      Die Funktion bekommt den neuen Wert (eine Zahl) mitgeliefert.
function wennBewegt(id, funktion) {
  const regler = document.getElementById(id);
  regler.addEventListener("input", () => funktion(Number(regler.value)));
}

// TUT: Stellt den Schieberegler mit dieser id auf einen Wert.
function setzeRegler(id, wert) {
  document.getElementById(id).value = wert;
}

// TUT: Zeigt den Winkel groß auf dem Bildschirm an.
function zeigeWinkel(winkel) {
  document.getElementById("winkel").textContent = Math.round(winkel) + "°";
}

// TUT: Zeigt "verbunden" (true) oder "nicht verbunden" (false) an.
function zeigeStatus(verbunden) {
  const s = document.getElementById("status");
  s.textContent = verbunden ? "verbunden" : "nicht verbunden";
  s.classList.toggle("an", verbunden);
  document.getElementById("verbinden").textContent = verbunden ? "Verbunden" : "Verbinden";
}

// TUT: Zeigt eine kurze Nachricht unten auf dem Bildschirm.
function zeigeMeldung(text) {
  document.getElementById("meldung").textContent = text;
}

// TUT: Wartet die angegebene Zeit in Millisekunden.
function warten(millisekunden) {
  return new Promise((fertig) => setTimeout(fertig, millisekunden));
}

// ---------------------------------------------------------------------
function meldeStatus() {
  statusBeobachter.forEach((f) => f());
}

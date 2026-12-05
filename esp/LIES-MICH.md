# Torwart-Roboter – ESP32-C3

## Was ist wo?

| Datei | Wer schreibt sie? | Was steht drin? |
|---|---|---|
| `src/main.cpp` | **Du** | Dein Programm: welche Werkzeuge in welcher Reihenfolge |
| `src/werkzeugkiste.h` | KI / Papa | Liste der Werkzeuge mit Beschreibung – hier nachschlagen |
| `src/werkzeugkiste.cpp` | KI / Papa | Wie die Werkzeuge innen funktionieren (Servo, Bluetooth) |
| `loesung/main.cpp` | – | Die Lösung, erst nach dem eigenen Versuch anschauen |

## So geht's

1. Ordner in VS Code mit PlatformIO öffnen.
2. Lücken in `src/main.cpp` ausfüllen (je Kommentar eine Zeile).
3. ESP per USB-C anschließen, **Upload** (→) drücken.
   Klappt nicht? BOOT-Taste halten, USB einstecken, loslassen, nochmal.
4. **Serial Monitor** öffnen: Dort steht, was der ESP gerade macht.
5. Testen ohne eigene App: Handy-App **nRF Connect** → "Torwart" verbinden →
   beim Kanal `8d3a0002-…` einen Wert schreiben, z. B. `00` (links),
   `5A` (Mitte = 90) oder `B4` (rechts = 180). Die Werte sind hexadezimal.

## Die Abmachung mit der Handy-App

- Gerätename: `Torwart`
- Service-UUID: `8d3a0001-6c1e-4b8a-9f2d-3c5e7a1b0f42`
- Winkel-Kanal-UUID: `8d3a0002-6c1e-4b8a-9f2d-3c5e7a1b0f42`
- Wert: 1 Byte, Zahl von 0 bis 180

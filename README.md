# Torwart-Roboter

Ein Handy steuert per Bluetooth einen **ESP32-C3**, der ESP stellt einen **Servo**, und der Servo bewegt den **Torwart** vor einem kleinen Tor.

![Torwart-Roboter in 3D](docs/Torwart-Roboter-3D.png)

```
Handy-App  ──Bluetooth: Winkel──▶  ESP32-C3  ──Puls an Pin 4──▶  Servo  ──▶  Torwart
```

**Die App:** [fynnpschubert-ship-it.github.io/torwart/app](https://fynnpschubert-ship-it.github.io/torwart/app/) (nur Chrome auf Android)  
**Präsentation:** [docs/Torwart-Roboter.pdf](docs/Torwart-Roboter.pdf)

---

## Was liegt wo?

| Ordner / Datei | Was ist das? | Wer schreibt es? |
|---|---|---|
| `app/index.html` | Bildschirm der Handy-App (Knöpfe, Schieberegler) | fertig |
| `app/werkzeugkiste.js` | Bausteine der App: `verbinden()`, `winkelSenden()` … | fertig (KI) |
| `app/app.js` | **Deine App:** welche Bausteine wann benutzt werden | **du** |
| `esp/src/werkzeugkiste.h/.cpp` | Bausteine für den ESP: `servoStarten()`, `torwartBewegen()` … | fertig (KI) |
| `esp/src/main.cpp` | **Dein ESP-Programm** | **du** |
| `*/loesung/` | Lösungen, erst nach dem eigenen Versuch anschauen | – |
| `docs/` | Präsentation, Arbeitsblätter, Bilder | – |

**Die Idee:** Oben steht der Plan (deine ~10 Zeilen), unten die Details (die Werkzeugkiste). So arbeiten auch Profis.

---

## Die Abmachung zwischen App und ESP

Beide Seiten müssen genau das hier benutzen, sonst finden sie sich nicht:

| | |
|---|---|
| Gerätename | `Torwart` |
| Dienst-UUID | `8d3a0001-6c1e-4b8a-9f2d-3c5e7a1b0f42` |
| Winkel-Kanal-UUID | `8d3a0002-6c1e-4b8a-9f2d-3c5e7a1b0f42` |
| Wert | 1 Byte, Zahl von 0 bis 180 |

---

## Bauen in 4 Schritten

1. **Servo wackeln lassen.** Erst nur der Testcode, ganz ohne Bluetooth.
2. **ESP als Bluetooth-Gerät.** Lücken in `esp/src/main.cpp` füllen, hochladen, mit der App **nRF Connect** testen (Wert `5A` = 90° = Mitte).
3. **Handy-App.** Lücken in `app/app.js` füllen, pushen, auf dem Handy öffnen, verbinden.
4. **Tor basteln und spielen.**

### Verkabelung

| Servo-Kabel | Bedeutung | ESP32-C3 Super Mini |
|---|---|---|
| braun / schwarz | Minus | **G** |
| rot | Plus | **5V** |
| orange / gelb | Signal | **4** |

- Optional: **Elko 470 µF** zwischen 5V und G, Streifen (−) an **G**. Fängt Stromstöße beim Anlaufen ab.
- Strom per USB-C, am besten über ein Handy-Ladegerät (2 A), nicht über den Laptop.
- Kabel nur umstecken, wenn USB abgezogen ist.
- Startet der ESP bei schnellen Bewegungen neu → Elko einbauen oder Servo mit 4×AA versorgen (dann **GND der Batterie mit G verbinden**).

### Wie schnell ist der Torwart?

| Abschnitt | Zeit (ca.) |
|---|---|
| App erkennt das Wischen | 10–20 ms |
| Bluetooth funkt zum ESP | 15–50 ms |
| Nächster PWM-Puls | 0–20 ms |
| Servo dreht (90°) | 150–300 ms |
| **Gesamt** | **0,2–0,4 s** |

Der Servo ist der langsamste Teil, nicht Bluetooth.

---

## ESP-Programm hochladen

1. In VS Code mit **PlatformIO** den Ordner **`esp/`** öffnen (nicht das ganze Repo – PlatformIO braucht `platformio.ini` ganz oben).
2. ESP per USB-C anschließen, unten auf **→ Upload**.
   Klappt nicht? **BOOT**-Taste halten, USB einstecken, loslassen, nochmal.
3. **Serial Monitor** (Stecker-Symbol) öffnen: Dort steht, was der ESP gerade macht.

## App testen

- Nach jedem Push dauert es etwa eine Minute, bis GitHub Pages die neue Version zeigt.
- Auf dem Handy in **Chrome** öffnen, **Verbinden** tippen, „Torwart“ auswählen.
- Zeigt das Handy noch die alte Version: Seite neu laden.
- Fehler suchen am Computer: Chrome → Rechtsklick → *Untersuchen* → *Console*.

---

## Git-Spickzettel (VS Code)

| Was will ich? | Wo in VS Code? |
|---|---|
| Was hat sich geändert? | **Quellcodeverwaltung** (Symbol links mit den Verzweigungen) |
| Änderung vormerken | **+** neben der Datei (*Stage*) |
| Speichern mit Notiz | Nachricht eintippen, z. B. „Lücke 1 und 2 gefüllt“ → **✓ Commit** |
| Hochladen zu GitHub | **Sync** / **Push** |
| Neueste Version holen | **Pull** |

**Gute Gewohnheiten**
- Kleine Commits: ein Schritt, ein Commit.
- Die Commit-Nachricht sagt, *was* sich geändert hat.
- **Nur committen, was du erklären kannst.** Eine KI darf erklären und Tipps geben – tippen tust du.

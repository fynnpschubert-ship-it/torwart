// =====================================================================
//  WERKZEUGKISTE – so funktionieren die Werkzeuge innen drin.
//  (Der "Low-Level-Code". Muss man nicht verstehen, um ihn zu benutzen.)
// =====================================================================
#include "werkzeugkiste.h"

#include <Arduino.h>
#include <ESP32Servo.h>
#include <NimBLEDevice.h>

// ---------------------------------------------------------------------
// Die "Abmachung" mit der Handy-App. Die App muss GENAU diese zwei
// Kennungen (UUIDs) benutzen, sonst finden sich die beiden nicht.
// Der Winkel wird als 1 Byte geschickt (Zahl von 0 bis 180).
// ---------------------------------------------------------------------
static const char* SERVICE_UUID = "8d3a0001-6c1e-4b8a-9f2d-3c5e7a1b0f42";
static const char* WINKEL_UUID  = "8d3a0002-6c1e-4b8a-9f2d-3c5e7a1b0f42";

static const int LAMPE_PIN = 8;   // blaue LED auf dem Super Mini (LOW = an)

static Servo servo;
static volatile bool verbunden   = false;
static volatile bool neuDa       = false;
static volatile int  letzterWinkel = 90;
static bool serialLaeuft = false;

static void serialStarten() {
  if (!serialLaeuft) {
    Serial.begin(115200);
    serialLaeuft = true;
  }
}

// ---------------------------- Servo ----------------------------------

void servoStarten(int pin) {
  serialStarten();
  ESP32PWM::allocateTimer(0);
  servo.setPeriodHertz(50);        // alle 20 ms ein Puls
  servo.attach(pin, 500, 2400);    // Pulslänge 0,5 ms bis 2,4 ms
  pinMode(LAMPE_PIN, OUTPUT);
  digitalWrite(LAMPE_PIN, HIGH);   // Lampe aus
  Serial.printf("Servo an Pin %d gestartet\n", pin);
}

void torwartBewegen(int winkel) {
  winkel = constrain(winkel, 0, 180);
  servo.write(winkel);
}

// --------------------------- Bluetooth -------------------------------

class VerbindungsWaechter : public NimBLEServerCallbacks {
  void onConnect(NimBLEServer* server, NimBLEConnInfo& info) override {
    verbunden = true;
    Serial.println("Handy verbunden");
  }
  void onDisconnect(NimBLEServer* server, NimBLEConnInfo& info, int grund) override {
    verbunden = false;
    Serial.println("Handy getrennt – warte auf neue Verbindung");
    NimBLEDevice::startAdvertising();   // wieder sichtbar werden
  }
};

class WinkelEmpfaenger : public NimBLECharacteristicCallbacks {
  void onWrite(NimBLECharacteristic* kanal, NimBLEConnInfo& info) override {
    NimBLEAttValue wert = kanal->getValue();
    if (wert.length() >= 1) {
      letzterWinkel = constrain((int)wert.data()[0], 0, 180);
      neuDa = true;
    }
  }
};

void bluetoothStarten(const char* name) {
  serialStarten();
  NimBLEDevice::init(name);
  NimBLEServer* server = NimBLEDevice::createServer();
  server->setCallbacks(new VerbindungsWaechter());

  NimBLEService* dienst = server->createService(SERVICE_UUID);
  NimBLECharacteristic* kanal = dienst->createCharacteristic(
      WINKEL_UUID,
      NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR);
  kanal->setCallbacks(new WinkelEmpfaenger());
  dienst->start();

  NimBLEAdvertising* werbung = NimBLEDevice::getAdvertising();
  werbung->setName(name);
  werbung->addServiceUUID(SERVICE_UUID);
  werbung->enableScanResponse(true);
  werbung->start();
  Serial.printf("Bluetooth gestartet als \"%s\"\n", name);
}

bool istVerbunden() {
  return verbunden;
}

bool neuerWinkelDa() {
  return neuDa;
}

int empfangenerWinkel() {
  neuDa = false;            // abgeholt – ab jetzt nicht mehr "neu"
  return letzterWinkel;
}

// ---------------------------- Lampe ----------------------------------

void lampeAn()  { digitalWrite(LAMPE_PIN, LOW);  }
void lampeAus() { digitalWrite(LAMPE_PIN, HIGH); }

// --------------------------- Sonstiges -------------------------------

void nachricht(const char* text) {
  serialStarten();
  Serial.println(text);
}

void warten(int millisekunden) {
  delay(millisekunden);
}

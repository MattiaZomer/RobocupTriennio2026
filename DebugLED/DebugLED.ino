// NON MODIFICARE QUESTI 3 PARAMETRI, VANNO BENE PER TUTTI I ROBOTTINI AURIGA
#include <Adafruit_NeoPixel.h> // Includi la libreria
#define PIN       44            // Pin di Arduino
#define NUMPIXELS 12            // Numero di pixel
Adafruit_NeoPixel ring(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800); // Crea l'oggetto ring

void setup() {
  ring.begin();               // Inizializza la libreria NeoPixel
  ring.setBrightness(50);     // Imposta luminosità (0 - 255)
  ring.show();                // Spegni tutti i pizel all'inizio
}

void loop() {
  debugLED(0, 0, 0, 0, true);
}


// ---------------------------------------------------------
// Funzione per illuminare led specifici
// ---------------------------------------------------------
void debugLED(int r, int g, int b, short led, bool clear){
  /*
  r = variabile del rosso (0 - 255)
  g = variabile del verde (0 - 255)
  b = variabile del blu (0 - 255)
  led = numero led (0 - 11)
  clear = vuoi resettare il ring dopo aver illuminato questo led?
  */
  ring.setPixelColor(led, ring.Color(r, g, b));
  ring.show();
  if (clear) {
    ring.clear();
  }
}
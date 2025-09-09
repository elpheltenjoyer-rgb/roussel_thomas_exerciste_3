#include <Arduino.h>
#include <FastLED.h>
#include <MicroOscSlip.h>
// Le nombre 128 entre les < > ci-dessous est le nombre maximal d'octets réservés pour les messages entrants.
// Les messages sortants sont écrits directement sur la sortie et ne nécessitent pas de réservation d'octets supplémentaires.
MicroOscSlip<128> monOsc(&Serial);
#define MA_BROCHE_ANGLE 32
#define MA_BROCHE_BOUTON 39

CRGB pixelAtom;

void setup()
{
  pinMode(MA_BROCHE_BOUTON, INPUT);
  Serial.begin(115200);
  FastLED.addLeds<WS2812, 27, GRB>(&pixelAtom, 1);
  pixelAtom = millis() % 255;
  FastLED.show();
}

void loop()
{
  int maLectureBouton = digitalRead(MA_BROCHE_BOUTON);
   int malectureAnalogique;
    malectureAnalogique = analogRead(MA_BROCHE_ANGLE);
  // Serial.print(maLectureBouton);//
  // Serial.println();//
  monOsc.sendInt("/bouton", maLectureBouton);
  monOsc.sendInt("/angle", malectureAnalogique);
}

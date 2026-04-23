/*
 * Lampe d'ambiance BBQ - variante Arduino (FastLED)
 *
 * Allume le ruban en blanc chaud statique. Utile comme premier test
 * de cablage avant d'installer ESPHome.
 *
 * Carte : ESP32 DevKit V1
 * Cablage : GPIO13 -> 470 ohms -> DATA SK6812
 * Librairie : FastLED
 */

#include <FastLED.h>

#define LED_PIN     13
#define NUM_LEDS    30
#define BRIGHTNESS  80

CRGB leds[NUM_LEDS];

void setup() {
  // Le ruban SK6812 RGBW fonctionne aussi avec un constructeur GRB
  // tant qu'on utilise juste les canaux R, G, B. Pour piloter le W
  // dedie, passer en ESPHome ou utiliser une lib RGBW specifique.
  FastLED.addLeds<SK6812, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);

  // Blanc chaud statique pour BBQ (teinte ~2700 K)
  fill_solid(leds, NUM_LEDS, CRGB(255, 147, 41));
  FastLED.show();
}

void loop() {
  // Rien a faire, la lumiere reste statique
}

# Lampe d'ambiance BBQ et soirée

Lampe d'ambiance portable rechargeable USB-C pour table de BBQ, soirée à côté de la TV, ou déco ponctuelle. Ruban LED adressable SK6812 RGBW piloté par ESP32, alimenté par pack 18650 rechargeable.

## Caractéristiques visées

- Autonomie 4 à 8 h sur une charge
- Blanc chaud 2700 K pour éclairage fonctionnel + RGB pour ambiance
- Rechargeable USB-C
- Pilotable via Home Assistant (ESPHome) ou bouton physique
- Étanche IP65 (résistant aux projections BBQ)
- Budget total : environ 50 à 60 euros

## Architecture électrique

```
[USB-C] --> [TP4056 avec protection] --> [2 ou 4 x 18650 en parallele]
                                                    |
                                                    v
                                              [Interrupteur ON/OFF]
                                                    |
                                                    v
                                          [MT3608 / SX1308 boost 5V]
                                                    |
                                                    v
                                             [Condensateur 1000uF]
                                                    |
                                                    v
                                    [ESP32 GPIO] --[R 470]--> [DATA ruban SK6812]
                                                    |
                                                    v
                                              [Ruban SK6812 RGBW]
```

## Points critiques

- Le MT3608 **doit** être réglé à 5.0 V exactement avant de brancher le ruban (ajuster le potentiomètre bleu avec tournevis et multimètre)
- Le condensateur 1000 microfarads 16 V entre VCC et GND du ruban protège des pics de courant au démarrage
- La résistance 470 ohms sur la ligne DATA protège le premier IC du ruban
- Masses communes obligatoires (GND batterie, GND ESP32, GND ruban au même point)
- Charger toutes les 18650 à la même tension **avant** de les brancher en parallèle la première fois

## Calcul consommation et autonomie

**Consommation ruban SK6812 RGBW 30 LEDs/m**

- Blanc pur 100 % : 60 mA / LED x 30 LEDs = 1.8 A sur 1 m
- Blanc 50 % : 0.9 A sur 1 m (ok pour MT3608)
- RGB animations : typiquement 0.3 à 0.5 A moyen

**Autonomie sur pack 18650**

- 2 x P28A = 5600 mAh à 3.7 V = 20.7 Wh
- Rendement boost MT3608 : environ 85 %
- Capacité utile en 5 V : environ 17.6 Wh = 3520 mAh à 5 V

| Config | Conso | Autonomie |
|--------|-------|-----------|
| 1 m blanc 50 % | 900 mA | 3 h 45 |
| 1 m RGB animations | 400 mA | 8 h 30 |
| 1.5 m blanc 50 % | 1350 mA | 2 h 30 |
| 1.5 m RGB animations | 600 mA | 5 h 45 |

Pour 4 cellules en parallèle : doubler les autonomies.

## Limites du MT3608 / SX1308

Le module boost supporte 2 A en théorie, environ 1.2 à 1.5 A en pratique.

**Règle pratique** : ne pas dépasser 1.5 m de ruban à 50 % de luminosité, ou 1 m à 100 %.

Si besoin de plus : utiliser un XL6009 (3 A) ou mettre deux MT3608 en parallèle.

## Deux pilotages au choix

### Option A, ESPHome et Home Assistant

La lampe s'intègre directement dans Home Assistant, avec toutes les animations natives d'ESPHome (arc-en-ciel, wipe, flicker, etc.).

Voir [`code/esphome.yaml`](code/esphome.yaml) pour la configuration.

### Option B, Arduino / FastLED

Pilotage standalone sans Home Assistant. Plus simple à démarrer, moins flexible côté contrôle à distance.

Voir [`code/lampe_bbq.ino`](code/lampe_bbq.ino) pour l'exemple statique blanc chaud.

## Démarrage rapide

1. Commander les composants ([MATERIEL.md](MATERIEL.md))
2. Souder le montage selon l'ordre donné dans [MONTAGE.md](MONTAGE.md)
3. Choisir ESPHome ou Arduino selon vos envies
4. Flasher l'ESP32
5. Profiter

## Évolutions possibles

- Ajouter un bouton poussoir pour cycler entre modes (blanc chaud, rainbow, off)
- Capteur LDR pour adapter la luminosité à l'ambiance
- Capteur PIR pour allumage auto à l'approche
- Diffuseur alu profilé + cache laiteux pour un rendu plus pro
- Boîtier imprimé 3D avec emplacement batterie et port USB-C accessible
- Mode feu de camp avec l'effet Fire2012 de FastLED
- Synchronisation plusieurs lampes via ESPNow pour effets coordonnés

## Références

- [FastLED library](https://github.com/FastLED/FastLED)
- [ESPHome NeoPixelBus](https://esphome.io/components/light/neopixelbus)
- [SK6812 datasheet](https://cdn-shop.adafruit.com/product-files/1138/SK6812+LED+datasheet+.pdf)

## Attention aux annonces

- Les 18650 ne sont jamais NiMH 3.7 V, c'est forcément du lithium-ion. Méfiance des annonces AliExpress / Amazon qui mélangent les termes.
- 144 LEDs/m incompatible avec alimentation sur batterie (8.6 A pour 1 m, trop pour MT3608)
- WS2815 = 12 V, WS2812B = 5 V, bien vérifier avant achat
- RGBWW = blanc chaud (à privilégier), RGBCW = blanc froid (à éviter pour ambiance)

## Licence

Code sous licence MIT, voir [LICENSE](LICENSE).

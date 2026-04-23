# Montage et câblage, plan de soudure

À respecter dans l'ordre donné. C'est dans l'ordre que chaque étape reste testable et réparable.

## Plan de soudure

1. Charger chaque 18650 individuellement au TP4056, vérifier qu'elles montent bien à 4.20 V
2. Insérer les 18650 dans le support parallèle
3. Souder support 18650 sur TP4056 (B+ rouge, B- noir)
4. Tester la charge USB-C (LED rouge pendant charge, bleue quand pleine)
5. Souder OUT+ TP4056 sur interrupteur, puis interrupteur sur IN+ MT3608
6. Souder OUT- TP4056 directement sur IN- MT3608
7. **Avant tout** : allumer l'interrupteur et régler le MT3608 à 5.0 V exactement avec multimètre
8. Éteindre, souder sortie MT3608 sur rails VCC / GND de l'ESP32
9. Souder condensateur 1000 microfarads entre VCC et GND du ruban (respecter polarité, patte longue sur +)
10. Souder résistance 470 ohms entre GPIO ESP32 et DATA ruban
11. Test à pleine puissance, vérifier tension et courant

## Masses communes

**Règle d'or** : GND de la batterie, GND de l'ESP32 et GND du ruban doivent partager le même point. Un GND séparé donne des comportements imprévisibles (LED qui scintille, ESP32 qui redémarre).

## Schéma

```
[USB-C] -> [TP4056 protection] -> [Support 2x 18650 parallele]
                                    |
                                    v
                              [Interrupteur ON/OFF SS12D00]
                                    |
                                    v
                         [MT3608 boost 5.0V regle au multimetre]
                                    |
                                    v
                          [Cap 1000uF 16V entre VCC et GND du ruban]
                                    |
                                    v
                     [ESP32 VIN/VCC]          [Ruban SK6812 VCC/GND]
                     [ESP32 GPIO13] --470ohms--> [Ruban SK6812 DATA]
```

## Vérifications avant mise en boîtier

- Tension MT3608 = 5.0 V (±0.1 V)
- Pas de court-circuit entre VCC et GND (multimètre en mode continuité)
- LED du TP4056 : rouge en charge, bleue quand pleine
- Le ruban réagit au GPIO (flasher un test simple au début)

## Premier test logiciel

Flasher [`code/lampe_bbq.ino`](code/lampe_bbq.ino) pour afficher un blanc chaud statique. Si le ruban s'allume en blanc chaud, le matériel est validé.

Pour l'intégration Home Assistant, passer à [`code/esphome.yaml`](code/esphome.yaml).

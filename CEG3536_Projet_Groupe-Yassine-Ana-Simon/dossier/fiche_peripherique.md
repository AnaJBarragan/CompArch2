# Fiche périphérique — CEG 3536, projet final

Une fiche par périphérique ou module matériel utilisé par le véhicule
(I2C2, SPI1, EXTI, TIM, ADC et DMA, USART, SysTick, DWT, extenseurs, LCD,
TouchPad, capteur environnemental, PIR, moteur et encodeurs). Les fiches
forment une annexe du rapport ; elles servent aussi d'aide-mémoire pendant la
démonstration.

## Identification

| Élément | Contenu |
|---|---|
| Périphérique ou module | I2C2  |
| Rôle dans le véhicule |Bus pour les extenseurs, le LCD, le TouchPad et le rétroéclairage  |
| Exigences et essais | E1–E5 et E8–E12  / T1–T5, T8 et T10 |
| Fichiers (C, assembleur) |i2c.c, i2c.h, ioexp.c, lcd.c, touchpad.c |
| Écrit par / validé par |Tous/Tous |
| Références | Manuel : RM0438 § I2C ; guide de plateforme : p.30-45 ; fiche technique : des composantes |

## Broches et horloges

| Signal | Broche | Mode, fonction alternative, tirage | Horloge activée (registre, bit) |
|---|---|---|---|
|Sortie PIR |  PB9|  EXTI9 - rising edge|RCC->  GPIOB |

## Registres configurés

| Registre | Champ | Valeur | Raison |
|---|---|---|---|
| Commande effacement| - |0x01 | vide l'écran|
|Commande allumage |B/C/D |0x0C |affichage allumé |


## Interruptions

| Source | Gestionnaire | Priorité | Ce que fait le gestionnaire | Durée mesurée (cycles) |
|---|---|---|---|---|
|PIR(EXTI9) |EXTI9_IRQHandler |'2' |pose le drapeu: pir_flag  |- |

## Interface logicielle

| Fonction | Effet | Bloquante ? | Appelée depuis |
|---|---|---|---|
| EXTI9_IRQHandler  |signale le front du PIR |Non | Interuption|
| exti_l4_init  | configure EXTI6 et EXTI9|oui|INIT |

## Vérification

| Vérification | Méthode (débogueur, télémétrie, essai hôte) | Valeur attendue | Valeur relevée | Preuve |
|---|---|---|---|---|
|Arrêt|Terminal|<100ms|Conforme|T6|

## Limites et points à surveiller

- Ce qui a été confirmé sur le matériel, et ce qui reste une hypothèse: les deux pages s'affichent et le rétroéclairage change de couleur.
- Comportement en cas de défaut (module absent, valeur hors plage): la commande `d`simule l'absence du LCD, R3 s'allume, puis l'écran se rétablit sans réinitialisation

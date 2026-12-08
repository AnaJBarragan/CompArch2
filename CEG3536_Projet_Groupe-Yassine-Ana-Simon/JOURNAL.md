# JOURNAL.md — Journal d'équipe, CEG 3536, projet final (automne 2026)

Équipe : `Ana Barragan Martinez`, `Simon Brown` et `Yassine Yandouzi` — Section : `A02` — Dépôt Git : `https://github.com/AnaJBarragan/CompArch2`
— Variante L4-A attribuée : `0` — Journal du laboratoire 3 : `../CEG3536_Lab3_Groupe-Yassine-Ana-Simon/JOURNAL.md`

# Partie I

## Partie I — Rôles et rotation

| Séance | Réalise | Valide | Pilote I²C écrit par chacun | Pilote SPI ou routine assembleur de chacun |
|---|---|---|---|---|
| Séance 1 |Ana:début du programme pour la partie 1 Simon:Début du rapport de laboratoire Yassine: Début du journal.md  |tous |- | -|
| Entre les séances |Yassine |Les test de la première parti du laboratoire on été effectué soit t1-t10 |aucun |aucun |
| Séance 2 |Tous |Tous |i2c.c, ioexp.c, lcd.c, touchpad.c |spi.c, env.c, somme.s, exti_l4.s |

## Partie I — Calculs préalables

| Grandeur | Formule | Valeur | Vérifiée par |
|---|---|---|---|
| Pas de l'horloge I²C | (PRESC + 1) / 4 MHz | 250ns| T1 |
| SCL bas / SCL haut | (SCLL + 1) × pas / (SCLH + 1) × pas |5µs/4µs | T1 |
| Fréquence SCL (avec les délais de synchronisation) |1/ (SCL bas + SCL haut) |100 kHz | T1 |
| `TIMINGR` retenu |PRESC=0, SCLDEL=4, SDADEL=2, SCLH=0x0F, SCLL=0x13 |0x00420F13 | T1 |
| Durée d'une écriture de deux octets de données | 27 bits / fréquence SCL |270µs | T1 (DWT) |
| Débit SPI      | PCLK2 / 2^(BR + 1) |1MHz | T7 |
| Pire cas de réécriture du LCD |32 caractères × (position+ caractère) × 1 tick |64 ticks | T3 |
| Transactions I²C par seconde au repos |1 sur TouchPad/s et 100 sur le commutateur | ≈101/s| T10 |

## Partie I — Relevés des modules

| Module | Relevé | Valeur | Preuve (fichier) |
|---|---|---|---|
| Bus I²C | Adresses trouvées par `i2c_scan`    |   0x38, 0x39, 0x3E, 0X5A, 0x2D |T1-TEST(t1-t18).pdf |
| Bus I²C | `GPIOF->IDR` bits 0 et 1 au repos ; `I2C2->ISR` après une transaction |4329235, 1,  1, 4294967290, 3, 68 (decimal) |T1-TEST(t1-t18).pdf |
| Extenseur des DEL | Octet écrit pour allumer Y1 seule ; R4 seule |    0x7F, 0xFE |T2-TEST(t1-t18).pdf |
| Extenseur des commutateurs | Octet lu au repos ; SW1 enfoncé ; SW8 enfoncé | 0x7F, 0xFE, 0xFF |T2-TEST(t1-t18).pdf |
| LCD | Octets de commande confirmés (fonction, allumage, effacement, mode) |0x01,0x06, 0x0C, 0x28| T3-TEST(t1-t18).pdf |
| Rétroéclairage | Registres rouge / vert / bleu confirmés | 0x01, 0x02, 0x03 |T3-TEST(t1-t18).pdf |
| TouchPad | Front actif de THI ; `0x5E` relu après `tp_init` ; deux seuils relus | 0x8C |T4-TEST(t1-t18).pdf  |
| Capteur environnemental | Identifiant lu ; page utilisée pour chaque registre |env_id = 97/0x61 |T7 - TEST(t1-t18).pdf |
| Capteur environnemental | Température / humidité / pression au repos ; écart avec le capteur analogique  |25.1 C / 1021.7hPa / 22,4%|T7 - TEST(t1-t18).pdf|
| PIR | Durée du niveau haut ; `pir_t_ms` de deux fronts successifs |1.4s | T6-TEST(t1-t18).pdf |

Table des touches (électrode → touche), relevée au débogueur :

| Électrode | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Touche |0|1|2|3|4|5|6|7|8|9|SHIFT|NEXT/BACK(<->) |

## Partie I — Essais hôte (E11)

| Plateforme | Compilateur et version | `test_evq` (réussis / échecs) | `test_tableau` (réussis / échecs) | Date et validation Git |
|---|---|---|---|---|
| Windows |gcc 16.2.0 (MinGW-w64)|9 / 0 |6 / 0 |24 novembre 2026 |
| Linux | 13.3.0 (ubuntu)| 9/0| 6/0|24 novembre 2026 |
| STM32 (cible) | arm-none-eabi-gcc | commande `q` :9/0 | commande `f` :6/0 | 24 novembre 2026|

Cas ajoutés à `tableau_test.c` (au-delà des 6 fournis) :

| Cas | Description | Résultat |
|---|---|---|
| 7 | MARCHE_ARRIÈRE en mode MANUEL | réussi |
| 8 |ARRÊT_ÉVÉNEMENT, cause DEFAUT | réussi |
| 9 | ARRÊT, cause FIN| réussi |
| 10 |PAGE_VERROU |  réussi|
| 11 |Mesure environnementale non valide | réussi |
| 12 |Température négative  | réussi |
| 13 | Vitesse à 4 chiffres | réussi |


## Partie I — Banc de `trame_xor8` (T9)

| Cas | Attendu | Obtenu | Verdict |
|---|---|---|---|
| Chaîne vide | 0x00 | 0x00 |réussi |
| « A » | 0x41 | 0x41 |réussi |
| « T,0 » | 0x48 |0x48 | réussi|
| « 123456789 » | 0x31 |0x31  |réussi |
| Octets 0x00 à 0xFF | 0x00 |0x00  | réussi|

## Partie I — Journal des séances

### Séance 1 — `17 novembre 2026` — réalise : `Ana, Simon, Yassine` / valide : `Ana, Simon, Yassine`
- Objectifs :Commencer le code pour la partie 1, début du journal.md et commencer le rapport de laboratoire
- Fait :  Code pour la partie 1, avancement dans le rapport de laboratoire et le journal
- Décisions (découpage, répartition du bus, format des lignes) :
- Difficultés et solutions :  On a eu de la difficulté à importer le projet dans STM32CubeIDE. On a réglé le problème en important les launch files d'un laboratoire précédent.
- Mesures : Aucune mesure cette séance
- Validations Git :  Ana, "Initial commit for project folder from the Brightspace Complement zip"

### Entre les séances — travail sur hôte
- Fait (tableau.c, test_tableau, fsm.c, lecture de l4a_defaut.c) :
- Validations Git :

### Séance 2 — `24 novembre 2026` — réalise : `Ana, Simon, Yassine` / valide : `Ana, Simon, Yassine`
- Objectifs :Démonstration de la partie I, devant l'assistant, commencer la partie II, continuer le journal d'équipe,  commencer le rapport de laboratoire, planifier la vidéo de présentation.
- Fait :Démonstration de la partie I devant le TA, Journal d'équipe mis à jour, Début du rapport de laboratoire
- Décisions : Poursuite sur le code de départ fourni (complément du projet) plutôt que substitution du code du laboratoire 3 
- Difficultés et solutions: Aucun compilateur C sur l'hôte Windows (Yassine)(gcc absent). Solution: installation de MSYS2/MinGW-w64 (gcc 16.2.0)
- Mesures (capteur, PIR, télémétrie, L4-A): Investigation du défaut TouchPad/I²C menée — symptôme, hypothèses classées, mesures au débogueur (`i2c_scan`, `GPIOF->IDR`, `I2C2->ISR`, relecture de `0x5E`, `thi_flag`)
- Validations Git :

## Partie I — Composante L4-A : diagnostic d'un défaut TouchPad/I²C

Variante : `<n>` — validation Git de la version défectueuse : — de la version corrigée :

1. Symptôme (attendu, observé, conditions de reproduction) : Quand on remplace tp_init() et tp_lire() par l4a_tp_init() et l4a_tp_lire() (en mettant L4A_ESSAI à 1 dans main.c), le TouchPad ne fonctionne pas correctement. Selon la variante, soit aucune touche n'est détectée, soit seulement quelques-unes, soit la mauvaise touche est rapportée.

2. Hypothèses, classées avant toute mesure :

| Rang | Hypothèse | Niveau (lignes et broches / adressage et protocole / configuration du composant / interruption et garde) | Ce qu'on observerait si elle était vraie |
|---|---|---|---|
| 1 |Mauvaise adresse I²C (pas sur 7 bits) | adressage et protocole |i2c_scan ne trouve pas le composant |
| 2 | Registre 0x5E mal écrit |configuration du composant |seulement quelques touches répondent |
| 3 |Octets d'état lus dans le mauvais ordre |lignes et broches (lecture) |la mauvaise touche est rapportée |

3. Mesures:

| Hypothèse visée | Mesure (registre, balayage, relecture, compteur) | Résultat | Preuve (fichier) |
|---|---|---|---|
|addresse |`i2c_scan` au démarrage |5 adresses trouvées incluant 0x5A |ligne --I,5,2D,38,39,3E,5A*09 (Putty) |
|0x5E | relecture du registre `0x5E` après `l4a_tp_init`|0x80 au lieu de 0x8C |  débugger |
|ordre |toucher les 12 électrodes une à une |aucune touche détectée |terminal |

4. Essai discriminant — prédiction écrite **avant** l'essai (21 novembre 2026 - 22h44) :
   - Si l'hypothèse 2 est vraie, la relecture du registre 0x5E après l'initialisation donnera une valeur différente de 0x8C (probablement 0x80). Si elle est fausse, on lira 0x8C.
   Résultat de l'essai : `0x5E` relu = `0x80`, donc l'hypothese 2 est confirmée.

5. Interprétation (hypothèses écartées, hypothèse retenue, pourquoi) :
    - Hypothèse 1 écartée: `i2c_scan` trouve bien l'adresse 0x5A.
    - Hypothèse 3 écartée: aucune touche n'est détectée du tout, donc électrode activé
    - Hypothèse 2 retenue: le registre de mise en service (0x5E) contient 0x80 au lieu de 0x8c
   

6. Correction et non-régression (les 12 touches, la garde Touch En) :
 remplacer service  de `0x80` par `0x8C` dans `l4a_defaut.c` (aucune variante donner par le professeur). Après correction, les 12 touches répondent correctement (codes 0 à 9, Shift, Next/Back) et la garde Touch En (« VERROU ») fonctionne.

7. Conclusion et limites (ce qui est démontré, ce qui est supposé, ce qui reste à vérifier) :
   le défaut de la variante 0 était la mauvaise valeur du registre de mise en service (0x5E = 0x80 →       aucune électrode activée).
   Limites : le signal I²C n'a pas été observé directement à l'oscilloscope

## Partie I — Table des états et des priorités (en vue du jalon J3)

 **ARRÊT** — C'est l'état de départ, le moteur est arrêté et la DEL rouge est allumée
 fixe. En premier, l'E-Stop est toujours prioritaire et il nous envoie en ARRÊT_URGENCE.
 Ensuite, un défaut (un module qui ne répond plus), le PIR qui détecte un mouvement ou le
 feu rouge (SW1) nous envoient en ARRÊT_ÉVÉNEMENT avec la bonne cause. Le bouton User fait
 démarrer le véhicule : en MARCHE_AVANT la première fois, puis en MARCHE_ARRIÈRE la fois
 suivante, en alternance. Le TouchPad et la consigne du potentiomètre ne changent pas
 l'état, ils mettent juste à jour des valeurs. Il y a un bip au moment de démarrer.
 
**MARCHE_AVANT** — Le moteur tourne en avant avec la rampe et la DEL verte est allumée.
 L'E-Stop est toujours prioritaire et nous envoie en ARRÊT_URGENCE. Un défaut, le PIR
 (obstacle) ou le feu rouge (SW1) nous envoient en ARRÊT_ÉVÉNEMENT avec la bonne cause. Le
 bouton User nous ramène à l'ARRÊT. Le reste (consigne, vitesse, TouchPad) ne change pas
 l'état, ça met seulement à jour les valeurs.
 
**MARCHE_ARRIÈRE** — C'est exactement comme MARCHE_AVANT, mais le moteur tourne en
 arrière et la DEL bleue est allumée.
 
**ARRÊT_URGENCE** — Le moteur est coupé, la DEL rouge clignote à 2 Hz et le buzzer sonne
 en continu. Le seul événement utile est le TouchPad pour acquitter, et seulement si le
 bouton E-Stop est relâché. Si on acquitte, on revient à l'ARRÊT. Le bouton User et le PIR
 sont ignorés.
 
**ARRÊT_ÉVÉNEMENT** — Le moteur est arrêté et la DEL allumée dépend de la cause (R1 pour
 le feu, R2 pour l'obstacle, R3 pour le défaut), le message sur l'écran LCD aussi. L'E-Stop
 nous envoie en ARRÊT_URGENCE. Si la cause disparaît (le feu repasse au vert avec SW1
 relâché, ou l'obstacle disparaît avec le PIR qui retombe), on repart en MARCHE_AVANT en
 mode autonome, ou on revient à l'ARRÊT en mode manuel. Pour un défaut, on acquitte avec le
 TouchPad et on revient à l'ARRÊT.

**Priorités des interruptions** — L'E-Stop a la priorité 0 parce que c'est la sécurité,
 il doit couper le moteur tout de suite. L'encodeur a la priorité 1 pour ne pas perdre de
 fronts (environ 4400 fronts par seconde). Le SysTick a la priorité 2 parce que c'est la
 base de temps du programme. Le PIR a aussi la priorité 2 parce que c'est un arrêt de
 sécurité, mais il est filtré sur 50 ms. Le THI a la priorité 3 parce que c'est juste une
 demande du TouchPad.

## Partie I — Tableau des essais (T1 à T10)

| Essai | Date | Résultat observé | Verdict | Preuve (fichier) |
|---|---|---|---|---|
| T1 Bus I²C et balayage |26 novembre 2026 |Après le reset, le terminal a affiché la ligne I,5,2D,38,39,3E,5A*09, donc les cinq adresses attendues ont bien été trouvées. La commande w a confirmé le débit entre 90 et 100 kHz, le NACK compté sur l'adresse libre et le bus resté libre après.   |Conforme aux attentes de laboratoire |TEST(t1-t18).pdf |
| T2 Extenseurs |26 novembre 2026 |Les huit DEL se sont allumées une à une et correspondent bien au tableau de la section 4.6. Vingt appuis sur SW1 ont donné exactement vingt événements dans le terminal, et deux commutateurs ensemble ont donné deux événements distincts  |Conforme aux attentes de laboratoire |TEST(t1-t18).pdf |
| T3 LCD et rétroéclairage |26 novembre 2026 |Les deux pages sont correctes, la page de conduite et la page des capteurs. Le rétroéclairage suit la couleur de la DEL de la carte, rouge, vert ou bleu, et clignote à 2 Hz en urgence. Aucun scintillement observé.  | Conforme aux attentes de laboratoire|TEST(t1-t18).pdf |
| T4 TouchPad et garde |26 novembre 2026 |Les douze touches ont donné les bons codes, de 0 à 9, Shift et Next/Back. Quand le TouchPad est verrouillé, ça affiche VERROU et ça ignore les touches. Maintenir une touche ne répète pas et deux touches ensemble sont ignorées.    | Conforme aux attentes de laboratoire|TEST(t1-t18).pdf |
| T5 Commandes du TouchPad |26 novembre 2026 |En marche, les touches 5, 9 et 0 ont plafonné la consigne à 50, 90 puis 100 pour cent. Next/Back change le mode seulement à l'arrêt et pas en marche. Un bip court se fait entendre à chaque touche acceptée.  | Conforme aux attentes de laboratoire| TEST(t1-t18).pdf|
| T6 PIR |26 novembre 2026 |En marche avant, passer la main au-dessus du capteur a arrêté le moteur en moins de 100 ms. La DEL R2 s'allume, des bips se font entendre et le message OBSTACLE s'affiche. Pas de reprise possible avant le retour du signal et l'acquittement par Fn.    | Conforme aux attentes de laboratoire|TEST(t1-t18).pdf |
| T7 Capteur environnemental | 26 novembre 2026| L'identifiant 0x61 a bien été lu. Les trois grandeurs sont plausibles et l'humidité monte partiallement quand on souffle sur le capteur.   |Conforme aux attentes de laboratoire |TEST(t1-t18).pdf |
| T8 Événements et priorités |26 novembre 2026 |En mode autonome, SW3 donne la limitation à 30 pour cent, SW1 le feu rouge, SW2 et SW1 ensemble l'obstacle qui est prioritaire, et SW4 la fin de trajet sans acquittement. En mode manuel, ces commutateurs ne font rien.    |Conforme aux attentes de laboratoire |TEST(t1-t18).pdf |
| T9 Télémétrie contrôlée |26 novembre 2026 |Télémétrie contrôlée : La commande x a retourné X,echecs=0 donc les cinq sommes de contrôle sont exactes. Le script a validé environ 150 trames en 30 secondes, toutes valides et aucune tronquée.  |Conforme aux attentes de laboratoire |TEST(t1-t18).pdf |
| T10 Robustesse et non-régression |26 novembre 2026 |La commande d a simulé le LCD absent pendant 2 secondes, les erreurs ont été comptées et la DEL R3 s'est allumée, puis l'écran s'est rétabli sans réinitialiser. Les autotests Q,echecs=0 et F,echecs=0 passent et ticks_perdus reste à zéro  |Conforme aux attentes de laboratoire | TEST(t1-t18).pdf|

# Partie II

## Partie II — Rôles et rotation

| Période | Réalise | Valide | Module sans matériel de chacun | Routine assembleur ou intégration de chacun |
|---|---|---|---|---|
| Entre les séances 1 et 2 (prise en main de l'outil) |Tous | Tous|-|-|
| Séance 2 (24 ) |Ana, Simon, Yassine |Tous |trajet.c (Ana), regul.c (Yassine), surv.c/essaie.c (Simon) |crit.s (Ana), evq.c (Yassine), fsm.c (Simon), everything was pushed using ANA computer. |
| Entre les séances 2 et 3 |Réglage du régulateur sur le banc (Yassine), surveillances et mode essai T15-T16 (Simon)|Rafale `e`, `crit_max_cycles` et T11 (Ana), automate sur la cible, commande `g` (Simon), rejeu sur la cible, commande `j` (Yassine) |essaie (t10-t18)- Yassine |aucun |
| Séance 3 et Démonstration finale  (1er )|Yassine, Ana, Simon |Tous|S3 trajet autonome et S4 capteurs (Simon), journal.md (Yassine) |S1 initialisation et S5 défauts et priorités (Ana), S2 conduite manuelle (Simon) | |


## Partie II — Calculs préalables

| Grandeur | Formule | Valeur | Vérifiée par |
|---|---|---|---|
| Fronts par fenêtre à 100 tr/min | 100 × 748 / 600 |≈124,7 fronts | T14 |
| Résolution de la vitesse à 100 tr/min | 1 front / fronts par fenêtre |≈0,8% | T14 |
| Constante Q16.16 de la fenêtre de 100 ms | 600 × 65 536 / 748, arrondie |52 569 | banc du lab. 3 |
| Fronts du trajet de référence | 105 × 748 |78 540 fronts | T13 |
| Durée prévue du trajet de référence | somme des tours / (tr/min / 60) |≈35,6s | T13 |
| Commande initiale du régulateur à 150 tr/min | 150 × 100 / 340 |44% | T14 |
| Durée de masquage admise | 200 cycles / 4 MHz |50 µs | T11 |
| Occupation de la file au pire cas prévu |rafale `e`:40 événements |32 | T11 |

## Partie II — Automate (L5-B)

| Date | Version de la table (somme) | Résultat du vérificateur | Erreurs et contre-exemples | Correction |
|---|---|---|---|---|
|1 decembre 2026 |`automate.json` -F860101E | OK: 0 erreur, 0 avis | RESULTAT: OK-0 erreur (7 états, 10 entrées, 12 invariants) |Aucun |-|

Invariants imposés et ajoutés par l'équipe :
|---|---|---|---|
| I1(imposé): moteur pas autorisé dans INIT, PRÊT, ARRÊT_ÉVÉNEMENT, ARRÊT_URGENCE et DÉFAUT |sortie | Aucun état d'arrêt ne doit faire tourner le moteur| OK |
| I2 (imposé): aucune transition d'un état d'arrêt ou de défaut vers MANUEL ou AUTONOME | interdit | La reprise passe toujours par PRÊT |OK|
| I3 (imposé): on quitte un arrêt pour PRÊT seulement par un acquittement | interdit | Aucune reprise automatique (E9| OK |
| I4(imposé): E-Stop mène à ARRÊT_URGENCE depuis tous les états | toujours | L'arrêt d'urgence est prioritaire partout | OK |
| I5 (imposé): pas de transition directe entre MANUEL et AUTONOME | interdit | Changement de sens seulement en passant par PRÊT| OK |
| I6(imposé, priorités): un défaut l'emporte sur tout sauf E-Stop | toujours | Ordre de priorité de la section 4.6 | OK |
| I7(imposé, priorités) : ARRÊT_URGENCE n'est jamais remplacé par un état moins prioritaire | interdit | Ordre de priorité de la section 4.6 | OK |
| I8 (imposé, priorités): un défaut n'est jamais masqué par un arrêt sur un événement | interdit | Ordre de priorité de la section 4.6 | OK|
| I9(équipe): alarme d'urgence implique moteur coupé | sortie |sorties coherent | OK|

Version fautive conservée : fichier `hote/automate/automate_fautif.json`, validation Git `5d27d2f`, contre-exemple :

| Invariant | Type | Pourquoi | Résultat |
|---|---|---|---|
| 'moteur autorisé' faux dans INIT, PRÊT, ARRÊT_ÉVÉNEMENT, ARRÊT_URGENCE |sortie |sécurité : aucun état d'arrêt/défaut n'actionne la propulsion | Ok|
|Aucune transition d'un arrêt/défaut vers MANUEL ou AUTONOME|interdit|la reprise passe toujours par PRÊT, après acquittement|OK|
| E-Stop mène à ARRÊT_URGENCE depuis tous les états| toujours|l'arrêt d'urgence est prioritaire partout|OK|
|Un changement de sens ne se fait que via EN|interdit|règle du laboratoire 2 (CCR1 = 0 avant de changer de sens)|OK|
|Entrées traitées par priorité|---|un seul événement retenu quand plusieurs sont simultanés|OK|
|Depuis tout état accessible, PRÊT reste atteignable|retour|le véhicule ne reste jamais bloqué|OK|

Correspondance entre les événements de la file et les entrées du modèle
(traduction faite dans `fsm.c`) :

| Événement, garde | Entrée du modèle |
|---|---|
|EV_ESTOP  |E-STOP  |
| EV_USER | BOUTON |
| EV_TOUCHE (Fn) | ACQUIT |
| EV_TOUCHE (Next/Back), en PRÊT | MODE |
| EV_PIR / EV_COMMUT SW2 | OBSTACLE |
| EV_COMMUT SW1 | FEU ROUGE |
| EV_COMMUT SW3 / humidité > seuil | LIMITATION |
| EV_COMMUT SW4 / trajet_fini() | FIN |
| EV_COMMUT SW5 / module muet / surv_code() | DEFAUT |
| EV_THERMIQUE (SURV_THERM_ARRET) | THERMIQUE |
| EV_ESSAI | ESSAI |

Comparaison des traces (au moins trois séquences) :

| Séquence | Pas | Hôte Windows | Hôte Linux | Cible (commande `g`) |
|---|---|---|---|---|
|sequence1 |10 |OK (11 lignes identiques)  |OK(11 lignes identiques)  |G,echecs=0,somme=F860101E |
| sequence2| 12| OK (13 lignes identiques) |OK(13 lignes identiques)  |G,echecs=0,somme=F860101E |
|sequence3 | 14|OK (15 lignes identiques)  |OK(15 lignes identiques)  |G,echecs=0,somme=F860101E |

## Partie II — File d'événements et sections critiques (L5-A)

| Question | Réponse de l'équipe | Preuve |
|---|---|---|
| Producteurs (gestionnaires) et consommateur | producteur:gestionnaires EXTI2 (E-Stop), EXTI9 (PIR), consomateur:a boucle principale (User, Touch En, commutateurs, télémétrie, potentiomètre, EXTI15 |`evq.c` |
| Instructions placées dans la section critique | On touche juste aux indices de la file, au compteur et aux cases. On lit aussi le DWT pour mesurer le temps. Pas d'appel de fonction, pas de boucle, et on ne touche pas aux périphériques. |evq.c |
| Politique de débordement retenue, et pourquoi |Quand la file est pleine, le plus vieux element de la file et ecraser pour liberer de la place. En effet, l'objectif est de garder l'element de l'espace dans la file pour l'evenement le plus ancien.| evq.c - l5-d|
| Mécanisme de garantie pour E-Stop et défaut |Une reserve de 8 case sauvegarde les evenements prioritaires (EV_STOP) pour eviter l'ecrasement lors d'un debordement. La reserve est lu avant la file principale.  |evq.c |
| `crit_autotest` (commande `c`) : cas réussis | 5 cas réussis, 0 échec|T11, 'crit_test.c' |
| `crit_max_cycles` relevé (repos, scénario S3, rafale) |repos = 52 ; s3=54 ; rafale=42  | télémetrie|
| `evq_max` relevé (repos, scénario S3, rafale) |Lors d'un évenement et au repos la file ne dépasse pas 2 événement |télémetrie |
| Rafale `e` : événements acceptés, refusés, consommés |L acommande 'e' injecte 40 évenement. La file fonctionne correctement aprés la rafale. |T11 |
| Délai de E-Stop pendant une rafale |Moins de 1ms (aucun oscilloscope) |T11 |

## Partie II — Réglage du régulateur

Consigner chaque essai, y compris ceux qui échouent : c'est la justification
des gains retenus.

| Essai | Kp (Q8) | Ki (Q8) | Consigne (tr/min) | Vitesse à 2 s | Erreur (%) | Dépassement | Observation |
|---|---|---|---|---|---|---|---|
| 1 | 26 | 26 | 150 | 149,6 | −0,3 | 0,0 % | Démarre à 44 % en boucle ouverte, puis converge |
| 1 | 26 | 26 | 250 | 250,2 | +0,1 | 0,4 % | Accélération limitée par la rampe |
| 1 | 26 | 26 | 100 | 99,6 | −0,4 | 18,8 % (sous) | Descend à 81tour/min après la baisse, revient avant 2s |
| 1 | 26 | 26 | 200 | 200,2 | +0,1 | 0,3 % | Les quatre segments sont dans ±10 % |
| 2 | 13 | 13 | 150 | 145,9 | −2,7 | 0,0 % | Plus lent, erreur plus grande |
| 2 | 13 | 13 | 250 | 247,9 | −0,8 | 0,0 % | |
| 2 | 13 | 13 | 100 | 102,5 | +2,5 | 0,0 % | Pas de creux à la baisse |
| 2 | 13 | 13 | 200 | 197,1 | −1,4 | 0,0 % | Conforme, mais moins précis que l'essai 1 |

Gains retenus : Kp = `…`, Ki = `…` — raison :

## Partie II — Relevés de la partie II

| Essai | Relevé | Valeur | Preuve (fichier) |
|---|---|---|---|
| T13 | Distance aux changements de segment (20, 60, 75) et à la fin (105)|Trajet : S2/4 à D 026,x, S3/4 à D 062,x, S4/4 à D 08x,x, | TEST(t1-t18).pdf|
| T13 | Reprise après un arrêt au feu rouge : distance avant / après |Arrêt pendant S2 (lumiere rouge), puis reprise à la position d'avant |TEST(t1-t18).pdf |
| T14 | Erreur 2 s après chaque changement de consigne (quatre segments) |Dans ±10 % sur les quatre segments|TEST(t1-t18).pdf |
| T14 | Plafond abaissé pendant S2 : commande et vitesse |La vitesse redescend jusqu'au plafond  (voir video) | TEST(t1-t18).pdf|
| T15 | Délai entre la commande `s` et l'état DÉFAUT |Plus de 500 ms, comme prévu. Délai exact  |TEST(t1-t18).pdf |
| T15 | Délai entre la commande `n` et l'état DÉFAUT |Plus de 1 s, comme prévu |TEST(t1-t18).pdf |
| T16 | Limitation à 42,0 °C ; arrêt à 52,0 °C ; sortie à 25,1°C |Commande `1` : limitation (DEL Y1). Commande `2` : ARRÊT_ÉVÉNEMENT |TEST(t1-t18).pdf |
| T18 | Initialisation : durée de INIT, ressources vérifiées |INIT(état 5) de 237 à 837 ms, PRÊT(état 0) à 1038 ms, donc environ 0,8s |TEST(t1-t18).pdf |
| T18 | Démarrage avec un module absent (commande `d`) |D,ok` INIT ; `E,1047,12,62`(EV_DEFAUT, 62 = 0x3E, LCD muet), puis état DÉFAUT(6) à 1238 ms |TEST(t1-t18).pdf |

## Partie II — Portage (L5-C)

| | Windows x86-64 | Linux x86-64 | STM32 |
|---|---|---|---|
| Compilateur et version |gcc 16.2.0 (MSYS2 / MinGW-w64) |gcc 13.3.0 (Ubuntu) |arm-none-eabi-gcc (STM32CubeIDE 2.2.0) |
| Options |`-std=gnu11 -Wall -Wextra -O0 -g` | `-std=gnu11 -Wall -Wextra -O0 -g`|`-mcpu=cortex-m33 -mthumb -mfpu=fpv5-sp-d16 -mfloat-abi=hard -std=gnu11 -Og -Wall -Wextra` |
| Tailles : `int`, `long`, pointeur, `size_t` | 32, 32, 64, 64 bits| 32, 64, 64, 64 bits|32, 32, 32, 32 bits |
| Fichiers remplacés (couche d'adaptation) |`crit.s`-> `crit_hote.c` |Même chose que Windows |Aucun |
| `test_evq` / `test_tableau` | 9 / 0 ; 6 / 0 (24 nov)|9 / 0 ; 6 / 0 (24 nov) |commande `q` : 9 / 0 ; commande `f` : `F,echecs=0` (24 nov.) |
| `test_trajet` / `test_regul` / `test_surv` |- |- |Aucun essais séparé|
| `test_automate` (traces) | -|- | commande `g`|
| Rejeu de la trace du scénario `…` |- | -| commande `j`|
| Rejeu de la trace du scénario `…` | -| -|commande `j` |

Différences observées et explication :
- Le régulateur, le trajet et les surveillances calculent en entiers
  seulement, sans `float`. Les mêmes entrées donnent donc exactement les
  mêmes décisions sur les trois plateformes. Le rejeu le vérifie par
   `somme` affichée à la fin.
-Limites du portage : sur hôte, la trace est rejouée sans temps réel. Les
  essais sur hôte ne montrent donc ni les interruptions, ni la concurrence
  dans la file, ni le délai de E-Stop, ni le bus I²C et le SPI. Ces points
  sont vérifiés seulement sur la cible (commandes `c` et `e`, essais T1 à
  T18).

  
## Partie II — Décision collective et désaccord (L5-D)

Décision technique prise en équipe :

| Élément | Contenu |
|---|---|
| Question à trancher | La fenêtre de mesure de la vitesse passe de 250 ms à 100 ms pour le régulateur. Comment convertir les fronts en tr/min?|
| Options envisagées |1. Changer la constante de la routine assembleur `enc_fronts_vers_rpm_q16` (doubler) ; 2. Garder la routine du lab3 telle quelle et multiplier son résultat par 5/2 en C |
| Critères |Ne pas briser la routine du lab. 3 ni son banc |
| Choix et raison |Option 2: 21 028×5/2=52 570, donc un écart de +0,002 % seulement avec 52 569 |
| Résultat observé après coup |La vitesse affichée suit la consigne et l'erreur reste dans ±10 % sur les quatre segments (T14). |

Désaccord (scénario de `dossier/scenario_desaccord.md`) :

| Élément | Contenu |
|---|---|
| Objet du désaccord |À trois jour de la démonstration, la file d'évenement déborde pendant la rafale de la commande E, causant un évenement par default à être perdu. Deux solution s'offre à nous pour régler le problème. La pemière solution implique de rejeter le nouvel évenement avec une mémorisation à part. La seconde solution implique d'écraser l'évenement le plus ancien afin de toujours garder la file avec les évenement les plus recent. |
| Position de chacun | Première position : Ana et Simon:  La seconde solution est plus appréciable, la file garde les élements les plus récent, sans jamais écraserun évenement prioritaire. En effet, l'état sera à jours et le fsm.c ne mémorisera plus de données inutile. Cependant, les élement evq_push et les tests doivent être modifiés en conséquence.---Seconde position:  Yassine: La premiere solution est plus appréciable la file du laboratoire 3 reste inchangée). En effet, nous pouvons seulement changer evq.c. Cela serait un petit changement qui nous évite d'avoir des problèemes plus conséquent juste avant la démonstration. Les évenement E-STOP sont mémoriser dans les drapeu. Cependant, les évenement ordinaire peuvent possiblement être perdu lors de la saturation.  |
| Démarche suivie |Nous avons commencé par avoir chacun des deux cote explique la situation et sont opinion. Par la suite, nous avons choisi la sécurité (évenemnt prioritaire)(E9), le temps réel qui aucun acces au bus lors d'une interuption(thick_perdu = 0) et la conservabilité de fsm.c. Afin de nous départagé, nous avons relue E9 et E14 et fai tune estimation sur la difficulté de réecrire test_evq.|
| Issue |Nous avons choisi la seconde option poru notre laboratoire. En effet, la première option nous protège seulement des évenements prioritaires (E-STOP). Cependant, le critère E9 nous demande de prendre en considération la détection d'objet et le feu rouge aussi. En utilisant la première solution, nous somme a risque de perdre certaine valeur essentiel pour notre critère 9. La seconde option nous assure que notre système prend en compte les obstacles et les feux rouges. En effet, en gardant toujours les évenements les plus récents. En somme, les critères de laboratoire nous ont permis de prendre une décision éclairer pour le futur de notre laboratoire   |

## Partie II — Échéancier et écarts (L5-D)

Échéancier complet (jalons et tâches) : `dossier/echeancier.md`. Dates réalisées tirées de l'historique Git
(branche Ana pour le code, branche main pour le journal, les essais et le dossier).

| Jalon | Prévu (énoncé) | Réalisé | Écart | Cause / mesure prise |
|---|---|---|---|---|
| Séance 1 : pilotes I²C, extenseurs, LCD, TouchPad | 17 nov. | 17 nov. (68fb55d) | 0 | — |
| Démonstration intermédiaire (partie I) | 24 nov. | 24 nov. (f62e774, 63a7001) | 0 | — |
| J3 : automate vérifié, C généré, contre-exemple | 27 nov. | 25 nov. (5d27d2f) | 2 jours d'avance | Code de la partie II intégré d'un bloc le 25 nov. |
| Code de la partie II (E13 à E22) et rejeu L5-C | séance 3 (1er déc.) | 25 nov. (b1d488a à 1e532f6) | 6 jours d'avance | Modules écrits entre les séances 2 et 3 |
| Séance 3 : essais sur la carte, corrections, tournage | 1er déc. | 1er déc. (63fcb32) | 0 | Écarts trouvés sur la carte corrigés le jour même |
| Démonstration finale (A02) | 8 déc. | 1er déc. | 7 jours d'avance | Véhicule complet prêt à la séance 3; vidéo tournée le même jour |
| Essais T1 à T18 et preuves | avant la remise | 1er déc. (c48c54e) | — | — |
| Dossier (fiche périphérique, références réglementaires, fiches techniques) | 9 déc. | 4 déc. (7d57675, ed5eaff, c02ebdc) | 5 jours d'avance | — |
| Rapport, vidéo, bilans | 9 déc., 23 h 59 | 9 déc. | 0 | Montage de la vidéo terminé le 8 déc. |

## Partie II — Séances

### Séance 2 — date : `24 nov`

- Objectifs : après la démonstration de la partie I, commencer la partie II.  Prendre en main `automate.py` sur `exemple.json` et se répartir les modules sans matériel
- Réalisé : erreur volontaire de `exemple.json` corrigée, répartition des modules (tableau des rôles), début de `automate.json
- Problèmes rencontrés, hypothèses, essais : il a fallu d'abord comprendre le
  format JSON et les types d'invariants de l'outil avant d'écrire notre table
- Validations Git (auteur, identifiant, objet) :Ana, `f62e774`, pilotes de
  la partie I ; Ana, `63a7001`, sorties du terminal ; Yassine, `b6d397b`,
  mise à jour du journal.
- À faire avant la séance 3 : modules sans matériel et leurs essais hôte

### Entre les séances 2 et 3

- Réalisé :`crit.s` et file avec réserve prioritaire ; `trajet.c`, `regul.c`, `surv.c`,
  `essai.c` et leurs essais hôte ; `fsm.c` sur le code généré, état INIT,
  fenêtre de 100 ms
- Validations Git :Ana, 25 novembre, `5d27d2f`, `b1d488a`
, `a896c06` (trajet, régulateur, surveillances,
  mode essai), `cb90492` (fsm, INIT, télémétrie), `1e532f6` (Ana est la personne qui a publier le code sur G)itHub
 

### Séance 3 — date : `1er dec`

- Objectifs : intégration sur le banc, essais T11 à T18, réglage du
  régulateur
- Réalisé : essaie T11-T18
- Problèmes rencontrés, hypothèses, essais : Erreur sur une des cartes physisques en laboratoire lors de la prise de temperature. Nous avons du changer de carte afin de pouvoir prendre les bon essais.
- À faire avant la démonstration finale : regler le probleme de temperature et finir tous les essaie pour ce laboratoire.

### Démonstration finale — date : `1er dec

- Scénarios S1 à S5 : résultat de chacun
- Questions posées et réponses à approfondir dans le rapport :

## Vidéo de présentation (énoncé, section 7.2)

Durée visée : 7 à 10 minutes. Filmer les scénarios dès qu'ils fonctionnent, sans attendre la veille de la remise.

| Séquence | Durée prévue | Qui parle | Ce qui est montré (véhicule, afficheur, télémétrie, code) | Tournée le |
|---|---|---|---|---|
| Présentation de l'équipe, du véhicule et de l'architecture | 1 min (réel : 1 min 11, 0:04–1:15) | Ana : se présente (sections critiques et file), puis fait le tour du véhicule (Nucleo L552 sur la plateforme, moteur et encodeur, potentiomètre, TouchPad et bouton User, huit commutateurs qui simulent la route, PIR, E-Stop). Simon : se présente (régulateur de vitesse), puis explique comment lire l'afficheur (état en ligne 1, commande et vitesse en ligne 2) et le panneau de télémétrie. Yassine : architecture en deux couches et deux langages (assembleur en bas, pilotes I²C et SPI en C sur les registres avec CMSIS, application en C sans accès au matériel, testée aussi sur l'ordinateur). | Diapositives 1 à 5 : titre, équipe, photo annotée du véhicule, schéma des deux couches avec les noms de fichiers, légende de l'afficheur, des DEL et de la télémétrie | Photos : 1er déc. 2026 ; voix : 4 au 7 déc. 2026 |
| Démonstration : conduite manuelle, trajet autonome, arrêt et reprise, E-Stop, défaut injecté | 4 min (réel : 4 min 05, 1:15–5:20) | Simon : conduite manuelle (NRST et INIT, TouchPad en VERROU puis Touch En, marche avant à 362 tr/min, plafonds 50 / 20 / 100 %, marche arrière à 374 tr/min) et trajet autonome (Next, segment 1 à 150 tr/min, segment 2 après 20 tours, changement sur la distance et non sur le temps, segments 3 et 4, fin à 105 tours). Yassine : E-Stop à pleine vitesse puis Fn sans redémarrage ; SW6, trajet en marche arrière, E-Stop pendant le trajet et reprise à 20 tours au segment 2 ; défaut injecté (balayage du bus I²C au démarrage, mode essai SW7, commande `s` → DÉFAUT 3, moteur coupé, NRST). Ana : feu rouge SW1 et obstacle SW2 (Fn refusé tant que la cause est présente, puis Fn et User) ; limitation SW3 à 30 % (DEL Y1) ; SW8 pour les pages capteurs et trajet ; protection thermique en mode essai (`1` 42 °C limitation, `2` 52 °C arrêt thermique, `3` retour, acquittement) ; PIR réel (arrêt OBSTACLE qui coupe la commande en quelques millisecondes, acquittement refusé) et DÉFAUT 5 prioritaire sur l'obstacle. | Quatre prises continues à vitesse réelle (n°4, 5, 3 et 6) : véhicule, afficheur, DEL, terminal série (prise n°3), panneau de télémétrie synchronisé tiré de `hote/s1.log`, bandeaux « VALEUR INJECTÉE » | 1er déc. 2026 (STE 2061) ; voix : 4 au 7 déc. 2026 |
| Explication technique du membre A : `Ana — sections critiques et file d'événements (L5-A)` | 1 min 30 (réel : 1 min 22, 5:20–6:42) | Ana : accès concurrents entre les interruptions (E-Stop, PIR) et la boucle principale ; `crit.s` en assembleur (`crit_entrer` sauvegarde PRIMASK puis masque, `crit_sortir` remet la valeur sauvegardée, sections imbriquables) ; masquage mesuré à 109 cycles au pire au banc, sous la borne de 200 ; `evq.c` en anneau de 32 cases à temps constant, écrasement du plus ancien événement ordinaire, réserve de 8 cases pour E-Stop et défaut, PIR gardé par un drapeau ; limite : 8 événements ordinaires perdus sur 40 en rafale. | Diapositives 10 à 12 : extraits de `crit.s` et de `evq.c` (commit 63fcb32), mesures | Voix : 4 au 7 déc. 2026 |
| Explication technique du membre B : `Yassine — automate vérifié et contre-exemple (L5-B)` | 1 min 30 (réel : 1 min 03, 6:42–7:45) | Yassine : `automate.json` (états, entrées classées par priorité, E-Stop en premier) ; le vérificateur explore les 70 couples état-entrée (déterminisme, complétude, 12 invariants dont 4 ajoutés par l'équipe) ; contre-exemple sur une version fautive de la table (INIT_OK, THERMIQUE, USER_MAN : redémarrage sans Fn, invariant I2 violé), correction et rapport OK ; C généré jamais modifié à la main et régénéré à l'identique ; `fsm.c` appelle `automate_transition` ; mêmes traces pour le modèle et le code ; limite : on vérifie le modèle, pas les délais réels. | Diapositives 13 à 15 : rapport du vérificateur, contre-exemple, code généré et `fsm.c` | Voix : 4 au 7 déc. 2026 |
| Explication technique du membre C : `Simon — régulateur de vitesse PI et réglage` | 1 min 30 (réel : 1 min 10, 7:45–8:55) | Simon : PI incrémental en virgule fixe toutes les 100 ms, borner la commande borne l'intégrale (anti-emballement) ; vitesse = fronts × 600 / 748 sur 100 ms ; télémétrie du trajet filmé : erreur à 2 s entre −1,3 et +1,1 % pour une tolérance de 10 % ; Kp = Ki = 26/256, point de départ de l'énoncé gardé ; limites : creux sous la consigne à la descente, charge du banc constante. | Diapositives 16 à 18 : extrait de `regul.c`, graphique consigne et vitesse de la prise n°5, réglage et limites | Voix : 4 au 7 déc. 2026 |
| Bilan : limites, ce qui serait fait autrement | 1 min (réel : 52 s, 8:55–9:47) | Ana : limites du banc (fixe, charge constante, ni pente ni virage ; route, feux et obstacles simulés ; le PIR détecte un mouvement, pas une distance). Simon : E-Stop logiciel (moins de 0,1 ms au pire) alors qu'un vrai véhicule exige un arrêt matériel ; surchauffe testée seulement avec des valeurs injectées. Yassine : ce que nous ferions autrement (planifier dès le départ avec la matrice exigences-essais, se réunir plus souvent avec des rôles clairs, chercher tôt des tutoriels sur la STM32). | Diapositives 19 et 20 | Voix : 4 au 7 déc. 2026 |

Durée finale : `…` — fichier ou lien : `…` — outils de montage : `…`

## Sources et outils

| Source ou outil | Usage |
|---|---|
| Compléments du laboratoire 4 et du projet |Projet de départ: squelettes des pilotes et des modules, `lab4.h`, `projet.h`, `bme680_comp.c`, `l4a_defaut.c`, `crit_hote.c`, programmes d'essai hôte, `telemetrie.py`|
| Outil `automate.py` | verification de 'automate.json': génération de `automate_gen.c` et `automate_gen.h`, comparaison des traces |
| Corrigé du laboratoire 3 (le cas échéant) |réutilisation fournie dans le complément |
| Fiches techniques, manuel |Manuel Zhu, 4e éd. |
| Outils d'IA générative (outil, version, usage) ou « aucun usage » |Claude: Explain what is necessary to do in this lab to asnwer all recquirements? Explain to me all the necessary steps to take in the debug session in order to measure the right test? |

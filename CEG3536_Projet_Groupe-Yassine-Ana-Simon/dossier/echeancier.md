# Échéancier du projet — CEG 3536, automne 2026 (composante L5-D)

Équipe : `Ana Barragan Martinez`, `Simon Brown` et `Yassine Yandouzi` — Section : `A02`

L'échéancier a été établi au jalon J1 et se met à jour à chaque laboratoire.
La colonne « prévue » ne se réécrit pas après coup : l'écart entre la date
prévue et la date réalisée est une information, pas une faute.

Dates réalisées tirées de l'historique Git du dépôt `https://github.com/AnaJBarragan/CompArch2`
(branche Ana pour le code, branche main pour le journal, les essais et le dossier).

## Jalons et démonstrations

| Jalon | Contenu | Date prévue | Date réalisée | Écart (jours) | Cause de l'écart | Mesure prise |
|---|---|---|---|---|---|---|
| J1 | (selon l'énoncé du laboratoire 1) | voir journal du laboratoire 1 | voir journal du laboratoire 1 | — | — | — |
| J2 | (selon l'énoncé du laboratoire 3) | voir journal du laboratoire 3 | 3 nov. (commit 93429e1) | — | — | — |
| Remise du laboratoire 3 | Démonstration à l'auxiliaire | voir journal du laboratoire 3 | 3 nov. (commit e0b43be) | — | — | — |
| Séance 1 du projet | Pilotes I²C, extenseurs, LCD, TouchPad | 17 / 20 nov. | 17 nov. (68fb55d; journal de la séance 1) | 0 | — | — |
| Démonstration intermédiaire | Partie I | 24 / 27 nov. | 24 nov. (f62e774, 63a7001; journal de la séance 2) | 0 | — | — |
| J3 | Automate vérifié, C généré compilé sur hôte, contre-exemple | 27 nov. | 25 nov. (5d27d2f) | −2 (avance) | Code de la partie II intégré d'un bloc le 25 nov. | — |
| Séance 3 du projet | Intégration de la partie II | 1er / 4 déc. | Code intégré le 25 nov. (b1d488a à 1e532f6); essais sur la carte et corrections le 1er déc. (63fcb32) | −6 pour le code (avance) | Modules écrits entre les séances 2 et 3 | Essais sur la carte gardés pour la séance 3 |
| Démonstration finale | Scénarios S1 à S5 | 8 déc. (A02) | 1er déc. | −7 (avance) | Véhicule complet prêt à la séance 3 | Vidéo tournée le même jour |
| Rapport final | Archive, bilans individuels, évaluations | 9 déc., 23 h 59 | 9 déc. | 0 | — | — |
| Vidéo de présentation | 7 à 10 minutes, 20 % de la note du projet (énoncé, section 7.2) | 9 déc., 23 h 59 | Tournage le 1er déc., montage terminé le 8 déc. | 0 | — | — |

## Tâches de la partie II

| Tâche | Exigences | Responsable | Valide | Début prévu | Fin prévue | Fin réalisée | État |
|---|---|---|---|---|---|---|---|
| Prise en main de l'outil d'automate | E15 | Équipe | Tous | 24 nov. | 27 nov. (J3) | 25 nov. | Fait |
| Table `automate.json`, invariants, séquences | E15 | Équipe | Tous | 24 nov. | 27 nov. (J3) | 25 nov. (5d27d2f) | Fait : 12 invariants OK, contre-exemple sur `automate_fautif.json` |
| `trajet.c` et essais hôte | E16 | Ana | Tous | 24 nov. | 1er déc. | 25 nov. (a896c06); course libre comptée le 1er déc. (63fcb32) | Fait |
| `regul.c` et essais hôte | E17 | Yassine | Tous | 24 nov. | 1er déc. | 25 nov. (a896c06) | Fait |
| `surv.c`, `essai.c` et essais hôte | E18 à E20 | Simon | Tous | 24 nov. | 1er déc. | 25 nov. (a896c06) | Fait |
| `crit.s`, file protégée, `evq_max` | E13, E14 | Ana (`crit.s`), Yassine (`evq.c`) | Tous | 24 nov. | 1er déc. | 25 nov. (b1d488a); E-Stop et PIR garantis le 1er déc. (63fcb32) | Fait |
| Migration de `fsm.c` vers le code généré | E15, E22 | Simon | Tous | 24 nov. | 1er déc. | 25 nov. (cb90492); INIT revérifiée le 1er déc. (63fcb32) | Fait |
| Fenêtre de 100 ms, distance, page de trajet | E16 | Équipe | Tous | 24 nov. | 1er déc. | 25 nov. (cb90492) | Fait |
| Réglage du régulateur sur le banc | E17 | Yassine | Tous | 1er déc. | 1er déc. | 1er déc. | Gains de départ Kp = Ki = 26/256 conservés |
| Télémétrie étendue, traces des scénarios | E21 | Équipe | Tous | 24 nov. | 1er déc. | 25 nov. (cb90492); traces du banc et des prises filmées le 1er déc. (63fcb32, `hote/s1.log`) | Fait |
| Portage : essais et rejeu sur Windows et Linux | L5-C | Équipe | Tous | 24 nov. | 1er déc. | 25 nov. (1e532f6) | Fait (tableau comparatif du journal) |
| Matrice exigences-essais-preuves | L5-D | Équipe | Tous | 17 nov. | 1er déc. | 1er déc. (`Projet-TEST(T1-T18).pdf`, c48c54e) | Dans le rapport (annexe B) |
| Vidéo : plan, tournage des scénarios, explications de chaque membre, montage | Partie G | Ana | Tous | 1er déc. | 9 déc. | 8 déc. | Fait : 9 min 47 s |
| Rapport final | — | Tous | Tous | 24 nov. | 9 déc. | 9 déc. | Fait |

## Bilan de l'échéancier

- Écart le plus important et sa cause : le code de la partie II a été intégré le 25 novembre, six jours avant la séance 3,
  et la démonstration finale a eu lieu le 1er décembre, une semaine avant la date prévue pour A02.
- Ce que l'équipe a changé en cours de route : les essais sur la carte, les corrections (commit 63fcb32) et le tournage
  de la vidéo ont été regroupés le 1er décembre; les essais T1 à T18 et le dossier ont été terminés ensuite (1er et 4 déc.).
- Ce que l'équipe planifierait autrement : remplir cet échéancier et la matrice exigences-essais-preuves dès la première
  semaine, et faire pousser à chaque membre ses propres modules plutôt que d'intégrer d'un bloc sur un seul poste.

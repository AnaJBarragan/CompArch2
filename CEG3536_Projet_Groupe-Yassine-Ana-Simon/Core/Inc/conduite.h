/* ---------------------------------------------------------------------------
 * conduite.h — conduite du trajet en mode AUTONOME (CEG 3536, projet final,
 *              E16, E17) — ajout de l'équipe
 * Module SANS matériel : relie trajet et regul à chaque fenêtre de 100 ms.
 * Extrait de main.c pour être essayé sur hôte (hote/test_integration.c).
 *
 *  - Course libre : après un arrêt, l'arbre tourne encore (0,35 tour depuis
 *    101 tr/min, 0,92 depuis 184, relevés dans hote/demo.log). Ces fronts sont
 *    comptés jusqu'à l'immobilité : la « position atteinte » est la vraie.
 *  - Fin de trajet : la coupure est ANTICIPÉE de la course libre prévue, pour
 *    que l'arbre s'immobilise près de la distance totale (E16 : à moins d'un
 *    tour) et non un tour plus loin. Décision sur la distance, jamais le temps.
 *  - Reprise : tant qu'un trajet est commencé et non terminé, fsm.c repart
 *    dans le même sens (énoncé 4.8 : « dans le sens choisi par User »).
 * ------------------------------------------------------------------------- */
#ifndef CONDUITE_H
#define CONDUITE_H

#include <stdint.h>
#include <stdbool.h>
#include "projet.h"

/* Course libre prévue, en fronts, depuis v tr/min : v x (1200 + 14 v) / 1000.
 * Ajustée sur hote/demo.log (101, 148 et 184 tr/min) ; à confirmer sur banc
 * par la ligne FINTRAJET de la télémétrie.                                  */
#define CONDUITE_COURSE_A       1200u
#define CONDUITE_COURSE_B       14u

typedef struct {
    bool     autonome_marche;   /* en marche, mode AUTONOME                   */
    bool     manuel_marche;     /* en marche, mode MANUEL                     */
    uint32_t fronts;            /* fronts RÉELS de la fenêtre                 */
    uint32_t rpm;               /* vitesse RÉELLE, tr/min                     */
    uint32_t plafond_pct;       /* plafond effectif (TouchPad, limitations)   */
    uint32_t pwm_pct;           /* commande appliquée (rampe)                 */
} conduite_entree_t;

typedef struct {
    uint32_t pwm_pct;           /* commande du régulateur                     */
    uint32_t consigne_rpm;      /* consigne plafonnée                         */
    bool     fin;               /* vrai : pousser EV_FIN                      */
    bool     bilan;             /* vrai une fois : arbre immobile après la fin */
} conduite_sortie_t;

void     conduite_init(void);
void     conduite_reset(void);          /* trajet à zéro (SW6, r), à l'arrêt   */
void     conduite_fenetre(const conduite_entree_t *e, conduite_sortie_t *s);
bool     conduite_en_cours(void);       /* trajet commencé et non terminé      */
uint32_t conduite_fronts_reels(void);   /* depuis le départ, SANS plafond      */

#endif /* CONDUITE_H */

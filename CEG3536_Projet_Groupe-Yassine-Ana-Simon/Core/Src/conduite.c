/* ---------------------------------------------------------------------------
 * conduite.c — conduite du trajet en mode AUTONOME (E16, E17), voir conduite.h
 * ------------------------------------------------------------------------- */
#include "conduite.h"
#include "trajet.h"
#include "regul.h"

#define RAMPE_PAR_FENETRE (REGUL_PERIODE_MS / RAMPE_PAS_MS)  /* 10 points / 100 ms */

static regul_t  regul;
static bool     auto_prec;      /* AUTONOME en marche à la fenêtre précédente */
static bool     commence;       /* un départ a eu lieu depuis la remise à zéro */
static bool     termine;        /* fin de trajet signalée                     */
static bool     course_libre;   /* arrêté, mais l'arbre peut encore tourner   */
static uint32_t fronts_reels;

void conduite_reset(void)
{
    trajet_reset();
    regul_reset(&regul);
    auto_prec = commence = termine = course_libre = false;
    fronts_reels = 0u;
}

void conduite_init(void)
{
    regul_init(&regul, REGUL_KP_Q8, REGUL_KI_Q8);
    conduite_reset();
}

bool conduite_en_cours(void)
{
    return commence && !termine;
}

uint32_t conduite_fronts_reels(void)
{
    return fronts_reels;
}

/* Fronts que l'arbre parcourra encore si l'on coupe maintenant, plus une
 * demi-fenêtre : la décision n'est prise que toutes les 100 ms.             */
static uint32_t anticipation(uint32_t rpm, uint32_t fronts)
{
    return rpm * (CONDUITE_COURSE_A + CONDUITE_COURSE_B * rpm) / 1000u + fronts / 2u;
}

void conduite_fenetre(const conduite_entree_t *e, conduite_sortie_t *s)
{
    s->pwm_pct = 0u;
    s->consigne_rpm = 0u;
    s->fin = false;
    s->bilan = false;

    if (e->autonome_marche) {
        uint32_t plafond_rpm = e->plafond_pct * VITESSE_MAX_RPM / 100u;
        uint32_t borne = e->pwm_pct + RAMPE_PAR_FENETRE;

        if (!auto_prec) {                       /* départ ou reprise          */
            if (termine) {
                conduite_reset();               /* nouveau trajet après « FIN » */
            }
            regul_reset(&regul);
            commence = true;
        }
        trajet_avancer(e->fronts);
        fronts_reels += e->fronts;
        if (trajet_fronts_restants() <= anticipation(e->rpm, e->fronts)) {
            /* EV_FIN est redemandé à chaque fenêtre tant que la machine n'a
             * pas quitté AUTONOME : un débordement de la file ne peut pas
             * laisser le véhicule en marche sans consigne.                   */
            termine = true;
            s->fin = true;
        } else {
            s->consigne_rpm = trajet_consigne_rpm();
            if (s->consigne_rpm > plafond_rpm) {
                s->consigne_rpm = plafond_rpm;  /* TouchPad et limitations    */
            }
            /* la commande ne devance pas la rampe de plus d'une fenêtre      */
            if (borne > e->plafond_pct) {
                borne = e->plafond_pct;
            }
            s->pwm_pct = regul_step(&regul, s->consigne_rpm, e->rpm, borne);
        }
        course_libre = true;
    } else {
        regul_reset(&regul);                    /* remis à zéro à chaque arrêt */
        if (e->manuel_marche) {
            course_libre = false;               /* ces tours ne comptent pas  */
        } else if (course_libre) {
            trajet_avancer(e->fronts);
            fronts_reels += e->fronts;
            if (e->fronts == 0u) {              /* arbre immobile             */
                course_libre = false;
                s->bilan = termine;
            }
        }
    }
    auto_prec = e->autonome_marche;
}

/* ---------------------------------------------------------------------------
 * test_integration.c - essai hote du programme COMPLET (CEG 3536, partie II)
 * main.c, fsm.c, evq.c, trajet.c, regul.c, surv.c, essai.c, tableau.c et
 * tableau_pres.c sont les VRAIS fichiers ; pilotes, assembleur et horloge sont
 * des bouchons. Le moteur est un modele : inertie ajustee sur hote/demo.log
 * (course libre : 0,35 tour depuis 101 tr/min, 0,68 depuis 148, 0,92 depuis
 * 184). Un modele n'est pas une mesure : les resultats sont a confirmer sur banc.
 *   make integration
 * ------------------------------------------------------------------------- */
/* tick_1ms : lu en boucle par main.c ; apres quelques lectures a 0, le tick arrive */
#include <stdint.h>
#include "projet.h"
volatile uint32_t *tick_lu(void);
#define tick_1ms (*tick_lu())
#define main main_cible
#include "../Core/Src/main.c"
#undef main
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>

b_dwt_t b_dwt; b_cd_t b_cd; b_gpio_t b_gpiob; b_i2c_t b_i2c2;
volatile uint32_t estop_flag, buzzer_continu, sens_mesure, ticks_ms;
static volatile uint32_t tick_v; volatile uint32_t *tick_lu(void){ static uint32_t n; if (tick_v) n = 0; else if (++n > 4u) { tick_v = 1u; n = 0; } return &tick_v; }
volatile uint32_t pir_flag, pir_t_ms, thi_flag, crit_rafale_refus;
uint32_t bench_cycles_asm, bench_cycles_c;

/* ---- monde simule ---- */
static jmp_buf fin_essai;
static void (*scenario)(void);
static uint32_t m_ccr, m_stb, m_dir, b_user, b_touch, b_estop, dernier_rx = 0xFFFFu;
static int32_t pot = 60; static uint32_t temp_mv_sim = 1823u;
static double vit, tours_reels, reste_fronts; static uint32_t fronts_accu;
static double echelle = 1.0;     /* frottement du modele x echelle (sensibilite) */
static uint32_t lcd_ech, absent_fin, adr_absente, env_absent;
static char ligne1[17], ligne2[17], texte[40000]; static uint32_t n_texte;
static etat_vehicule_t trame; static uint32_t n_trames, n_e[16], dern_e_val[16];
static int hook_vise = -1; static long hook_n, hook_cible = -1; static void (*isr_fn)(void);

void isr_estop(void){ m_ccr = 0; m_stb = 0; buzzer_continu = 1u; uint32_t a = estop_flag; estop_flag = 1u; if (!a) evq_push(EV_ESTOP, 0u, ticks_ms); }
void isr_pir(void){ b_gpiob.IDR |= GPIO_IDR_ID9; pir_t_ms = ticks_ms ? ticks_ms : 1u; pir_flag = 1u; evq_push(EV_PIR, pir_t_ms, ticks_ms); }
/* point ou une interruption peut survenir */
static void hook(int id){ if (isr_fn && (hook_vise < 0 || hook_vise == id)) { if (hook_cible >= 0 && hook_n++ == hook_cible) { void (*f)(void) = isr_fn; isr_fn = 0; f(); } } }

/* sections critiques : une interruption peut survenir juste AVANT le masquage et
 * juste APRES le demasquage de chaque operation de la file, jamais entre les deux */
static uint32_t masque; uint32_t crit_entrer(void){ if (!masque) hook(6); uint32_t a = masque; masque = 1u; return a; } void crit_sortir(uint32_t a){ masque = a; if (!masque) hook(7); }
volatile uint32_t crit_max_cycles;
static uint32_t estop_coupe, ccr_reecrit; /* CCR1 reecrit alors que E-Stop n'est pas encore traite */
/* ---- bouchons ---- */
void gpio_init(void){} void buzzer_init(void){} void motor_init(void){ m_ccr = m_stb = 0; } void encoder_init(void){} void estop_init(void){} void systick_init(uint32_t p){ (void)p; }
void led_set(uint32_t d){ (void)d; hook(4); } void buzzer_bip(uint32_t n){ (void)n; } void buzzer_step(void){}
uint32_t button_raw(uint32_t i){ return i == BTN_ESTOP ? b_estop : 0u; }
uint32_t button_pressed(uint32_t i){ hook(0); if (i == BTN_USER && b_user) { b_user = 0; return 1u; } if (i == BTN_TOUCH && b_touch) { b_touch = 0; return 1u; } return 0u; }
uint32_t motor_set_dir(uint32_t d){ hook(3); if (!d) { m_ccr = m_stb = 0; return 0; } if (m_ccr) return 1; m_stb = 1; m_dir = d; return 0; }
uint32_t motor_set_pwm(uint32_t p){ if (estop_coupe && p) ccr_reecrit++; m_ccr = p * 2u; return m_ccr; } void motor_stop_now(void){ m_ccr = m_stb = 0; }
uint32_t enc_fronts_vers_rpm_q16(uint32_t f){ return f * 21028u; }
uint32_t encoder_read(volatile uint32_t *s){ uint32_t f = fronts_accu; fronts_accu = 0; *s = f ? (vit >= 0 ? SENS_AVANT : SENS_ARRIERE) : SENS_IMMOBILE; return f; }
void adc_dma_init(volatile uint16_t *t, uint32_t n){ (void)t; (void)n; } void adc_dma_step(void){} uint32_t adc_dma_tours(void){ return ticks_ms / 5u; }
void acq_init(acq_t *a, const volatile uint16_t *s, uint32_t p, uint32_t n, int32_t g, int32_t d, int32_t o){ (void)a;(void)s;(void)p;(void)n;(void)g;(void)d;(void)o; }
void acq_config_filtre(acq_t *a, int32_t h, int32_t z, int32_t i, int32_t x){ (void)a;(void)h;(void)z;(void)i;(void)x; }
uint32_t acq_brut(const acq_t *a){ (void)a; return 0; } uint32_t acq_mv(const acq_t *a){ (void)a; return temp_mv_sim; }
int32_t acq_valeur(acq_t *a){ hook(1); return a == &acq_pot ? pot : 259; }
uint32_t bench_l3a(void){ return 0; } uint32_t somme_autotest(void){ return 0; } uint32_t crit_autotest(void){ return 0; } void crit_rafale_init(void){}
void crit_rafale(uint32_t n){ while (n--) if (!evq_push(EV_TEST, n, ticks_ms)) crit_rafale_refus++; }
void telem_init(uint32_t b){ (void)b; } void telem_entete(void){}
bool telem_put(const char *s){ size_t n = strlen(s); if (n_texte + n < sizeof texte - 1) { memcpy(texte + n_texte, s, n + 1); n_texte += (uint32_t)n; } return true; }
int telem_rx(void){ hook(2); int c = (int)dernier_rx; dernier_rx = 0xFFFFu; return c == 0xFFFF ? -1 : c; }
void telem_trame(const etat_vehicule_t *v, int32_t t, uint32_t n, uint32_t d, const env_mesure_t *m, uint32_t i, uint32_t p, uint32_t o, uint32_t c){ (void)t;(void)n;(void)d;(void)m;(void)i;(void)p;(void)o;(void)c; trame = *v; n_trames++; }
void telem_evenement(const evq_event_t *e){ n_e[e->type]++; dern_e_val[e->type] = e->valeur; } void telem_balayage(const uint8_t *a, uint32_t n){ (void)a; (void)n; }
char *telem_fmt_u32(char *p, uint32_t v){ return p + snprintf(p, 12, "%u", (unsigned)v); }
void i2c_init(void){} static bool abs_(uint8_t a){ return a == adr_absente && ticks_ms < absent_fin; }
static const uint8_t presents[5] = { 0x2D, 0x38, 0x39, 0x3E, 0x5A };
bool i2c_sonder(uint8_t a){ for (int i = 0; i < 5; i++) if (presents[i] == a) return !abs_(a); return false; }
uint32_t i2c_scan(uint8_t *t, uint32_t m){ uint32_t n = 0; for (uint8_t a = 8; a < 0x78; a++) if (i2c_sonder(a)) { if (n < m) t[n] = a; n++; } return n; }
i2c_statut_t i2c_ecrire(uint8_t a, const uint8_t *d, uint32_t n){ (void)a;(void)d;(void)n; return I2C_OK; } i2c_statut_t i2c_ecrire_lire(uint8_t a, const uint8_t *e, uint32_t ne, uint8_t *l, uint32_t nl){ (void)a;(void)e;(void)ne;(void)l;(void)nl; return I2C_OK; }
uint32_t i2c_erreurs(void){ return 0; } void i2c_simuler_absence(uint8_t a, uint32_t d){ adr_absente = a; absent_fin = ticks_ms + d; }
static uint8_t sw; void ioexp_init(ioexp_t *x, uint8_t a){ memset(x, 0, sizeof *x); x->adr7 = a; } bool ioexp_ecrire(ioexp_t *x, uint8_t v){ x->sortie = v; return true; } bool ioexp_lire(ioexp_t *x, uint8_t *v){ (void)x; *v = (uint8_t)~sw; return true; } bool ioexp_differe(const ioexp_t *x, uint8_t v){ return x->sortie != v; } uint32_t ioexp_echecs(const ioexp_t *x){ (void)x; return 0; }
static uint8_t del_sim; void lcd_init(void){} void lcd_ligne(uint32_t l, const char *t){ memcpy(l ? ligne2 : ligne1, t, 17); } void lcd_couleur(uint8_t r, uint8_t v, uint8_t b){ (void)r;(void)v;(void)b; }
void lcd_step(void){ if (abs_(0x3E)) lcd_ech++; else lcd_ech = 0; } uint32_t lcd_echecs(void){ return lcd_ech; }
bool tp_init(void){ return true; } bool tp_lire(uint16_t *e){ *e = 0; return true; } int32_t tp_touche(uint16_t a, uint16_t b){ (void)a; (void)b; return -1; }
bool l4a_tp_init(void){ return true; } bool l4a_tp_lire(uint16_t *e){ *e = 0; return true; } void spi_init(void){}
bool env_init(void){ return !env_absent; } void env_step(void){} bool env_mesure(env_mesure_t *m){ (void)m; return false; } uint8_t env_identifiant(void){ return env_absent ? 0u : 0x61u; } void exti_l4_init(void){}

/* fin de passage : 1 ms s'ecoule (moteur, horloge, scenario) */
static void monde(void){
  double cible = m_stb ? 3.586 * (m_ccr / 2.0) : 0.0, v = vit < 0 ? -vit : vit;
  if (m_stb && m_ccr) v += (cible - v) * 0.001 / 0.15; else { v -= (240.0 + 0.45 * v) * echelle * 0.001; if (v < 0) v = 0; }
  tours_reels += v / 60000.0; reste_fronts += v * 748.0 / 60000.0; uint32_t f = (uint32_t)reste_fronts; reste_fronts -= f; fronts_accu += f;
  vit = (m_dir == MOTOR_ARRIERE) ? -v : v; }
static uint32_t pas_verif(void);
void telem_step(void){ hook(5); monde(); pas_verif(); ticks_ms++; tick_1ms = 1u; scenario(); }

/* ---- invariants verifies a CHAQUE passage ---- */
static uint32_t coupures;
static uint32_t violations, attente_estop, attente_pir, etat_prec_v; static char premiere[120];
static void viol(const char *m){ if (!violations++) snprintf(premiere, sizeof premiere, "t=%u etat=%u : %s", (unsigned)ticks_ms, (unsigned)etat, m); }
static uint32_t pas_verif(void){
  bool marche = etat == 1u || etat == 2u;
  if (m_stb && !marche) viol("STB = 1 hors de la marche");
  if (m_ccr && !marche && !estop_flag) viol("CCR1 != 0 hors de la marche");
  if (marche && etat_prec_v != etat && etat_prec_v != 0u) viol("marche atteinte sans passer par ARRET");
  if (attente_estop) { if (etat == 3u) { attente_estop = 0; estop_coupe = 0; } else if (++attente_estop > 3u) { viol("E-Stop perdu : pas de URGENCE"); attente_estop = 0; } }
  if (attente_pir) { if (!marche) attente_pir = 0; else if (++attente_pir > 100u) { viol("PIR haut et toujours en marche apres 100 ms"); attente_pir = 0; } }
  if (ccr_reecrit) { viol("CCR1 reecrit apres la coupure E-Stop"); ccr_reecrit = 0; }
  etat_prec_v = etat; return 0; }
static void isr_estop_v(void){ isr_estop(); attente_estop = 1; estop_coupe = 1; coupures++; } static void isr_pir_v(void){ isr_pir(); attente_pir = 1; }

/* ---- scenarios ---- */
static uint32_t t0s, phase; static int n_verif, n_echec;
static void verif(int ok, const char *t){ n_verif++; if (!ok) n_echec++; printf("  %s  %s   [t=%u etat=%u code=%u dist=%.1f reels=%.2f v=%.0f LCD='%s']\n", ok ? "ok   " : "ECHEC", t, (unsigned)ticks_ms, (unsigned)etat, (unsigned)fsm_etat()->code_defaut, fsm_etat()->dist_x10 / 10.0, tours_reels, vit, ligne1); }
static void ev(evq_type_t t, uint32_t v){ evq_push(t, v, ticks_ms); } static void fin(void){ longjmp(fin_essai, 1); }
#define APRES(ms) (ticks_ms - t0s >= (ms))
#define SUITE() do { t0s = ticks_ms; phase++; } while (0)
static void lancer(const char *nom, void (*s)(void)){
  /* etat neuf : processus fils par scenario (variables statiques de main.c) */
  printf("%s\n", nom); fflush(stdout); scenario = s; t0s = 0; phase = 0; violations = 0; tick_1ms = 1u; evq_init();
  if (!setjmp(fin_essai)) main_cible();
  n_verif++; if (violations) { n_echec++; printf("  ECHEC invariants : %u violation(s), premiere : %s\n", (unsigned)violations, premiere); } else printf("  ok     invariants respectes a chaque passage\n"); }
static void touche(uint32_t k){ touch_enabled = 1u; ev(EV_TOUCHE, k); }

static void s_b1(void){ /* E-Stop entre les producteurs et la commande z */
  if (phase == 0 && APRES(1500)) { pot = 60; b_user = 1; SUITE(); }
  else if (phase == 1 && APRES(1500)) { dernier_rx = 'z'; hook_vise = 2; hook_n = 0; hook_cible = 0; isr_fn = isr_estop_v; b_estop = 1; SUITE(); }
  else if (phase == 2 && APRES(50)) { verif(etat == 3u && !m_stb && !m_ccr, "B1 E-Stop pendant z : URGENCE"); verif(n_e[EV_ESTOP] == 1, "B1 exactement une ligne E de type 3"); fin(); } }
static void s_b1q(void){ if (phase == 0 && APRES(1500)) { b_user = 1; SUITE(); } else if (phase == 1 && APRES(1500)) { dernier_rx = 'q'; hook_vise = 2; hook_n = 0; hook_cible = 0; isr_fn = isr_pir_v; SUITE(); }
  else if (phase == 2 && APRES(150)) { verif(etat == 4u, "B1 PIR pendant q : ARRET_EVENEMENT"); fin(); } }
static void s_b1e(void){ if (phase == 0 && APRES(1500)) { b_user = 1; SUITE(); } else if (phase == 1 && APRES(1500)) { isr_pir_v(); for (int i = 0; i < 40; i++) evq_push(EV_TEST, i, ticks_ms); SUITE(); }
  else if (phase == 2 && APRES(150)) { verif(etat == 4u, "B1 PIR ecrase par une rafale e : ARRET_EVENEMENT quand meme"); fin(); } }
static void s_b1t(void){ if (phase == 0 && APRES(1500)) { b_user = 1; dernier_rx = 'm'; SUITE(); } else if (phase == 1 && APRES(1500)) { dernier_rx = '2'; SUITE(); }
  else if (phase == 2) { /* la fenetre pousse EV_THERMIQUE, la rafale le noie dans le meme passage */ static uint32_t k; if (n_e[EV_THERMIQUE] == 0 && k++ < 300) { hook_vise = 2; hook_n = 0; hook_cible = 0; dernier_rx = 'e'; } if (APRES(400)) { verif(etat == 4u && fsm_etat()->cause == CAUSE_THERMIQUE, "B1 arret thermique malgre des rafales continues"); fin(); } } }
static void s_b2a(void){ static int e; if (phase == 0 && APRES(300)) { env_absent = 1; env_init_ok = false; isr_estop(); b_estop = 1; SUITE(); } else if (phase == 1 && APRES(200)) { b_estop = 0; touche(TOUCHE_FN); SUITE(); }
  else if (phase == 2 && APRES(100)) { verif(etat == 3u, "B2 Fn refuse tant que INIT n'est pas verifie"); SUITE(); } else if (phase == 3 && APRES(1200)) { touche(TOUCHE_FN); SUITE(); }
  else if (phase == 4 && APRES(100)) { verif(etat == 6u && fsm_etat()->code_defaut == 1u, "B2 E-Stop pendant INIT + capteur absent : DEFAUT 1 apres Fn"); SUITE(); }
  else if (phase == 5 && APRES(2500)) { touche(TOUCHE_FN); SUITE(); } else if (phase == 6 && APRES(100)) { verif(etat == 6u, "B2 Fn refuse : ressource toujours absente"); env_absent = 0; SUITE(); }
  else if (phase == 7 && APRES(3000)) { verif(etat == 6u, "B2 ressource revenue : on attend Fn"); e = 1; touche(TOUCHE_FN); SUITE(); } else if (phase == 8 && APRES(100)) { (void)e; verif(etat == 0u, "B2 ressource revenue + Fn : PRET"); fin(); } }
static void s_b2b(void){ if (phase == 0 && APRES(100)) { isr_estop(); b_estop = 1; SUITE(); } else if (phase == 1 && APRES(1500)) { b_estop = 0; touche(TOUCHE_FN); SUITE(); } else if (phase == 2 && APRES(100)) { verif(etat == 0u, "B2 E-Stop pendant INIT, tout conforme : PRET apres Fn"); fin(); } }
static void s_b2c(void){ if (phase == 0 && APRES(200)) { dernier_rx = 'd'; SUITE(); } else if (phase == 1 && APRES(600)) { verif(etat == 6u, "B2 d pendant INIT : DEFAUT"); SUITE(); } else if (phase == 2 && APRES(1800)) { touche(TOUCHE_FN); SUITE(); } else if (phase == 3 && APRES(3000)) { touche(TOUCHE_FN); SUITE(); } else if (phase == 4 && APRES(100)) { verif(etat == 0u, "B2 LCD revenu + Fn : PRET"); fin(); } }
static void s_b2d(void){ if (phase == 0 && APRES(100)) { temp_mv_sim = 800u; SUITE(); } else if (phase == 1 && APRES(1500)) { verif(etat == 6u && strstr(texte, "temp_mv=800") && strncmp(ligne1 + 7, "DEFAUT 1", 8) == 0, "B2 ADC hors plage : DEFAUT 1, motif affiche et emis"); temp_mv_sim = 1823u; SUITE(); } else if (phase == 2 && APRES(3000)) { touche(TOUCHE_FN); SUITE(); } else if (phase == 3 && APRES(100)) { verif(etat == 0u, "B2 tension revenue + Fn : PRET"); fin(); } }

static double pos(void){ return tours_reels; } static double pos_dep; static uint32_t sens_dep;
static void s_route(void){ /* trajet complet sans arret */
  static uint32_t tc, cp; static int hors;
  if (phase == 0 && APRES(1500)) { touche(TOUCHE_NEXT); SUITE(); } else if (phase == 1 && APRES(50)) { pos_dep = pos(); b_user = 1; SUITE(); }
  else if (phase == 2 && APRES(300)) { uint32_t c = fsm_etat()->consigne_rpm; if (c != cp) { cp = c; tc = ticks_ms; } if ((etat == 1u || etat == 2u) && c && ticks_ms - tc == 2000u) { double e = ((vit < 0 ? -vit : vit) - c) / c; printf("         consigne %u : %.1f tr/min apres 2 s (%+.1f %%)\n", (unsigned)c, vit < 0 ? -vit : vit, 100 * e); if (e > .1 || e < -.1) hors++; }
    if (etat == 0u || APRES(60000)) { verif(hors == 0, "E17 +/-10 % 2 s apres chaque changement"); SUITE(); } }
  else if (phase == 3 && APRES(3000)) { double d = pos() - pos_dep; printf("         position reelle de l'arbre apres arret complet : %.2f tours\n", d); verif(fsm_etat()->cause == CAUSE_FIN && d > 104.0 && d < 106.0, "B3 fin a moins d'un tour de 105, arbre immobile"); verif(fsm_etat()->dist_x10 >= 1040 && fsm_etat()->dist_x10 <= 1050, "E16 dist_x10 a moins d'un tour de 105"); verif(n_e[EV_FIN] == 1, "EV_FIN une seule fois"); verif(strncmp(ligne1 + 7, "FIN", 3) == 0, "message FIN"); verif(strstr(texte, "FINTRAJET,tours_x100=10") != 0, "FINTRAJET : position reelle emise (preuve de E16)"); b_user = 1; SUITE(); }
  else if (phase == 4 && APRES(1000)) { verif((etat == 1u || etat == 2u) && fsm_etat()->segment == 1u && fsm_etat()->dist_x10 < 30u, "nouveau depart : nouveau trajet au segment 1"); fin(); } }
static uint32_t arret_type; static int n_arrets;
static void s_arrets(void){ /* trois arrets en route, un par evenement */
  double d = pos() - pos_dep;
  if (phase == 0 && APRES(1500)) { touche(TOUCHE_NEXT); SUITE(); } else if (phase == 1 && APRES(50)) { pos_dep = pos(); b_user = 1; SUITE(); }
  else if (phase == 2 && APRES(300)) { if (!sens_dep) sens_dep = etat; double b[3] = { 10, 35, 90 }; if (n_arrets < 3 && d > b[n_arrets]) { arret_type = (uint32_t)n_arrets; if (arret_type == 0) ev(EV_COMMUT, SW_FEU); else if (arret_type == 1) ev(EV_COMMUT, SW_OBSTACLE); else b_user = 1; n_arrets++; SUITE(); } else if (etat == 0u || APRES(60000)) { phase = 5; t0s = ticks_ms; } }
  else if (phase == 3 && APRES(2500)) { double err = fsm_etat()->dist_x10 / 10.0 - d; printf("         arret %d : affiche %.1f, reel %.2f tours (ecart %+.2f)\n", n_arrets, fsm_etat()->dist_x10 / 10.0, d, err); verif(err > -0.2 && err < 0.2, "B3 position atteinte = position reelle apres course libre"); if (arret_type == 0) { ev(EV_COMMUT, SW_FEU); touche(TOUCHE_FN); } else if (arret_type == 1) { ev(EV_COMMUT, SW_OBSTACLE); touche(TOUCHE_FN); } SUITE(); }
  else if (phase == 4 && APRES(50)) { b_user = 1; phase = 7; t0s = ticks_ms; }
  else if (phase == 7 && APRES(50)) { verif(etat == sens_dep, "B4 reprise dans le sens du depart"); phase = 2; t0s = ticks_ms; }
  else if (phase == 5 && APRES(3000)) { printf("         position reelle finale : %.2f tours\n", d); verif(n_arrets == 3 && fsm_etat()->cause == CAUSE_FIN && d > 104.0 && d < 106.0, "B3 trois arrets, fin a moins d'un tour de 105"); b_user = 1; SUITE(); }
  else if (phase == 6 && APRES(300)) { verif(etat != sens_dep && (etat == 1u || etat == 2u), "B4 nouveau trajet : User fait de nouveau alterner le sens"); fin(); } }
static void s_dernier(void){ /* arret dans le dernier tour, puis reprise ; puis SW4 */
  double d = pos() - pos_dep;
  if (phase == 0 && APRES(1500)) { touche(TOUCHE_NEXT); SUITE(); } else if (phase == 1 && APRES(50)) { pos_dep = pos(); b_user = 1; SUITE(); }
  else if (phase == 2 && d > 103.6) { verif(etat == 1u, "avant l'anticipation : encore en marche"); ev(EV_COMMUT, SW_FEU); SUITE(); }
  else if (phase == 3 && APRES(2500)) { verif(etat == 4u, "arret FEU dans le dernier tour"); ev(EV_COMMUT, SW_FEU); touche(TOUCHE_FN); SUITE(); } else if (phase == 4 && APRES(50)) { b_user = 1; SUITE(); }
  else if (phase == 5 && APRES(4000)) { printf("         position reelle : %.2f\n", d); verif(etat == 0u && fsm_etat()->cause == CAUSE_FIN && d > 104.0 && d < 106.0, "reprise dans le dernier tour : FIN a moins d'un tour"); b_user = 1; SUITE(); }
  else if (phase == 6 && APRES(4000)) { verif(fsm_etat()->segment == 1u && (etat == 1u || etat == 2u), "puis nouveau trajet"); ev(EV_COMMUT, SW_FIN); SUITE(); } else if (phase == 7 && APRES(100)) { verif(etat == 0u && fsm_etat()->cause == CAUSE_FIN, "SW4 : FIN sans acquittement"); fin(); } }
static void s_limite(void){ /* E17/E19 : limitation et plafond pendant le trajet */
  double v = vit < 0 ? -vit : vit; if (phase == 0 && APRES(1500)) { touche(TOUCHE_NEXT); SUITE(); } else if (phase == 1 && APRES(50)) { b_user = 1; SUITE(); } else if (phase == 2 && APRES(500)) { ev(EV_COMMUT, SW_LIMITATION); SUITE(); } else if (phase == 3 && APRES(2000)) { verif(v > 91 && v < 113 && fsm_etat()->consigne_rpm == 102u, "SW3 : 102 tr/min"); ev(EV_COMMUT, SW_LIMITATION); SUITE(); } else if (phase == 4 && APRES(1200)) { verif(v > 135 && v < 165, "SW3 leve : 150 tr/min"); touche(4); SUITE(); } else if (phase == 5 && APRES(1200)) { verif(v > 122 && v < 150 && fsm_etat()->pwm_pct <= 40u, "plafond 40 % : 136 tr/min, commande <= 40 %"); touche(0); SUITE(); } else if (phase == 6 && APRES(1200)) { verif(v > 135 && v < 165, "plafond leve : 150 tr/min, sans emballement"); fin(); } }
static void s_estop_rampe(void){ if (phase == 0 && APRES(1500)) { pot = 100; b_user = 1; SUITE(); } else if (phase == 1 && APRES(400)) { hook_vise = 4; hook_n = 0; hook_cible = 0; isr_fn = isr_estop_v; b_estop = 1; SUITE(); } else if (phase == 2) { if (m_ccr) viol("CCR1 reecrit apres E-Stop"); if (APRES(20)) { verif(etat == 3u && !m_stb, "E-Stop en pleine acceleration : URGENCE, CCR1 jamais reecrit"); touche(TOUCHE_FN); SUITE(); } } else if (phase == 3 && APRES(50)) { verif(etat == 3u, "Fn refuse, E-Stop enfonce"); b_estop = 0; b_touch = 1; SUITE(); } else if (phase == 4 && APRES(50)) { verif(etat == 0u, "Touch En acquitte"); fin(); } }
static void s_nrst(void){ if (phase == 0) { vit = 215; m_dir = MOTOR_AVANT; SUITE(); } else if (phase == 1 && APRES(300)) { verif(etat == 5u, "NRST en marche : INIT pendant la course libre"); SUITE(); } else if (phase == 2 && APRES(2500)) { verif(etat == 0u, "S1/T18 NRST en marche : INIT attend l'arbre immobile, puis ARRET"); fin(); } }
static void s_tourne(void){ vit = 60; if (phase == 0 && APRES(3500)) { verif(etat == 5u, "arbre qui tourne : INIT attend encore"); SUITE(); } else if (phase == 1 && APRES(1200)) { verif(etat == 6u && fsm_etat()->code_defaut == 1u, "E22 arbre qui tourne toujours apres 4 s : DEFAUT 1"); SUITE(); } else if (phase == 2 && APRES(1500)) { touche(TOUCHE_FN); SUITE(); } else if (phase == 3 && APRES(50)) { verif(etat == 6u, "Fn refuse, l'arbre tourne encore"); fin(); } }
static void s_ticks(void){ if (phase == 0 && APRES(1500)) { verif(ticks_perdus == 0u && n_trames >= 6, "E11/E21 : aucun tick perdu au demarrage (compte, pas exclu), trames emises"); fin(); } }
static void s_sens_reset(void){ if (phase == 0 && APRES(1500)) { touche(TOUCHE_NEXT); SUITE(); } else if (phase == 1 && APRES(50)) { b_user = 1; SUITE(); } else if (phase == 2 && APRES(3000)) { sens_dep = etat; ev(EV_COMMUT, SW_TRAJET); SUITE(); }
  else if (phase == 3 && APRES(50)) { verif(fsm_etat()->dist_x10 > 20u, "E16 SW6 refuse en marche"); b_user = 1; SUITE(); } else if (phase == 4 && APRES(100)) { ev(EV_COMMUT, SW_TRAJET); SUITE(); } else if (phase == 5 && APRES(2000)) { verif(fsm_etat()->dist_x10 == 0u, "B3 SW6 pendant la course libre : distance reste a 0"); b_user = 1; SUITE(); }
  else if (phase == 6 && APRES(300)) { verif(etat != sens_dep, "B4 apres SW6 : nouveau trajet, User alterne"); fin(); } }
static void s_manuel(void){ if (phase == 0 && APRES(1500)) { pot = 70; b_user = 1; SUITE(); } else if (phase == 1 && APRES(1500)) { verif(etat == 1u && fsm_etat()->pwm_pct == 70u, "MANUEL : avant, boucle ouverte 70 %"); b_user = 1; SUITE(); } else if (phase == 2 && APRES(1500)) { b_user = 1; SUITE(); } else if (phase == 3 && APRES(300)) { verif(etat == 2u, "MANUEL : User alterne avant / arriere"); b_user = 1; SUITE(); } else if (phase == 4 && APRES(1500)) { verif(fsm_etat()->dist_x10 == 0u, "MANUEL : le trajet n'avance pas"); fin(); } }
static void s_mode(void){ /* arret en route, passage MANUEL, retour AUTONOME */
  static uint32_t dx; if (phase == 0 && APRES(1500)) { touche(TOUCHE_NEXT); SUITE(); } else if (phase == 1 && APRES(50)) { b_user = 1; SUITE(); } else if (phase == 2 && APRES(5000)) { sens_dep = etat; b_user = 1; SUITE(); } else if (phase == 3 && APRES(2000)) { dx = fsm_etat()->dist_x10; touche(TOUCHE_NEXT); SUITE(); } else if (phase == 4 && APRES(50)) { b_user = 1; SUITE(); } else if (phase == 5 && APRES(2000)) { b_user = 1; SUITE(); } else if (phase == 6 && APRES(2000)) { verif(fsm_etat()->dist_x10 == dx, "B3 les tours faits en MANUEL ne comptent pas"); touche(TOUCHE_NEXT); SUITE(); } else if (phase == 7 && APRES(50)) { b_user = 1; SUITE(); } else if (phase == 8 && APRES(300)) { verif(etat == sens_dep, "B4 reprise apres un detour en MANUEL : meme sens"); fin(); } }
static void s_essai(void){ /* T15, T16 de bout en bout */
  if (phase == 0 && APRES(1500)) { dernier_rx = 'm'; SUITE(); } else if (phase == 1 && APRES(50)) { b_user = 1; SUITE(); } else if (phase == 2 && APRES(1500)) { dernier_rx = '1'; SUITE(); } else if (phase == 3 && APRES(300)) { verif(fsm_etat()->drapeaux & DRAPEAU_LIMITATION && etat == 1u, "T16 1 : limitation, toujours en marche"); dernier_rx = '2'; SUITE(); } else if (phase == 4 && APRES(300)) { verif(etat == 4u && fsm_etat()->cause == CAUSE_THERMIQUE && strncmp(ligne1, "MAN*-- THERMIQUE", 16) == 0, "T16 2 : arret THERMIQUE, asterisque"); touche(TOUCHE_FN); SUITE(); } else if (phase == 5 && APRES(50)) { verif(etat == 4u, "T16 Fn refuse a 52 C"); dernier_rx = '3'; SUITE(); } else if (phase == 6 && APRES(300)) { touche(TOUCHE_FN); SUITE(); } else if (phase == 7 && APRES(50)) { verif(etat == 0u, "T16 3 + Fn : ARRET"); b_user = 1; SUITE(); } else if (phase == 8 && APRES(1500)) { dernier_rx = 's'; SUITE(); } else if (phase == 9 && APRES(450)) { verif(etat != 6u, "T15 s : pas avant 500 ms"); SUITE(); } else if (phase == 10 && APRES(300)) { verif(etat == 6u && fsm_etat()->code_defaut == 3u, "T15 s : DEFAUT 3"); touche(TOUCHE_FN); SUITE(); } else if (phase == 11 && APRES(50)) { verif(etat == 6u, "T15 Fn refuse, injection active"); dernier_rx = 's'; SUITE(); } else if (phase == 12 && APRES(1500)) { touche(TOUCHE_FN); SUITE(); } else if (phase == 13 && APRES(50)) { verif(etat == 0u, "T15 s + Fn : ARRET"); b_user = 1; SUITE(); } else if (phase == 14 && APRES(1500)) { dernier_rx = 'n'; SUITE(); } else if (phase == 15 && APRES(900)) { verif(etat != 6u, "T15 n : pas avant 1 s"); SUITE(); } else if (phase == 16 && APRES(400)) { verif(etat == 6u && fsm_etat()->code_defaut == 4u, "T15 n : DEFAUT 4"); fin(); } }
static void s_file(void){ if (phase == 0 && APRES(1500)) { b_user = 1; SUITE(); } else if (phase == 1 && APRES(1000)) { dernier_rx = 'e'; SUITE(); } else if (phase == 2 && APRES(200)) { verif(strncmp(ligne1 + 7, "FILE", 4) == 0 && evq_debordements() > 0, "T11 FILE affiche, debordement compte"); SUITE(); } else if (phase == 3 && APRES(1000)) { verif(strncmp(ligne1 + 7, "MARCHE", 6) == 0, "T11 FILE disparait apres 1 s"); fin(); } }
/* injection exhaustive : E-Stop (ou PIR) a la k-ieme occasion du hook h pendant la commande c */
static int inj_h; static long inj_k; static char inj_c; static int inj_pir, inj_touche;
static void s_inj(void){ if (phase == 0 && APRES(1500)) { pot = 100; b_user = 1; SUITE(); } else if (phase == 1 && APRES(305)) { if (inj_c) dernier_rx = (uint32_t)inj_c; hook_vise = inj_h; hook_n = 0; hook_cible = inj_k; isr_fn = inj_pir ? isr_pir_v : isr_estop_v; SUITE(); }
  else if (phase == 2 && APRES(160)) { inj_touche = (isr_fn == 0); if (inj_touche) { if (inj_pir) { if (etat != 4u) viol("PIR injecte : pas d'ARRET_EVENEMENT"); } else { if (etat != 3u) viol("E-Stop injecte : pas de URGENCE"); if (n_e[EV_ESTOP] != 1u) viol("E-Stop injecte : pas exactement une ligne E"); } } fin(); } }
static unsigned graine; static unsigned al(unsigned n){ graine = graine * 1103515245u + 12345u; return (graine >> 16) % n; }
static void s_fuzz(void){ if (ticks_ms > 60000u) fin(); if (ticks_ms < 1200u) return; unsigned r = al(400);
  if (r < 3) b_user = 1; else if (r == 3) touche(TOUCHE_FN); else if (r == 4) touche(TOUCHE_NEXT); else if (r < 8) ev(EV_COMMUT, 1 + al(6)); else if (r < 14) dernier_rx = "zqetmsnh123cgfrdi"[al(17)]; else if (r == 14) { b_gpiob.IDR &= ~GPIO_IDR_ID9; attente_pir = 0; } else if (r == 15) { b_estop = 0; } else if (r == 16 && !isr_fn) { hook_vise = (int)al(8); hook_n = 0; hook_cible = (long)al(40); isr_fn = isr_estop_v; b_estop = 1; } else if (r == 17 && !isr_fn && !(b_gpiob.IDR & GPIO_IDR_ID9)) { hook_vise = (int)al(8); hook_n = 0; hook_cible = (long)al(40); isr_fn = isr_pir_v; } }

int main(int argc, char **argv){
  if (getenv("ECHELLE")) echelle = atof(getenv("ECHELLE"));
  struct { const char *n; void (*f)(void); } S[] = { {"b1", s_b1}, {"b1q", s_b1q}, {"b1e", s_b1e}, {"b1t", s_b1t}, {"b2a", s_b2a}, {"b2b", s_b2b}, {"b2c", s_b2c}, {"b2d", s_b2d}, {"route", s_route}, {"arrets", s_arrets}, {"sens_reset", s_sens_reset}, {"manuel", s_manuel}, {"mode", s_mode}, {"essai", s_essai}, {"file", s_file}, {"dernier", s_dernier}, {"limite", s_limite}, {"estop_rampe", s_estop_rampe}, {"ticks", s_ticks}, {"nrst", s_nrst}, {"tourne", s_tourne} };
  if (argc > 2 && !strcmp(argv[1], "fuzz")) { graine = (unsigned)atoi(argv[2]); lancer("fuzz", s_fuzz); return violations != 0; }
 if (argc > 5 && !strcmp(argv[1], "inj")) { inj_h = atoi(argv[2]); inj_k = atol(argv[3]); inj_c = argv[4][0] == '-' ? 0 : argv[4][0]; inj_pir = atoi(argv[5]); lancer("inj", s_inj); printf("%s\n", inj_touche ? "FIRED" : "NOTFIRED"); return violations != 0; }
  for (size_t i = 0; i < sizeof S / sizeof S[0]; i++) if (argc > 1 && !strcmp(argv[1], S[i].n)) { lancer(S[i].n, S[i].f); printf("  %s : %d verifications, %d echec(s)\n", S[i].n, n_verif, n_echec); return n_echec != 0; }
  int mauvais = 0; char cmd[512]; for (size_t i = 0; i < sizeof S / sizeof S[0]; i++) { snprintf(cmd, sizeof cmd, "\"%s\" %s", argv[0], S[i].n); fflush(stdout); if (system(cmd)) mauvais++; }
  printf("test_integration : %u scenarios, %d en echec : %s\n", (unsigned)(sizeof S / sizeof S[0]), mauvais, mauvais ? "ECHEC" : "OK"); return mauvais != 0; }

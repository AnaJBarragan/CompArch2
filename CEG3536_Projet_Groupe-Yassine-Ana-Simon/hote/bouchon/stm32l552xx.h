/* stm32l552xx.h - BOUCHON HOTE (essai d'integration seulement, test_integration.c) :
 * remplace les registres CMSIS par des variables ; jamais compile pour la cible. */
#ifndef BOUCHON_STM32_H
#define BOUCHON_STM32_H
#include <stdint.h>
typedef struct { volatile uint32_t CYCCNT, CTRL; } b_dwt_t;
typedef struct { volatile uint32_t DEMCR; } b_cd_t;
typedef struct { volatile uint32_t IDR; } b_gpio_t;
typedef struct { volatile uint32_t ISR; } b_i2c_t;
extern b_dwt_t b_dwt; extern b_cd_t b_cd; extern b_gpio_t b_gpiob; extern b_i2c_t b_i2c2;
#define DWT (&b_dwt)
#define CoreDebug (&b_cd)
#define GPIOB (&b_gpiob)
#define I2C2 (&b_i2c2)
#define CoreDebug_DEMCR_TRCENA_Msk 1u
#define DWT_CTRL_CYCCNTENA_Msk 1u
#define GPIO_IDR_ID9 (1u << 9)
#define I2C_ISR_BUSY (1u << 15)
#endif

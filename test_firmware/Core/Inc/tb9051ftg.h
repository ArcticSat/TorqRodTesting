#ifndef TB9051FTG_H
#define TB9051FTG_H

#include "stm32f3xx_hal.h"
#include <stdbool.h>

// Pololu TB9051FTG current sense is 0.5 V/A (500 mV/A)
#define TB9051FTG_MV_PER_AMP 500

typedef enum {
    TB9051FTG_POLARITY_POSITIVE = 1,
    TB9051FTG_POLARITY_NEGATIVE = -1,
    TB9051FTG_POLARITY_OFF = 0
} TB9051FTG_Polarity_t;

typedef struct {
    // PWM pin (goes to EN pin on TB9051FTG)
    TIM_HandleTypeDef* htim;
    uint32_t TimerChannel;        // e.g., TIM_CHANNEL_2
    uint32_t TIM_Period;          // Auto-reload value for 100% duty

    // Direction pins (go to PWM1 and PWM2 on TB9051FTG)
    GPIO_TypeDef* PWM1_Port;
    uint16_t PWM1_Pin;
    GPIO_TypeDef* PWM2_Port;
    uint16_t PWM2_Pin;

    // Optional: ENB pin (can be tied LOW on the board, or controlled by GPIO)
    GPIO_TypeDef* ENB_Port;
    uint16_t ENB_Pin;

    // Optional: DIAG pin for fault detection
    GPIO_TypeDef* DIAG_Port;
    uint16_t DIAG_Pin;

    // Optional: Current sense ADC
    ADC_HandleTypeDef* hadc;

    // Internal state
    bool enabled;
    TB9051FTG_Polarity_t polarity;
    uint8_t duty_cycle;  // 0-100
} TB9051FTG_t;

// API Functions
void TB9051FTG_Init(TB9051FTG_t *drv);
void TB9051FTG_SetPolarity(TB9051FTG_t *drv, TB9051FTG_Polarity_t polarity);
void TB9051FTG_SetDutyCycle(TB9051FTG_t *drv, uint8_t duty);
void TB9051FTG_Enable(TB9051FTG_t *drv);
void TB9051FTG_Disable(TB9051FTG_t *drv);
float TB9051FTG_ReadCurrent(TB9051FTG_t *drv);
bool TB9051FTG_CheckFault(TB9051FTG_t *drv);

#endif /* TB9051FTG_H */

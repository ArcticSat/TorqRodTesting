#ifndef VNH5019_H
#define VNH5019_H

#include "stm32f3xx_hal.h"

// Pololu VNH5019 current sense is typically 0.14 V/A (140 mV/A)
#define VNH5019_MV_PER_AMP 140

typedef struct {
    // Direction Control Pins
    GPIO_TypeDef* INA_Port;
    uint16_t      INA_Pin;
    GPIO_TypeDef* INB_Port;
    uint16_t      INB_Pin;

    // PWM Control (TIM1 CH1)
    TIM_HandleTypeDef* htim;
    uint32_t           TimerChannel;
    uint32_t           TIM_Period; // Auto-Reload Register (ARR) value for 100% duty

    // Current Sense (Optional but recommended)
    ADC_HandleTypeDef* hadc;
    uint32_t           ADC_Channel;
} VNH5019_t;

// Function Prototypes
void VNH5019_Init(VNH5019_t *vnh);
void VNH5019_SetSpeed(VNH5019_t *vnh, int16_t speed_percent);
void VNH5019_HardBrake(VNH5019_t *vnh);
float VNH5019_ReadCurrent(VNH5019_t *vnh);

#endif /* VNH5019_H */

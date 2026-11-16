#ifndef ENCODER_H
#define ENCODER_H

#include "stm32f3xx_hal.h"

typedef struct {
    TIM_HandleTypeDef* htim;
    float counts_per_degree; // Pre-calculated for math speed
    float current_angle_deg;
} Encoder_t;

void Encoder_Init(Encoder_t *enc, TIM_HandleTypeDef* htim, uint32_t counts_per_rev);
float Encoder_GetAngle(Encoder_t *enc);
void Encoder_Reset(Encoder_t *enc);

#endif /* ENCODER_H */

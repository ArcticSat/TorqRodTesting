#include "encoder.h"
#include <math.h>

/**
  * @brief  Initializes the encoder and starts the hardware timer.
  * @param  counts_per_rev: The total number of counts the encoder makes in one full 360° rotation.
  *         (Check your DE3 datasheet! If it has a gearbox, multiply the base CPR by the gear ratio).
  */
void Encoder_Init(Encoder_t *enc, TIM_HandleTypeDef* htim, uint32_t counts_per_rev) {
    enc->htim = htim;
    enc->counts_per_degree = (float)counts_per_rev / 360.0f;
    enc->current_angle_deg = 0.0f;

    // Start the hardware encoder interface on both channels
    HAL_TIM_Encoder_Start(enc->htim, TIM_CHANNEL_ALL);

    // Zero the position
    Encoder_Reset(enc);
}

/**
  * @brief  Reads the hardware counter and returns the current angle in degrees.
  */
float Encoder_GetAngle(Encoder_t *enc) {
    // The timer counter is 16-bit. We cast to int16_t so that reverse
    // rotation correctly yields negative numbers.
    int32_t raw_count = (int16_t)__HAL_TIM_GET_COUNTER(enc->htim);

    // Convert raw counts to degrees
    enc->current_angle_deg = (float)raw_count / enc->counts_per_degree;

    return enc->current_angle_deg;
}

/**
  * @brief  Resets the hardware counter to 0 (useful for setting a "home" position).
  */
void Encoder_Reset(Encoder_t *enc) {
    __HAL_TIM_SET_COUNTER(enc->htim, 0);
    enc->current_angle_deg = 0.0f;
}

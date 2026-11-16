#include "vnh5019.h"
#include <math.h>

/**
  * @brief  Initializes the VNH5019.
  *         IMPORTANT: Enables the Main Output Enable (MOE) for TIM1.
  */
void VNH5019_Init(VNH5019_t *vnh) {
    // Ensure pins start in a safe state (Brake/Coast)
    HAL_GPIO_WritePin(vnh->INA_Port, vnh->INA_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(vnh->INB_Port, vnh->INB_Pin, GPIO_PIN_RESET);

    // Start PWM at 0% duty cycle
    HAL_TIM_PWM_Start(vnh->htim, vnh->TimerChannel);
    __HAL_TIM_SET_COMPARE(vnh->htim, vnh->TimerChannel, 0);

    // *** CRITICAL STM32 TIM1 GOTCHA ***
    // TIM1 is an advanced timer. You MUST enable the Main Output Enable (MOE) bit
    // in the Break and Dead-Time Register (BDTR), otherwise the PWM pin stays inactive!
    __HAL_TIM_MOE_ENABLE(vnh->htim);
}

/**
  * @brief  Sets the motor speed and direction.
  * @param  speed_percent: Value from -100 (Full Reverse) to 100 (Full Forward). 0 is Brake.
  */
void VNH5019_SetSpeed(VNH5019_t *vnh, int16_t speed_percent) {
    uint32_t duty_cycle = 0;

    // Clamp the input to valid bounds
    if (speed_percent > 100) speed_percent = 100;
    if (speed_percent < -100) speed_percent = -100;

    if (speed_percent > 0) {
        // Forward
        HAL_GPIO_WritePin(vnh->INA_Port, vnh->INA_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(vnh->INB_Port, vnh->INB_Pin, GPIO_PIN_RESET);
        duty_cycle = (uint32_t)((speed_percent / 100.0) * vnh->TIM_Period);
    }
    else if (speed_percent < 0) {
        // Reverse
        HAL_GPIO_WritePin(vnh->INA_Port, vnh->INA_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(vnh->INB_Port, vnh->INB_Pin, GPIO_PIN_SET);
        duty_cycle = (uint32_t)((fabs(speed_percent) / 100.0) * vnh->TIM_Period);
    }
    else {
        // 0: Hard Brake (Both inputs LOW, PWM doesn't strictly matter but set to 0)
        HAL_GPIO_WritePin(vnh->INA_Port, vnh->INA_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(vnh->INB_Port, vnh->INB_Pin, GPIO_PIN_RESET);
        duty_cycle = 0;
    }

    // Apply the calculated duty cycle to the timer
    __HAL_TIM_SET_COMPARE(vnh->htim, vnh->TimerChannel, duty_cycle);
}

/**
  * @brief  Stops the motor using a hard brake (shorts motor terminals to ground).
  */
void VNH5019_HardBrake(VNH5019_t *vnh) {
    // INA = LOW, INB = LOW -> Brake
    HAL_GPIO_WritePin(vnh->INA_Port, vnh->INA_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(vnh->INB_Port, vnh->INB_Pin, GPIO_PIN_RESET);
    __HAL_TIM_SET_COMPARE(vnh->htim, vnh->TimerChannel, 0);
}

/**
  * @brief  Reads the current sense pin and returns current in Amps.
  */
float VNH5019_ReadCurrent(VNH5019_t *vnh) {
    if (vnh->hadc == NULL) return 0.0f;

    // Read raw ADC value (12-bit, 0-4095)
    HAL_ADC_Start(vnh->hadc);
    HAL_ADC_PollForConversion(vnh->hadc, 10);
    uint32_t adc_val = HAL_ADC_GetValue(vnh->hadc);

    // Convert to Voltage (3.3V reference)
    float voltage = (adc_val / 4095.0f) * 3.3f;

    // Convert to Amps using the VNH5019 sensitivity (0.14 V/A)
    float current_amps = voltage / (VNH5019_MV_PER_AMP / 1000.0f);

    return current_amps;
}

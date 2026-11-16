#include "tb9051ftg.h"

/**
  * @brief  Initializes the TB9051FTG driver.
  *         Starts in disabled (coast) state with 0% duty cycle.
  */
void TB9051FTG_Init(TB9051FTG_t *drv) {
    // Set initial state
    drv->enabled = false;
    drv->polarity = TB9051FTG_POLARITY_OFF;
    drv->duty_cycle = 0;

    // Set direction pins to safe state (both LOW)
    HAL_GPIO_WritePin(drv->PWM1_Port, drv->PWM1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(drv->PWM2_Port, drv->PWM2_Pin, GPIO_PIN_RESET);

    // Tie ENB LOW if using GPIO control (critical for drive-coast mode!)
    if (drv->ENB_Port != NULL) {
        HAL_GPIO_WritePin(drv->ENB_Port, drv->ENB_Pin, GPIO_PIN_RESET);
    }

    // Start PWM at 0% duty cycle (EN=0, coast mode)
    HAL_TIM_PWM_Start(drv->htim, drv->TimerChannel);
    __HAL_TIM_SET_COMPARE(drv->htim, drv->TimerChannel, 0);

    // CRITICAL: Enable MOE for TIM1 (advanced timer)
    __HAL_TIM_MOE_ENABLE(drv->htim);
}

/**
  * @brief  Sets the polarity (direction) of the magnetorquer.
  *         Can be called while disabled. Takes effect when enabled.
  * @param  polarity: POSITIVE, NEGATIVE, or OFF
  */
void TB9051FTG_SetPolarity(TB9051FTG_t *drv, TB9051FTG_Polarity_t polarity) {
    drv->polarity = polarity;

    switch (polarity) {
        case TB9051FTG_POLARITY_POSITIVE:
            // Forward: PWM1=HIGH, PWM2=LOW
            HAL_GPIO_WritePin(drv->PWM1_Port, drv->PWM1_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(drv->PWM2_Port, drv->PWM2_Pin, GPIO_PIN_RESET);
            break;

        case TB9051FTG_POLARITY_NEGATIVE:
            // Reverse: PWM1=LOW, PWM2=HIGH
            HAL_GPIO_WritePin(drv->PWM1_Port, drv->PWM1_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(drv->PWM2_Port, drv->PWM2_Pin, GPIO_PIN_SET);
            break;

        case TB9051FTG_POLARITY_OFF:
        default:
            // Off: Both LOW
            HAL_GPIO_WritePin(drv->PWM1_Port, drv->PWM1_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(drv->PWM2_Port, drv->PWM2_Pin, GPIO_PIN_RESET);
            break;
    }
}

/**
  * @brief  Sets the PWM duty cycle (0-100%).
  *         If already enabled, applies immediately. Otherwise, stores for later.
  */
void TB9051FTG_SetDutyCycle(TB9051FTG_t *drv, uint8_t duty) {
    if (duty > 100) duty = 100;
    drv->duty_cycle = duty;

    // If already enabled, apply immediately
    if (drv->enabled) {
        uint32_t compare = (uint32_t)((duty / 100.0f) * drv->TIM_Period);
        __HAL_TIM_SET_COMPARE(drv->htim, drv->TimerChannel, compare);
    }
}

/**
  * @brief  Enables the driver. Applies the stored duty cycle to the magnetorquer.
  */
void TB9051FTG_Enable(TB9051FTG_t *drv) {
    drv->enabled = true;

    // Apply the stored duty cycle (EN pin starts PWMing)
    uint32_t compare = (uint32_t)((drv->duty_cycle / 100.0f) * drv->TIM_Period);
    __HAL_TIM_SET_COMPARE(drv->htim, drv->TimerChannel, compare);
}

/**
  * @brief  Disables the driver. Sets duty to 0% (coast mode, outputs disconnected).
  */
void TB9051FTG_Disable(TB9051FTG_t *drv) {
    drv->enabled = false;

    // Set duty cycle to 0% (EN=0, coast mode)
    __HAL_TIM_SET_COMPARE(drv->htim, drv->TimerChannel, 0);
}

/**
  * @brief  Reads the current sense pin and returns current in Amps.
  */
float TB9051FTG_ReadCurrent(TB9051FTG_t *drv) {
    if (drv->hadc == NULL) return 0.0f;

    HAL_ADC_Start(drv->hadc);
    HAL_ADC_PollForConversion(drv->hadc, 10);
    uint32_t adc_val = HAL_ADC_GetValue(drv->hadc);

    // Convert to voltage (3.3V reference)
    float voltage = (adc_val / 4095.0f) * 3.3f;

    // Convert to amps (0.5 V/A sensitivity)
    float current_amps = voltage / (TB9051FTG_MV_PER_AMP / 1000.0f);

    return current_amps;
}

/**
  * @brief  Checks the DIAG pin for faults. Returns true if fault detected.
  */
bool TB9051FTG_CheckFault(TB9051FTG_t *drv) {
    if (drv->DIAG_Port == NULL) return false;

    // DIAG pin is active LOW when fault occurs
    return (HAL_GPIO_ReadPin(drv->DIAG_Port, drv->DIAG_Pin) == GPIO_PIN_RESET);
}

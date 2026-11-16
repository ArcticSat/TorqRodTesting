It is getting complicated so putting everything in here for reference


# Analog
## ADC1
### Mode
- IN1: IN1 Single-ended


# Timers
## TIM1

### Mode
- Clock Source: Internal Clock
- Channel 1, 2: PWM Generation
### Parameter Settings
- Prescaler: **17** (divides clock by 18)
- Timer clock: 72,000,000 / 18 = 4,000,000 Hz
- Period:  **64,830** = 4,000,000 / 61.7 (fits in 16-bit!)
- Result: **61.70 Hz** identical to flight PWM frequency

## TIM2

### Mode
- Combined channels: Encoder Mode


# Connectivity

## I2C1
- Default settings

## USART2
Virtual Com Port
### Parameter Settings
- Baud Rate: 115200


# System Core
## GPIO
### Configuration

| Pin  | Mode             | User Label |
| ---- | ---------------- | ---------- |
| PA6  | Output Push Pull | TB_PWM1    |
| PA7  | Output Push Pull | VNH_INA    |
| PA10 | Output Push Pull | TB_PWM2    |
| PB0  | Output Push Pull | VNH_INB    |

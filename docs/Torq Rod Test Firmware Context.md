---
type: hw-context
last-verified: 2026-11-17
firmware-commit: a1b2c3d
---

## 0. Identity
- MCU: RA4M1
- Board: Arduino Uno R4 Minima
- Core: N/A, single-core
- Toolchain: ArduinoIDE idk
- SDK: Arduino IDE 2.3.10
- RTOS: No
- Debug: 
- Build: no semihosting

## 1. Clocks & Power
- HSI RC: 8 MHz crystal
- System Clock Mux: HSI
	- SYSCLK 8 MHz
	- HCLK 8 MHz
	- APB1/2 8 MHz
- Kernel clocks: 
	- I2C1 = HSI 8 MHz (deprecated)
	- TIM1 = PCLK2 8 MHz
	- USART1 = PCLK1 8 MHz
	- ADC1 = PLLCLK 16 MHz

## 2. Memory
- No RTOS, not really applicable

## 3. Pin map (relevant buses only)

| Pin  | Function         | Net      | External        | Notes               |
| ---- | ---------------- | -------- | --------------- | ------------------- |
| SDA  | I2C SDA          | I2C_SDA  | MMC5983MA-B SDA | Ext 2.7k PU         |
| SCL  | I2C SCL          | I2C_SCL  | MMC5983MA-B SCL | "                   |
| 6    | PWM1             | 3V3      | "               | "                   |
| PA2  | USART2_TX        | VCP_TX   | Com Port        | N/A                 |
| PA15 | USART2_RX        | VCP_RX   | Com Port        | "                   |
| PA6  | Output push pull | TB_PWM1  | TB9051FTG PWM1  | "                   |
| PA7  | Output push pull | VNH_INA  | VNH5019 INA     | "                   |
| PA10 | Output push pull | TB_PWM2  | TB9051FTG PWM2  | "                   |
| PB0  | Output push pull | VNH_INB  | VNH5019 INB     | "                   |
| PA0  | Analog mode      | ADC1_IN1 | TB9051FTG OCM   | "                   |
| PF0  | OSC_IN           | MCO      | N/A             | "                   |
| PA13 | SYS_JTMS-SWDIO   | SWDIO    | "               | "                   |
| PA14 | SYS_JTCK-SWCLK   | SWCLK    | "               | "                   |
| PA1  | TIM2_CH2         | TIM2_CH2 | Motor Encoder   | Encoder Mode w/ CH1 |
| PA5  | TIM2_CH1         | TIM2_CH1 | Motor Encoder   | Encoder Mode w/ CH2 |
| PA8  | TIM1_CH1         | TIM1_CH1 | VNH5019 PWM     | N/A                 |
| PA9  | TIM1_CH2         | TIM1_CH2 | TB9051FTG EN    | "                   |

## 4. Peripherals in use
- ADC1: Asynchronous clock mode, 12-bit resolution
- I2C1: 100 kHz, 7-bit addr, POLLING (no DMA, no IRQ), HAL timeout 100 ms (deprecated)
- SPI1: 4.0Mb/s baud, motorola frame format, MSB first
- USART2: 115200 8N1

## 5. Interrupts
None

## 6. External devices
- MMC5983 @ 0x30 (7-bit)
- VNH5019 @ TIM1_CH1
- TB9051FTG @ TIM1_CH2
- Pololu 4882 DC motor encoder @ TIM2_CH1/2

## 7. NOT present / NOT enabled
- No DMA or interrupts on I2C1
- RTC unused

## 8. Project lore / known traps
- None. Yet...

## 9. Instrumentation & constraints
- Have: 100 MHz 2-ch scope, Logic 8. No bus analyzer.
- Can reflash freely.
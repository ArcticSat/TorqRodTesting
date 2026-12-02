/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <math.h>
#include <stdio.h>
#include "vnh5019.h"
#include "encoder.h"
#include "tb9051ftg.h"
//#include "mmc5983.h"
#include "mmc5983_spi.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
// Take N samples to establish the baseline (Earth's field + sensor offset)
#define BACKGROUND_SAMPLES 100
// Take M samples with magnetorquer ON
#define ON_SAMPLES 50
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

SPI_HandleTypeDef hspi1;

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM2_Init(void);
static void MX_SPI1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

// Declarations:
// motor driver instance
VNH5019_t mag_motor;
// motor encoder instance
Encoder_t motor_encoder;
// torq rod driver instance
TB9051FTG_t magnetorquer;
// magnetometer instance
MMC5983_HW_InitTypeDef mag_sensor;
MMC5983_Data_TypeDef mag_data;

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_USART2_UART_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */

  // Configure the VNH5019 struct
  mag_motor.INA_Port = GPIOA;
  mag_motor.INA_Pin  = GPIO_PIN_7;
  mag_motor.INB_Port = GPIOB;
  mag_motor.INB_Pin  = GPIO_PIN_0;
  mag_motor.htim = &htim1;
  mag_motor.TimerChannel = TIM_CHANNEL_1;
  mag_motor.TIM_Period = __HAL_TIM_GET_AUTORELOAD(&htim1); // Gets the ARR value

  mag_motor.hadc = &hadc1;
  mag_motor.ADC_Channel = ADC_CHANNEL_1;
  // ----------------------------------------------------------------------------------

  // Configure the TB9051FTG struct
  magnetorquer.htim = &htim1;
  magnetorquer.TimerChannel = TIM_CHANNEL_2;  // TIM1 CH2 (PA9) -> EN pin
  magnetorquer.TIM_Period = __HAL_TIM_GET_AUTORELOAD(&htim1);

  magnetorquer.PWM1_Port = GPIOA;
  magnetorquer.PWM1_Pin = GPIO_PIN_6;  // PA6 -> PWM1 pin
  magnetorquer.PWM2_Port = GPIOA;
  magnetorquer.PWM2_Pin = GPIO_PIN_10;  // PA10 -> PWM2 pin

  magnetorquer.ENB_Port = GPIOB;
  magnetorquer.ENB_Pin = GPIO_PIN_2;   // PB2 -> ENB pin (tie LOW)

  magnetorquer.DIAG_Port = GPIOB;
  magnetorquer.DIAG_Pin = GPIO_PIN_10; // PB10 -> DIAG pin (optional)

  magnetorquer.hadc = &hadc1;
  //  ----------------------------------------------------------------------------------

  // Initialize the magnetometer struct
//  mag_sensor.I2Chandler = &hi2c1;
//  mag_sensor.I2C_Address = MMC_DEVICE_ID;  // 0x30 << 1
  MMC5983_HW_InitTypeDef mag = {
      .SPIhandler  = &hspi1,
      .CS_GPIOport = GPIOA,
      .CS_GPIOpin  = GPIO_PIN_4,
      .SPI_Timeout = MMC_Timeout,
  };

  HAL_Delay(20);   /* let the sensor finish power-on */
  if (MMC5983_Init(&mag, MMC_BW_0100, MMC_ODR_0100) != MMC_NO_ERROR) {
      printf("Mag init failed. idk man.\n");
	  Error_Handler();
  }
//  uint8_t buf[6];
  while(1){

//	  HAL_I2C_Mem_Read(&hi2c1, (MMC_DEVICE_ID << 1), MMC_STATUS, 1, buf, 6, HAL_MAX_DELAY);
  }

//  HAL_StatusTypeDef hs = HAL_I2C_IsDeviceReady(&hi2c1, MMC5983_I2C_ADDR_DEFAULT, 5, 100);
//  printf("Ready=%d Err=0x%08lX State=%d\r\n", hs, hi2c1.ErrorCode, HAL_I2C_GetState(&hi2c1));
//
//  uint8_t id = 0;
//  hs = HAL_I2C_Mem_Read(&hi2c1, MMC5983_I2C_ADDR_DEFAULT, MMC_ID_REG,
//                        I2C_MEMADD_SIZE_8BIT, &id, 1, 100);
//  printf("Read=%d ID=0x%02X Err=0x%08lX\r\n", hs, id, hi2c1.ErrorCode);
//
//  /* bus scan */
//  for (uint8_t a = 1; a < 128; a++){
//      if (HAL_I2C_IsDeviceReady(&hi2c1, a << 1, 2, 10) == HAL_OK)
//          printf("ACK at 0x%02X\r\n", a);
//  }
//
//  // Verify device ID
//  if (MMC5983_ID_Verify(&mag_sensor) != MMC_NO_ERROR) {
//      // Error: Device not found or wrong ID
//	  printf("Mag not found. check I2C address. \n");
////	  Error_Handler();
//  }else{
//	  printf("Mag ID verified.\n");
//  }
//
//  // Configure the sensor
//  MMC5983_SW_Reset(&mag_sensor);
//  HAL_Delay(20);
//  MMC5983_Set_Bandwidth(&mag_sensor, MMC_BW_0100 | 0x00); // 8x oversampling
//  MMC5983_Enable_Auto_Set_Reset(&mag_sensor);
//  MMC5983_Set_Output_DataRate(&mag_sensor, MMC_ODR_0100);  // 100 Hz
//  MMC5983_Set_Continuous_Measurement(&mag_sensor);
  // --------------------------------------------------------------------------------------------

  // Initialize motor driver (Starts PWM and enables the TIM1 MOE bit!)
  VNH5019_Init(&mag_motor);

  // Initialize Motor Encoder
  // IMPORTANT: Double check the actual Counts Per Revolution (CPR) of your encoder!
  // If your encoder is 64 CPR and has a 30:1 gearbox, the value is 64 * 30 = 1920.
  uint32_t DE3_CPR = 464.64;
  Encoder_Init(&motor_encoder, &htim2, DE3_CPR);

  // Initialize torq rod driver (starts disabled, coast mode)
  TB9051FTG_Init(&magnetorquer);

  // Motor Control loop tuning parameter (Higher = more aggressive, Lower = smoother but slower)
  float angle_0 = 90.0f;
  float Kp = 1.0f;

  // Test matrix: different duty cycles and polarities
  int duty_cycles[] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
  int num_duties = 10;

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  // Debugging Magnetometer
//  while(1){
//	  MMC5983_Data_Read(&mag_sensor, &mag_data);
//
//	  // Convert to Gauss (adjust sensitivity based on your range setting)
//	  float Bx = mag_data.axes.DX / 16384.0f;
//	  float By = mag_data.axes.DY / 16384.0f;
//	  float Bz = mag_data.axes.DZ / 16384.0f;
//
//	  printf("X: %f, Y: %f, Z: %f \n", Bx, By, Bz);
//  }

  while (1) {
//	  float angle = angle_0; // Starting angle
//	  for (int pos=0; pos<2; pos++) {
//	  angle = angle_0*pos;
	  // Reset magnetometer sample buffers
	  float Bx_bg_sum = 0, By_bg_sum = 0, Bz_bg_sum = 0;
	  float Bx_bg_sq_sum = 0, By_bg_sq_sum = 0, Bz_bg_sq_sum = 0;
	  // Take background measurement
	  for (int i = 0; i < BACKGROUND_SAMPLES; i++) {
		  MMC5983_Data_Read(&mag_sensor, &mag_data);

		  // Convert to Gauss (adjust sensitivity based on your range setting)
		  float Bx = mag_data.axes.DX / 16384.0f;
		  float By = mag_data.axes.DY / 16384.0f;
		  float Bz = mag_data.axes.DZ / 16384.0f;

		  // Accumulate for mean and standard deviation
		  Bx_bg_sum += Bx;  By_bg_sum += By;  Bz_bg_sum += Bz;
		  Bx_bg_sq_sum += Bx*Bx;  By_bg_sq_sum += By*By;  Bz_bg_sq_sum += Bz*Bz;

		  HAL_Delay(10);  // 100 Hz sampling
	  }

	  // Calculate background mean
	  float Bx_bg_mean = Bx_bg_sum / BACKGROUND_SAMPLES;
	  float By_bg_mean = By_bg_sum / BACKGROUND_SAMPLES;
	  float Bz_bg_mean = Bz_bg_sum / BACKGROUND_SAMPLES;
	  // and noise floor (std dev)
	  float Bx_bg_std = sqrt((Bx_bg_sq_sum / BACKGROUND_SAMPLES) - (Bx_bg_mean * Bx_bg_mean));
	  float By_bg_std = sqrt((By_bg_sq_sum / BACKGROUND_SAMPLES) - (By_bg_mean * By_bg_mean));
	  float Bz_bg_std = sqrt((Bz_bg_sq_sum / BACKGROUND_SAMPLES) - (Bz_bg_mean * Bz_bg_mean));
	  // Power on, take measurements
	  for (int duty_idx = 0; duty_idx < num_duties; duty_idx++) {
		  int duty = duty_cycles[duty_idx];
		  // Test both polarities
		  for (int polarity = 0; polarity < 2; polarity++) {
			  TB9051FTG_Polarity_t pol = (polarity == 0) ?
					  TB9051FTG_POLARITY_POSITIVE : TB9051FTG_POLARITY_NEGATIVE;

			  // Configure and enable magnetorquer
			  TB9051FTG_SetPolarity(&magnetorquer, pol);
			  TB9051FTG_SetDutyCycle(&magnetorquer, duty);
			  TB9051FTG_Enable(&magnetorquer);
			  // Wait for coil current to stabilize (critical!)
			  HAL_Delay(1000);  // 1000ms = ~60 PWM cycles at 61.7 Hz

			  // Read actual current (important for correlation!)
			  float actual_current = TB9051FTG_ReadCurrent(&magnetorquer);


			  float Bx_on_sum = 0, By_on_sum = 0, Bz_on_sum = 0;

			  for (int i = 0; i < ON_SAMPLES; i++) {
				  MMC5983_Data_Read(&mag_sensor, &mag_data);

				  float Bx = mag_data.axes.DX / 16384.0f;
				  float By = mag_data.axes.DY / 16384.0f;
				  float Bz = mag_data.axes.DZ / 16384.0f;
				  Bx_on_sum += Bx;
				  By_on_sum += By;
				  Bz_on_sum += Bz;

				  HAL_Delay(10);
			  }

			  // Calculate mean
			  float Bx_on_mean = Bx_on_sum / ON_SAMPLES;
			  float By_on_mean = By_on_sum / ON_SAMPLES;
			  float Bz_on_mean = Bz_on_sum / ON_SAMPLES;
			  // Subtract background to isolate magnetorquer field
			  float Bx_mag = Bx_on_mean - Bx_bg_mean;
			  float By_mag = By_on_mean - By_bg_mean;
			  float Bz_mag = Bz_on_mean - Bz_bg_mean;
			  // Calculate total field magnitude
			  float B_total = sqrt(Bx_mag*Bx_mag + By_mag*By_mag + Bz_mag*Bz_mag);
			  // Read temperature (optional but recommended)
			  // float temp = ReadTemperature();  // If you have a temp sensor

			  // Save to CSV

			  printf("%d,%d,%.3f,%.3f,%.4f,%.4f,%.4f,%.4f\n",
					  duty, polarity, actual_current,
					  Bx_mag, By_mag, Bz_mag, B_total, Bx_bg_std);

			  // Disable magnetorquer
			  TB9051FTG_Disable(&magnetorquer);
			  HAL_Delay(1000);  // Let coil cool slightly
		  }
//		  }
		  // Rotate platform
//		  MoveToAngle(&mag_motor, &motor_encoder, angle, Kp);
		  HAL_Delay(2000);  // Wait for vibrations to settle
	  }
	  // Return home
//	  MoveToAngle(&mag_motor, &motor_encoder, angle_0, Kp);
	  HAL_Delay(2000);  // Wait for vibrations to settle
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_TIM1|RCC_PERIPHCLK_ADC12;
  PeriphClkInit.Adc12ClockSelection = RCC_ADC12PLLCLK_DIV1;
  PeriphClkInit.Tim1ClockSelection = RCC_TIM1CLK_HCLK;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_MultiModeTypeDef multimode = {0};
  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait = DISABLE;
  hadc1.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the ADC multi-mode
  */
  multimode.Mode = ADC_MODE_INDEPENDENT;
  if (HAL_ADCEx_MultiModeConfigChannel(&hadc1, &multimode) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_1;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_HARD_OUTPUT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 7;
  hspi1.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi1.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 17;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 64830;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.BreakFilter = 0;
  sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
  sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
  sBreakDeadTimeConfig.Break2Filter = 0;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&htim1);

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_Encoder_InitTypeDef sConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 0;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 65535;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  sConfig.EncoderMode = TIM_ENCODERMODE_TI12;
  sConfig.IC1Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC1Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC1Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC1Filter = 0;
  sConfig.IC2Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC2Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC2Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC2Filter = 0;
  if (HAL_TIM_Encoder_Init(&htim2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, TB_PWM1_Pin|VNH_INA_Pin|TB_PWM2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(VNH_INB_GPIO_Port, VNH_INB_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : TB_PWM1_Pin VNH_INA_Pin TB_PWM2_Pin */
  GPIO_InitStruct.Pin = TB_PWM1_Pin|VNH_INA_Pin|TB_PWM2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : VNH_INB_Pin */
  GPIO_InitStruct.Pin = VNH_INB_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(VNH_INB_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
/**
  * @brief  Smoothly moves the motor to a target angle and brakes when close.
  * @param  motor: Pointer to the VNH5019 struct.
  * @param  enc: Pointer to the Encoder struct.
  * @param  target_angle: The desired position in degrees (e.g., 90.0 or -90.0).
  * @param  kp: Proportional gain. (Tune this! Start with 5.0 or 10.0).
  */
void MoveToAngle(VNH5019_t *motor, Encoder_t *enc, float target_angle, float kp) {
    float error = target_angle - Encoder_GetAngle(enc);

    // Calculate PWM duty cycle based on how far away we are
    int16_t speed = (int16_t)(error * kp);

    // Clamp speed to safe limits (-100 to 100)
    if (speed > 100) speed = 100;
    if (speed < -100) speed = -100;

    // Deadband: If we are within 0.5 degrees of the target, hard brake to hold position
    if (fabs(error) < 0.5f) {
        VNH5019_HardBrake(motor);
    } else {
        VNH5019_SetSpeed(motor, speed);
    }
}

// Retarget printf to USART2
int _write(int file, char *ptr, int len) {
    (void)file;  // Unused

    // Transmit each character via USART2
    for (int i = 0; i < len; i++) {
        HAL_UART_Transmit(&huart2, (uint8_t *)&ptr[i], 1, HAL_MAX_DELAY);
    }

    return len;
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

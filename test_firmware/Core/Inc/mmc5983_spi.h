/*
MMC5983.h
Created on: Jul 29, 2025
Author: Nathan Netzel
SPDX-License-Identifier: MIT
Copyright (c) 2025 Nathan Netzel
(Original MIT license terms apply — see original file header.)
*/
#ifndef INC_MMC5983_H_
#define INC_MMC5983_H_

/* Fixed: was stm32f4xx_hal.h. Change if you move to another family. */
#include "stm32f3xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* --- Registers --- */
#define MMC_DATA_ADDRESS_INIT       0x00
#define MMC_DATAX0                  0x00
#define MMC_DATAX1                  0x01
#define MMC_DATAY0                  0x02
#define MMC_DATAY1                  0x03
#define MMC_DATAZ0                  0x04
#define MMC_DATAZ1                  0x05
#define MMC_DATAXYZ2                0x06
#define MMC_DATAT                   0x07
#define MMC_STATUS                  0x08
#define MMC_INTERNAL_CONTROL_0      0x09
#define MMC_INTERNAL_CONTROL_1      0x0A
#define MMC_INTERNAL_CONTROL_2      0x0B
#define MMC_INTERNAL_CONTROL_3      0x0C
#define MMC_ID_REG                  0x2F

#define MMC_DEVICE_ID               0x30

/* --- Status register bits --- */
#define MMC_STATUS_MEAS_M_DONE      0x01
#define MMC_STATUS_MEAS_T_DONE      0x02

/* --- Output data rate (CTRL2 bits 2:0) --- */
#define MMC_ODR_0001                0x01
#define MMC_ODR_0010                0x02
#define MMC_ODR_0020                0x03
#define MMC_ODR_0050                0x04
#define MMC_ODR_0100                0x05
#define MMC_ODR_0200                0x06
#define MMC_ODR_1000                0x07
#define MMC_ODR_MASK                0x07

/* --- Bandwidth (CTRL1 bits 1:0) --- */
#define MMC_BW_0100                 0x00
#define MMC_BW_0200                 0x01
#define MMC_BW_0400                 0x02
#define MMC_BW_0800                 0x03
#define MMC_BW_MASK                 0x03

/* --- Periodic SET rate (CTRL2 bits 6:4) --- */
#define MMC_SET_0001                0x00
#define MMC_SET_0025                0x10
#define MMC_SET_0075                0x20
#define MMC_SET_0100                0x30
#define MMC_SET_0250                0x40
#define MMC_SET_0500                0x50
#define MMC_SET_1000                0x60
#define MMC_SET_2000                0x70
#define MMC_PRD_SET_MASK            0x70

/* --- CTRL0 bits --- */
#define MMC_TM_M                    0x01  /* one-shot magnetic measurement (self-clearing) */
#define MMC_TM_T                    0x02  /* one-shot temperature measurement (self-clearing) */
#define MMC_INT_DATA_READY          0x04  /* INT_Meas_Done_EN: route data-ready to INT pin */
#define MMC_SET_OPERATION           0x08  /* self-clearing */
#define MMC_RESET_OPERATION         0x10  /* self-clearing */
#define MMC_AUTO_SET_RESET_ENABLE   0x20

/* --- CTRL2 bits --- */
#define MMC_MEASUREMODE             0x08  /* Cmm_en: continuous mode */
#define MMC_SET_ENABLE              0x80  /* En_prd_set */

/* --- SPI commands / misc --- */
#define MMC_Read_Command            0x80  /* bit7=1: read; address auto-increments on burst */
#define MMC_Write_command           0x00
#define MMC5983_SW_Reset_Mask       0x80  /* CTRL1 bit7, self-clearing */
#define MMC_Timeout                 10    /* ms */

/* --- Conversion constants --- */
#define MMC5983_NULL_FIELD          131072.0f  /* 2^17, zero-field output (18-bit) */
#define MMC5983_LSB_PER_GAUSS_18BIT 16384.0f
#define MMC5983_LSB_PER_GAUSS_16BIT 1024.0f

/* --- Error status --- */
typedef enum {
    MMC_NO_ERROR            = 0x00U,
    MMC_ERROR               = 0x01U,
    MMC_HAL_ERROR           = 0x02U,
    MMC_INV_REG_DATA_READ   = 0x03U,
    MMC_ID_VERIFY_ERROR     = 0x04U,
    MMC_NULL_PTR_ERROR      = 0x05U,
} MMC5983_Error_TypeDef;

/* --- Hardware handle (unchanged layout) --- */
typedef struct {
    SPI_HandleTypeDef *SPIhandler;
    GPIO_TypeDef      *CS_GPIOport;
    uint16_t           CS_GPIOpin;
    uint8_t            SPI_Timeout;
    uint8_t            INT_CTRL_0_Reg;   /* shadow copies of control registers */
    uint8_t            INT_CTRL_1_Reg;
    uint8_t            INT_CTRL_2_Reg;
    uint8_t            INT_CTRL_3_Reg;
} MMC5983_HW_InitTypeDef;

/* Legacy 16-bit data (kept for compatibility).
   NOTE: output is offset-binary; zero field reads 0x8000 (-32768 as int16).
   Field [G] = (DX + 32768) / 1024.0. Prefer the 18-bit API below. */
typedef union {
    struct { int16_t DX; int16_t DY; int16_t DZ; } axes;
    uint8_t raw_data[6];
} MMC5983_Data_TypeDef;

/* Full 18-bit data, unsigned offset-binary, zero field = 131072 */
typedef struct {
    uint32_t X;
    uint32_t Y;
    uint32_t Z;
} MMC5983_Data18_TypeDef;

typedef struct MMC5983_TEMP {
    uint8_t Temp;
} MMC5983_Temp_Data_TypeDef;

/* --- Conversion helpers --- */
static inline float MMC5983_RawToGauss(uint32_t raw18)
{
    return ((float)raw18 - MMC5983_NULL_FIELD) / MMC5983_LSB_PER_GAUSS_18BIT;
}
static inline float MMC5983_RawToCelsius(uint8_t raw)
{
    return -75.0f + 0.8f * (float)raw;   /* datasheet: T[°C] = -75 + 0.8 * Tout */
}

/* --- API --- */
MMC5983_Error_TypeDef MMC5983_Init(MMC5983_HW_InitTypeDef *, uint8_t bw, uint8_t odr);
MMC5983_Error_TypeDef MMC5983_ID_Verify(MMC5983_HW_InitTypeDef *);
MMC5983_Error_TypeDef MMC5983_SW_Reset(MMC5983_HW_InitTypeDef *);
MMC5983_Error_TypeDef MMC5983_Set_Bandwidth(MMC5983_HW_InitTypeDef *, uint8_t);
MMC5983_Error_TypeDef MMC5983_Set_Operation_Rate(MMC5983_HW_InitTypeDef *, uint8_t);
MMC5983_Error_TypeDef MMC5983_Enable_Auto_Set_Reset(MMC5983_HW_InitTypeDef *);
MMC5983_Error_TypeDef MMC5983_Set_Output_DataRate(MMC5983_HW_InitTypeDef *, uint8_t);
MMC5983_Error_TypeDef MMC5983_Set_Continuous_Measurement(MMC5983_HW_InitTypeDef *);
MMC5983_Error_TypeDef MMC5983_Disable_Continuous_Measurement(MMC5983_HW_InitTypeDef *);
MMC5983_Error_TypeDef MMC5983_Set_Interrupt_Measurement(MMC5983_HW_InitTypeDef *);
MMC5983_Error_TypeDef MMC5983_Trigger_Measurement(MMC5983_HW_InitTypeDef *, uint8_t withTemperature);
MMC5983_Error_TypeDef MMC5983_Status_Read(MMC5983_HW_InitTypeDef *, uint8_t *);
MMC5983_Error_TypeDef MMC5983_Is_Data_Ready(MMC5983_HW_InitTypeDef *, uint8_t *);
MMC5983_Error_TypeDef MMC5983_Data_Read(MMC5983_HW_InitTypeDef *, MMC5983_Data_TypeDef *);
MMC5983_Error_TypeDef MMC5983_Data_Read_18bit(MMC5983_HW_InitTypeDef *, MMC5983_Data18_TypeDef *);
MMC5983_Error_TypeDef MMC5983_Temperature_Read(MMC5983_HW_InitTypeDef *, MMC5983_Temp_Data_TypeDef *);
MMC5983_Error_TypeDef MMC5983_SingleRegister_Read(MMC5983_HW_InitTypeDef *, uint8_t, uint8_t *);
MMC5983_Error_TypeDef MMC5983_SingleRegister_Write(MMC5983_HW_InitTypeDef *, uint8_t, uint8_t);
void enableCS_MMC5983(GPIO_TypeDef *, uint16_t);
void disableCS_MMC5983(GPIO_TypeDef *, uint16_t);

#ifdef __cplusplus
}
#endif
#endif /* INC_MMC5983_H_ */

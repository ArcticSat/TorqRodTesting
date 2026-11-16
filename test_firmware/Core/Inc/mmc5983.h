#ifndef INC_MMC5983_I2C_H_
#define INC_MMC5983_I2C_H_

#include "stm32f3xx_hal.h"

// --- I2C Address ---
// Default 7-bit address is 0x30 (0x60 with SA0 pin high)
#define MMC5983_I2C_ADDR_DEFAULT    (0x30 << 1)  // Shifted for HAL (0x30 << 1)

// --- Registers (same as SPI version) ---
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

// --- Device ID ---
#define MMC_DEVICE_ID               0x30

// --- Device Output Data Rate ---
#define MMC_ODR_0001                0x01
#define MMC_ODR_0010                0x02
#define MMC_ODR_0020                0x03
#define MMC_ODR_0050                0x04
#define MMC_ODR_0100                0x05
#define MMC_ODR_0200                0x06
#define MMC_ODR_1000                0x07

// --- Device BW Rate ---
#define MMC_BW_0100                 0x00
#define MMC_BW_0200                 0x01
#define MMC_BW_0400                 0x02
#define MMC_BW_0800                 0x03

// --- Device SET Operation Rate ---
#define MMC_SET_0001                0x00
#define MMC_SET_0025                0x10
#define MMC_SET_0075                0x20
#define MMC_SET_0100                0x30
#define MMC_SET_0250                0x40
#define MMC_SET_0500                0x50
#define MMC_SET_1000                0x60
#define MMC_SET_2000                0x70

// --- Operation Modes ---
#define MMC_MEASUREMODE             0x08
#define MMC_SET_ENABLE              0x80
#define MMC_AUTO_SET_RESET_ENABLE   0x20

// --- Interrupt Map ---
#define MMC_INT_DATA_READY          0x04

// --- Reset Command ---
#define MMC5983_SW_Reset_Mask       0x80

// --- I2C Timeout (ms) ---
#define MMC_Timeout                 100  // Increased for I2C

// --- Error Status Enum ---
typedef enum {
    MMC_NO_ERROR            = 0x00U,
    MMC_ERROR               = 0x01U,
    MMC_HAL_ERROR           = 0x02U,
    MMC_INV_REG_DATA_READ   = 0x03U,
    MMC_ID_VERIFY_ERROR     = 0x04U,
} MMC5983_Error_TypeDef;

// --- Hardware Initialization Structure (I2C version) ---
typedef struct {
    I2C_HandleTypeDef *I2Chandler;      // Pointer to I2C handler (replaces SPI)
    uint16_t I2C_Address;               // 7-bit I2C address (shifted left by 1 for HAL)
    uint8_t INT_CTRL_0_Reg;
    uint8_t INT_CTRL_1_Reg;
    uint8_t INT_CTRL_2_Reg;
    uint8_t INT_CTRL_3_Reg;
} MMC5983_HW_InitTypeDef;

// --- Data Structures (same as SPI version) ---
typedef union {
    struct {
        int16_t DX;
        int16_t DY;
        int16_t DZ;
    } axes;
    uint8_t raw_data[6];
} MMC5983_Data_TypeDef;

typedef struct MMC5983_TEMP {
    uint8_t Temp;
} MMC5983_Temp_Data_TypeDef;

// --- Function Prototypes ---
MMC5983_Error_TypeDef MMC5983_ID_Verify(MMC5983_HW_InitTypeDef *);
MMC5983_Error_TypeDef MMC5983_SW_Reset(MMC5983_HW_InitTypeDef *);
MMC5983_Error_TypeDef MMC5983_Set_Bandwidth(MMC5983_HW_InitTypeDef *, uint8_t);
MMC5983_Error_TypeDef MMC5983_Set_Operation_Rate(MMC5983_HW_InitTypeDef *, uint8_t);
MMC5983_Error_TypeDef MMC5983_Enable_Auto_Set_Reset(MMC5983_HW_InitTypeDef *);
MMC5983_Error_TypeDef MMC5983_Set_Output_DataRate(MMC5983_HW_InitTypeDef *, uint8_t);
MMC5983_Error_TypeDef MMC5983_Set_Continuous_Measurement(MMC5983_HW_InitTypeDef *);
MMC5983_Error_TypeDef MMC5983_Set_Interrupt_Measurement(MMC5983_HW_InitTypeDef *, MMC5983_Data_TypeDef *);
MMC5983_Error_TypeDef MMC5983_Data_Read(MMC5983_HW_InitTypeDef *, MMC5983_Data_TypeDef *);
MMC5983_Error_TypeDef MMC5983_SingleRegister_Read(MMC5983_HW_InitTypeDef *, uint8_t, uint8_t *);
MMC5983_Error_TypeDef MMC5983_SingleRegister_Write(MMC5983_HW_InitTypeDef *, uint8_t, uint8_t);

#endif /* INC_MMC5983_I2C_H_ */

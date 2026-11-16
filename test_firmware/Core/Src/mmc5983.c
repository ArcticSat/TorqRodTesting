#include "mmc5983.h"

/**
 * @brief  Read the MMC ID register and verify it matches expected value
 */
MMC5983_Error_TypeDef MMC5983_ID_Verify(MMC5983_HW_InitTypeDef *h)
{
    uint8_t id = 0;
    MMC5983_Error_TypeDef st = MMC5983_SingleRegister_Read(h, MMC_ID_REG, &id);

    if (st != MMC_NO_ERROR)
        return st;                     /* bus fault, NOT an ID fault */

    return (id == MMC_DEVICE_ID) ? MMC_NO_ERROR : MMC_ID_VERIFY_ERROR;
}

/**
 * @brief  Perform a software reset on the MMC5983 device
 */
MMC5983_Error_TypeDef MMC5983_SW_Reset(MMC5983_HW_InitTypeDef *MMC5983_Handler) {
    if (MMC5983_SingleRegister_Write(MMC5983_Handler, MMC_INTERNAL_CONTROL_1,
                                      MMC5983_SW_Reset_Mask) != MMC_NO_ERROR) {
        return MMC_HAL_ERROR;
    }

    HAL_Delay(15);  // Wait for reset to complete

    // Clear shadow registers
    MMC5983_Handler->INT_CTRL_0_Reg = 0x00;
    MMC5983_Handler->INT_CTRL_1_Reg = 0x00;
    MMC5983_Handler->INT_CTRL_2_Reg = 0x00;
    MMC5983_Handler->INT_CTRL_3_Reg = 0x00;

    return MMC_NO_ERROR;
}

/**
 * @brief  Set the bandwidth of the MMC5983 device
 */
MMC5983_Error_TypeDef MMC5983_Set_Bandwidth(MMC5983_HW_InitTypeDef *MMC5983_Handler,
                                             uint8_t MMC5983_BW_Rate) {
    MMC5983_Handler->INT_CTRL_1_Reg |= MMC5983_BW_Rate;

    if (MMC5983_SingleRegister_Write(MMC5983_Handler, MMC_INTERNAL_CONTROL_1,
                                      MMC5983_Handler->INT_CTRL_1_Reg) != MMC_NO_ERROR)
        return MMC_ERROR;

    return MMC_NO_ERROR;
}

/**
 * @brief  Set the operation rate and enable continuous measurement
 */
MMC5983_Error_TypeDef MMC5983_Set_Operation_Rate(MMC5983_HW_InitTypeDef *MMC5983_Handler,
                                                  uint8_t MMC5983_Set_Rate) {
    MMC5983_Handler->INT_CTRL_2_Reg |= MMC5983_Set_Rate | MMC_SET_ENABLE;

    if (MMC5983_SingleRegister_Write(MMC5983_Handler, MMC_INTERNAL_CONTROL_2,
                                      MMC5983_Handler->INT_CTRL_2_Reg) != MMC_NO_ERROR)
        return MMC_ERROR;

    return MMC_NO_ERROR;
}

/**
 * @brief  Enable automatic set/reset function for each measurement
 */
MMC5983_Error_TypeDef MMC5983_Enable_Auto_Set_Reset(MMC5983_HW_InitTypeDef *MMC5983_Handler) {
    MMC5983_Handler->INT_CTRL_0_Reg |= MMC_AUTO_SET_RESET_ENABLE;

    if (MMC5983_SingleRegister_Write(MMC5983_Handler, MMC_INTERNAL_CONTROL_0,
                                      MMC5983_Handler->INT_CTRL_0_Reg) != MMC_NO_ERROR)
        return MMC_ERROR;

    return MMC_NO_ERROR;
}

/**
 * @brief  Set the MMC5983 output data rate
 */
MMC5983_Error_TypeDef MMC5983_Set_Output_DataRate(MMC5983_HW_InitTypeDef *MMC5983_Handler,
                                                   uint8_t MMC5983_Rate) {
    MMC5983_Handler->INT_CTRL_2_Reg |= MMC5983_Rate;

    if (MMC5983_SingleRegister_Write(MMC5983_Handler, MMC_INTERNAL_CONTROL_2,
                                      MMC5983_Handler->INT_CTRL_2_Reg) != MMC_NO_ERROR)
        return MMC_ERROR;

    return MMC_NO_ERROR;
}

/**
 * @brief  Enable continuous measurement mode
 */
MMC5983_Error_TypeDef MMC5983_Set_Continuous_Measurement(MMC5983_HW_InitTypeDef *MMC5983_Handler) {
    MMC5983_Handler->INT_CTRL_2_Reg |= MMC_MEASUREMODE;

    if (MMC5983_SingleRegister_Write(MMC5983_Handler, MMC_INTERNAL_CONTROL_2,
                                      MMC5983_Handler->INT_CTRL_2_Reg) != MMC_NO_ERROR)
        return MMC_ERROR;

    return MMC_NO_ERROR;
}

/**
 * @brief  Enable interrupt on data ready for MMC5983
 */
MMC5983_Error_TypeDef MMC5983_Set_Interrupt_Measurement(MMC5983_HW_InitTypeDef *MMC5983_Handler,
                                                         MMC5983_Data_TypeDef *MMC5983_Data) {
    MMC5983_Handler->INT_CTRL_0_Reg |= MMC_INT_DATA_READY;

    if (MMC5983_SingleRegister_Write(MMC5983_Handler, MMC_INTERNAL_CONTROL_0,
                                      MMC5983_Handler->INT_CTRL_0_Reg) != MMC_NO_ERROR)
        return MMC_ERROR;

    // Read data to clear interrupt
    MMC5983_Data_Read(MMC5983_Handler, MMC5983_Data);

    return MMC_NO_ERROR;
}

/**
 * @brief  Read X, Y, Z magnetometer data using I2C sequential read
 * @note   I2C sequential read: send register address, then read multiple bytes
 */
MMC5983_Error_TypeDef MMC5983_Data_Read(MMC5983_HW_InitTypeDef *MMC5983_Handler,
                                         MMC5983_Data_TypeDef *MMC5983_Data) {
    uint8_t MMC_Data_Reply[6];

    // I2C sequential read: send starting register address, then read 6 bytes
    if (HAL_I2C_Mem_Read(MMC5983_Handler->I2Chandler,
                          MMC5983_Handler->I2C_Address,
                          MMC_DATAX0,           // Starting register
                          I2C_MEMADD_SIZE_8BIT, // 8-bit register addresses
                          MMC_Data_Reply,       // Buffer to store data
                          6,                    // Read 6 bytes
                          MMC_Timeout) != HAL_OK) {
        return MMC_HAL_ERROR;
    }

    // Parse the data (same as SPI version)
    MMC5983_Data->axes.DX = (int16_t)((MMC_Data_Reply[0] << 8) | MMC_Data_Reply[1]);
    MMC5983_Data->axes.DY = (int16_t)((MMC_Data_Reply[2] << 8) | MMC_Data_Reply[3]);
    MMC5983_Data->axes.DZ = (int16_t)((MMC_Data_Reply[4] << 8) | MMC_Data_Reply[5]);

    return MMC_NO_ERROR;
}

/**
 * @brief  Write a single register using I2C
 * @note   I2C write: send register address + data in one transaction
 */
MMC5983_Error_TypeDef MMC5983_SingleRegister_Write(MMC5983_HW_InitTypeDef *MMC5983_Handler,
                                                    uint8_t MMC5983_Register_Addr,
                                                    uint8_t MMC5983_Write_Data) {
    if (HAL_I2C_Mem_Write(MMC5983_Handler->I2Chandler,
                           MMC5983_Handler->I2C_Address,
                           MMC5983_Register_Addr,    // Register address
                           I2C_MEMADD_SIZE_8BIT,     // 8-bit register addresses
                           &MMC5983_Write_Data,      // Data to write
                           1,                        // Write 1 byte
                           MMC_Timeout) != HAL_OK) {
        return MMC_HAL_ERROR;
    }

    return MMC_NO_ERROR;
}

/**
 * @brief  Read a single register using I2C
 * @note   I2C read: send register address, then read 1 byte
 */
MMC5983_Error_TypeDef MMC5983_SingleRegister_Read(MMC5983_HW_InitTypeDef *MMC5983_Handler,
                                                   uint8_t MMC5983_Register_Addr,
                                                   uint8_t *pData) {
    if (HAL_I2C_Mem_Read(MMC5983_Handler->I2Chandler,
                          MMC5983_Handler->I2C_Address,
                          MMC5983_Register_Addr,    // Register address
                          I2C_MEMADD_SIZE_8BIT,     // 8-bit register addresses
                          pData,                    // Buffer to store data
                          1,                        // Read 1 byte
                          MMC_Timeout) != HAL_OK) {
        return MMC_HAL_ERROR;
    }

    return MMC_NO_ERROR;
}

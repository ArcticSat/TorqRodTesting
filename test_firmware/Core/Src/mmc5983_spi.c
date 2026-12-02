/*
MMC5983.c
Created on: Jul 29, 2025
Author: Nathan Netzel
SPDX-License-Identifier: MIT
Copyright (c) 2025 Nathan Netzel
(Original MIT license terms apply — see original file header.)
*/
#include "mmc5983_spi.h"

/* ---------------- Low-level SPI helpers ---------------- */

void enableCS_MMC5983(GPIO_TypeDef *CS_GPIOport, uint16_t CS_GPIOpin)
{
    HAL_GPIO_WritePin(CS_GPIOport, CS_GPIOpin, GPIO_PIN_RESET);
}

void disableCS_MMC5983(GPIO_TypeDef *CS_GPIOport, uint16_t CS_GPIOpin)
{
    HAL_GPIO_WritePin(CS_GPIOport, CS_GPIOpin, GPIO_PIN_SET);
}

/* Burst read: command byte, then Size bytes (address auto-increments).
   CS is always released, including on error paths. */
static MMC5983_Error_TypeDef MMC5983_ReadBurst(MMC5983_HW_InitTypeDef *h,
                                               uint8_t startAddr,
                                               uint8_t *pData, uint16_t Size)
{
    uint8_t cmd = (uint8_t)(MMC_Read_Command | (startAddr & 0x7FU));

    if ((h == NULL) || (pData == NULL)) return MMC_NULL_PTR_ERROR;

    enableCS_MMC5983(h->CS_GPIOport, h->CS_GPIOpin);
    if (HAL_SPI_Transmit(h->SPIhandler, &cmd, 1, h->SPI_Timeout) != HAL_OK)
    {
        disableCS_MMC5983(h->CS_GPIOport, h->CS_GPIOpin);
        return MMC_HAL_ERROR;
    }
    if (HAL_SPI_Receive(h->SPIhandler, pData, Size, h->SPI_Timeout) != HAL_OK)
    {
        disableCS_MMC5983(h->CS_GPIOport, h->CS_GPIOpin);
        return MMC_HAL_ERROR;
    }
    disableCS_MMC5983(h->CS_GPIOport, h->CS_GPIOpin);
    return MMC_NO_ERROR;
}

MMC5983_Error_TypeDef MMC5983_SingleRegister_Write(MMC5983_HW_InitTypeDef *h,
                                                   uint8_t addr, uint8_t data)
{
    uint8_t cmd = (uint8_t)(MMC_Write_command | (addr & 0x7FU));

    if (h == NULL) return MMC_NULL_PTR_ERROR;

    enableCS_MMC5983(h->CS_GPIOport, h->CS_GPIOpin);
    if (HAL_SPI_Transmit(h->SPIhandler, &cmd, 1, h->SPI_Timeout) != HAL_OK)
    {
        disableCS_MMC5983(h->CS_GPIOport, h->CS_GPIOpin);
        return MMC_HAL_ERROR;
    }
    if (HAL_SPI_Transmit(h->SPIhandler, &data, 1, h->SPI_Timeout) != HAL_OK)
    {
        disableCS_MMC5983(h->CS_GPIOport, h->CS_GPIOpin);
        return MMC_HAL_ERROR;
    }
    disableCS_MMC5983(h->CS_GPIOport, h->CS_GPIOpin);
    return MMC_NO_ERROR;
}

MMC5983_Error_TypeDef MMC5983_SingleRegister_Read(MMC5983_HW_InitTypeDef *h,
                                                  uint8_t addr, uint8_t *pData)
{
    return MMC5983_ReadBurst(h, addr, pData, 1);
}

/* ---------------- Identification / reset ---------------- */

MMC5983_Error_TypeDef MMC5983_ID_Verify(MMC5983_HW_InitTypeDef *h)
{
    uint8_t id = 0;
    MMC5983_Error_TypeDef st = MMC5983_SingleRegister_Read(h, MMC_ID_REG, &id);
    if (st != MMC_NO_ERROR) return st;   /* don't mask comm errors as ID errors */
    return (id == MMC_DEVICE_ID) ? MMC_NO_ERROR : MMC_ID_VERIFY_ERROR;
}

MMC5983_Error_TypeDef MMC5983_SW_Reset(MMC5983_HW_InitTypeDef *h)
{
    if (h == NULL) return MMC_NULL_PTR_ERROR;

    /* SW_RST is self-clearing: write one-shot, never store it in the shadow */
    if (MMC5983_SingleRegister_Write(h, MMC_INTERNAL_CONTROL_1,
                                     MMC5983_SW_Reset_Mask) != MMC_NO_ERROR)
        return MMC_HAL_ERROR;

    HAL_Delay(15);
    h->INT_CTRL_0_Reg = 0x00;
    h->INT_CTRL_1_Reg = 0x00;
    h->INT_CTRL_2_Reg = 0x00;
    h->INT_CTRL_3_Reg = 0x00;
    return MMC_NO_ERROR;
}

/* ---------------- Configuration (masked read-modify-write on shadows) ---------------- */

MMC5983_Error_TypeDef MMC5983_Set_Bandwidth(MMC5983_HW_InitTypeDef *h, uint8_t bw)
{
    if (h == NULL) return MMC_NULL_PTR_ERROR;
    h->INT_CTRL_1_Reg = (uint8_t)((h->INT_CTRL_1_Reg & (uint8_t)~MMC_BW_MASK) |
                                  (bw & MMC_BW_MASK));
    return MMC5983_SingleRegister_Write(h, MMC_INTERNAL_CONTROL_1, h->INT_CTRL_1_Reg);
}

MMC5983_Error_TypeDef MMC5983_Set_Operation_Rate(MMC5983_HW_InitTypeDef *h, uint8_t rate)
{
    if (h == NULL) return MMC_NULL_PTR_ERROR;
    h->INT_CTRL_2_Reg = (uint8_t)((h->INT_CTRL_2_Reg & (uint8_t)~MMC_PRD_SET_MASK) |
                                  (rate & MMC_PRD_SET_MASK) | MMC_SET_ENABLE);
    return MMC5983_SingleRegister_Write(h, MMC_INTERNAL_CONTROL_2, h->INT_CTRL_2_Reg);
}

MMC5983_Error_TypeDef MMC5983_Enable_Auto_Set_Reset(MMC5983_HW_InitTypeDef *h)
{
    if (h == NULL) return MMC_NULL_PTR_ERROR;
    h->INT_CTRL_0_Reg |= MMC_AUTO_SET_RESET_ENABLE;
    return MMC5983_SingleRegister_Write(h, MMC_INTERNAL_CONTROL_0, h->INT_CTRL_0_Reg);
}

MMC5983_Error_TypeDef MMC5983_Set_Output_DataRate(MMC5983_HW_InitTypeDef *h, uint8_t rate)
{
    if (h == NULL) return MMC_NULL_PTR_ERROR;
    h->INT_CTRL_2_Reg = (uint8_t)((h->INT_CTRL_2_Reg & (uint8_t)~MMC_ODR_MASK) |
                                  (rate & MMC_ODR_MASK));
    return MMC5983_SingleRegister_Write(h, MMC_INTERNAL_CONTROL_2, h->INT_CTRL_2_Reg);
}

MMC5983_Error_TypeDef MMC5983_Set_Continuous_Measurement(MMC5983_HW_InitTypeDef *h)
{
    if (h == NULL) return MMC_NULL_PTR_ERROR;
    h->INT_CTRL_2_Reg |= MMC_MEASUREMODE;
    return MMC5983_SingleRegister_Write(h, MMC_INTERNAL_CONTROL_2, h->INT_CTRL_2_Reg);
}

MMC5983_Error_TypeDef MMC5983_Disable_Continuous_Measurement(MMC5983_HW_InitTypeDef *h)
{
    if (h == NULL) return MMC_NULL_PTR_ERROR;
    h->INT_CTRL_2_Reg &= (uint8_t)~MMC_MEASUREMODE;
    return MMC5983_SingleRegister_Write(h, MMC_INTERNAL_CONTROL_2, h->INT_CTRL_2_Reg);
}

/* ---------------- Interrupt / one-shot ---------------- */

MMC5983_Error_TypeDef MMC5983_Set_Interrupt_Measurement(MMC5983_HW_InitTypeDef *h)
{
    uint8_t status;
    if (h == NULL) return MMC_NULL_PTR_ERROR;

    h->INT_CTRL_0_Reg |= MMC_INT_DATA_READY;
    if (MMC5983_SingleRegister_Write(h, MMC_INTERNAL_CONTROL_0,
                                     h->INT_CTRL_0_Reg) != MMC_NO_ERROR)
        return MMC_HAL_ERROR;

    /* INT is cleared by reading the STATUS register (not the data registers) */
    return MMC5983_SingleRegister_Read(h, MMC_STATUS, &status);
}

MMC5983_Error_TypeDef MMC5983_Trigger_Measurement(MMC5983_HW_InitTypeDef *h,
                                                  uint8_t withTemperature)
{
    if (h == NULL) return MMC_NULL_PTR_ERROR;

    /* TM_M / TM_T self-clear in hardware: do NOT persist them in the shadow */
    uint8_t val = (uint8_t)(h->INT_CTRL_0_Reg | MMC_TM_M);
    if (withTemperature) val |= MMC_TM_T;
    return MMC5983_SingleRegister_Write(h, MMC_INTERNAL_CONTROL_0, val);
}

MMC5983_Error_TypeDef MMC5983_Status_Read(MMC5983_HW_InitTypeDef *h, uint8_t *pStatus)
{
    return MMC5983_SingleRegister_Read(h, MMC_STATUS, pStatus);
}

MMC5983_Error_TypeDef MMC5983_Is_Data_Ready(MMC5983_HW_InitTypeDef *h, uint8_t *pReady)
{
    uint8_t status;
    if (pReady == NULL) return MMC_NULL_PTR_ERROR;
    MMC5983_Error_TypeDef st = MMC5983_SingleRegister_Read(h, MMC_STATUS, &status);
    if (st != MMC_NO_ERROR) return st;
    *pReady = (status & MMC_STATUS_MEAS_M_DONE) ? 1U : 0U;
    return MMC_NO_ERROR;
}

/* ---------------- Data acquisition ---------------- */

/* Legacy 16-bit read (upper 16 bits of each axis). Zero field = 0x8000. */
MMC5983_Error_TypeDef MMC5983_Data_Read(MMC5983_HW_InitTypeDef *h,
                                        MMC5983_Data_TypeDef *pData)
{
    uint8_t b[6];
    if (pData == NULL) return MMC_NULL_PTR_ERROR;

    MMC5983_Error_TypeDef st = MMC5983_ReadBurst(h, MMC_DATA_ADDRESS_INIT, b, 6);
    if (st != MMC_NO_ERROR) return st;

    pData->axes.DX = (int16_t)(((uint16_t)b[0] << 8) | b[1]);
    pData->axes.DY = (int16_t)(((uint16_t)b[2] << 8) | b[3]);
    pData->axes.DZ = (int16_t)(((uint16_t)b[4] << 8) | b[5]);
    return MMC_NO_ERROR;
}

/* Full 18-bit read: X0,X1,Y0,Y1,Z0,Z1,XYZ2 (7-byte burst from 0x00).
   XYZ2: bits[7:6]=X[1:0], bits[5:4]=Y[1:0], bits[3:2]=Z[1:0]. */
MMC5983_Error_TypeDef MMC5983_Data_Read_18bit(MMC5983_HW_InitTypeDef *h,
                                              MMC5983_Data18_TypeDef *pData)
{
    uint8_t b[7];
    if (pData == NULL) return MMC_NULL_PTR_ERROR;

    MMC5983_Error_TypeDef st = MMC5983_ReadBurst(h, MMC_DATA_ADDRESS_INIT, b, 7);
    if (st != MMC_NO_ERROR) return st;

    pData->X = ((uint32_t)b[0] << 10) | ((uint32_t)b[1] << 2) | ((uint32_t)(b[6] >> 6) & 0x03U);
    pData->Y = ((uint32_t)b[2] << 10) | ((uint32_t)b[3] << 2) | ((uint32_t)(b[6] >> 4) & 0x03U);
    pData->Z = ((uint32_t)b[4] << 10) | ((uint32_t)b[5] << 2) | ((uint32_t)(b[6] >> 2) & 0x03U);
    return MMC_NO_ERROR;
}

MMC5983_Error_TypeDef MMC5983_Temperature_Read(MMC5983_HW_InitTypeDef *h,
                                               MMC5983_Temp_Data_TypeDef *pData)
{
    if (pData == NULL) return MMC_NULL_PTR_ERROR;
    return MMC5983_ReadBurst(h, MMC_DATAT, &pData->Temp, 1);
}

/* ---------------- Convenience init ---------------- */

MMC5983_Error_TypeDef MMC5983_Init(MMC5983_HW_InitTypeDef *h, uint8_t bw, uint8_t odr)
{
    MMC5983_Error_TypeDef st;
    if ((h == NULL) || (h->SPIhandler == NULL)) return MMC_NULL_PTR_ERROR;

    disableCS_MMC5983(h->CS_GPIOport, h->CS_GPIOpin);

    st = MMC5983_ID_Verify(h);                          if (st != MMC_NO_ERROR) return st;
    st = MMC5983_SW_Reset(h);                           if (st != MMC_NO_ERROR) return st;
    st = MMC5983_Set_Bandwidth(h, bw);                  if (st != MMC_NO_ERROR) return st;
    st = MMC5983_Enable_Auto_Set_Reset(h);              if (st != MMC_NO_ERROR) return st;
    st = MMC5983_Set_Output_DataRate(h, odr);           if (st != MMC_NO_ERROR) return st;
    st = MMC5983_Set_Continuous_Measurement(h);         if (st != MMC_NO_ERROR) return st;
    return MMC_NO_ERROR;
}

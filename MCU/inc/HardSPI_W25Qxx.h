/*
 * YUERAN (‘√»Ω) - CH32V203 ‰÷»æ≥Ã–Ú
 * Copyright (C) 2026 ‹À‘¬ (CinYue)
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#ifndef HardSPI_W25Qxx_H
#define HardSPI_W25Qxx_H





#define W25Qxx_CS_Periph    		RCC_APB2Periph_GPIOB
#define W25Qxx_PinSpeed				GPIO_Speed_50MHz
#define W25Qxx_CS_Port              GPIOB
#define W25Qxx_CS_Pin               GPIO_Pin_0

#define W25Qxx_Flag_Busy            0x01
#define W25Qxx_Cmd_ReadData         0x03
#define W25Qxx_SectorSize           4096
#define W25Qxx_Block_SectorNum      16





#include "ch32v20x.h"





void W25Qxx_Init(void);
void W25Qxx_Start(void);
void W25Qxx_Stop(void);

uint8_t W25Qxx_ReadBusy(void);
uint16_t W25Qxx_GetSectorQuantity(void);

void W25Qxx_ReadData(uint32_t Addr, uint8_t* Dat, uint32_t Length);

void W25Qxx_WriteEnable(FunctionalState NewState);
void W25Qxx_Program(uint32_t Addr, uint8_t* Dat, uint16_t Length);
void W25Qxx_Erase_Chip(void);
void W25Qxx_Erase_Block(uint32_t Addr);
void W25Qxx_Erase_Sector(uint32_t Addr);

void W25Qxx_GetIndex(void);





#endif

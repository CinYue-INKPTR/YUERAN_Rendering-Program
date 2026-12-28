/*
 * YUERAN (‘√»Ω) - CH32V203 ‰÷»æ≥Ã–Ú
 * Copyright (C) 2026 ‹À‘¬ (CinYue)
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#ifndef HardSPI_H
#define HardSPI_H





#include "ch32v20x.h"





#define HardSPI_GPIO_Periph RCC_APB2Periph_GPIOA
#define HardSPI_PinSpeed    GPIO_Speed_50MHz
#define HardSPI_SCK_Port    GPIOA
#define HardSPI_SCK_Pin     GPIO_Pin_5
#define HardSPI_MOSI_Port   GPIOA
#define HardSPI_MOSI_Pin    GPIO_Pin_7
#define HardSPI_MISO_Port   GPIOA
#define HardSPI_MISO_Pin    GPIO_Pin_6

#define HardSPI_SPI_Periph  RCC_APB2Periph_SPI1
#define HardSPI_Port        SPI1





typedef enum {HardSPI_Speed_Flash, HardSPI_Speed_OLED} HardSPI_Speed;





void HardSPI_SpeedChoose(HardSPI_Speed Speed);
void HardSPI_Init(void);
uint8_t HardSPI_SwapBytes(uint8_t Tx_Byte);





#endif

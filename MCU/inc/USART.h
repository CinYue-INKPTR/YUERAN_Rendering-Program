/*
 * YUERAN (‘√»Ω) - CH32V203 ‰÷»æ≥Ã–Ú
 * Copyright (C) 2026 ‹À‘¬ (CinYue)
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#ifndef USART_H
#define USART_H





#include "ch32v20x.h"





void GetRenderingTime(void);
void USART1_SendData(void);
void USART2_SendData(uint8_t* Dat, uint16_t Length);
void USART_SwitchTo(uint8_t PORT);
void USART_Setup(void);





#endif

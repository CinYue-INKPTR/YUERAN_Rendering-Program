/*
 * YUERAN (ÔÃÈ½) - CH32V203 äÖÈ¾³ÌÐò
 * Copyright (C) 2026 ÜËÔÂ (CinYue)
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "HardSPI_W25Qxx.h"
#include "ch32v20x.h"
#include "HardSPI.h"
#include "YUERAN_Define.h"





// Cmd
#define W25Qxx_SRegCmd_Read         0x05
#define W25Qxx_Cmd_WriteEnable      0x06
#define W25Qxx_Cmd_WriteDisable     0x04

#define W25Qxx_Cmd_PageProgram      0x02

#define W25Qxx_Cmd_SectorErase      0x20
#define W25Qxx_Cmd_BlockErase       0xd8
#define W25Qxx_Cmd_ChipErase        0xc7

#define W25Qxx_Cmd_PowerDown        0xb9
#define W25Qxx_Cmd_ReleasePowerDown 0xab

#define W25Qxx_Cmd_DeviceID	    	0x9f

#define Addr_1(Dat)					((uint8_t)((Dat) >> 16))
#define Addr_2(Dat)					((uint8_t)((Dat) >> 8))
#define Addr_3(Dat)					((uint8_t)(Dat))





void W25Qxx_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure = {0};
	
    RCC_APB2PeriphClockCmd(W25Qxx_CS_Periph, ENABLE);
    GPIO_InitStructure.GPIO_Pin = W25Qxx_CS_Pin;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = W25Qxx_PinSpeed;
    GPIO_Init(W25Qxx_CS_Port, &GPIO_InitStructure);
	
	GPIO_SetBits(W25Qxx_CS_Port, W25Qxx_CS_Pin);
}
void W25Qxx_Start(void)	{GPIO_ResetBits(W25Qxx_CS_Port, W25Qxx_CS_Pin);}
void W25Qxx_Stop(void)	{GPIO_SetBits(W25Qxx_CS_Port, W25Qxx_CS_Pin);}






uint8_t W25Qxx_ReadBusy(void)
{
    uint8_t Busy;

    W25Qxx_Start();
    HardSPI_SwapBytes(W25Qxx_SRegCmd_Read);
	Busy = HardSPI_SwapBytes(0xff);
    W25Qxx_Stop();

    return Busy;
}





uint16_t W25Qxx_GetSectorQuantity(void)
{
	uint16_t INFO = 0;
	
	W25Qxx_Start();
	HardSPI_SwapBytes(W25Qxx_Cmd_DeviceID);
	if (HardSPI_SwapBytes(0xff) == 0xef)
	{
	    HardSPI_SwapBytes(0xff);
		INFO = HardSPI_SwapBytes(0xff);
		INFO = 1 << (INFO - 12);
	}
	else
	{
		INFO = 0;
	}
	W25Qxx_Stop();

	return INFO;
}






void W25Qxx_ReadData(uint32_t Addr, uint8_t* Dat, uint32_t Length)
{
	uint32_t i;
	
	W25Qxx_Start();
	HardSPI_SwapBytes(W25Qxx_Cmd_ReadData);
	HardSPI_SwapBytes(Addr_1(Addr));
	HardSPI_SwapBytes(Addr_2(Addr));
	HardSPI_SwapBytes(Addr_3(Addr));
	for(i = 0 ; i < Length ; i++)
	{
		*Dat++ = HardSPI_SwapBytes(0xff);
	}
	W25Qxx_Stop();
}






void W25Qxx_WriteEnable(FunctionalState NewState)
{
	W25Qxx_Start();
	if(NewState == ENABLE) {HardSPI_SwapBytes(W25Qxx_Cmd_WriteEnable);}
	else {HardSPI_SwapBytes(W25Qxx_Cmd_WriteDisable);}
	W25Qxx_Stop();
}





void W25Qxx_Program(uint32_t Addr, uint8_t* Dat, uint16_t Length)
{
	uint16_t i, PageLength;

	if(Length > 256) {Length = 256;}
	
	while(Length)
	{
		// Page program can't cross the 256-Bytes page
		PageLength = 256 - (uint16_t)(Addr & 0xff);
		if(PageLength > Length)	{PageLength = Length;}

		W25Qxx_WriteEnable(ENABLE);
		W25Qxx_Start();
		HardSPI_SwapBytes(W25Qxx_Cmd_PageProgram);
		HardSPI_SwapBytes(Addr_1(Addr));
		HardSPI_SwapBytes(Addr_2(Addr));
		HardSPI_SwapBytes(Addr_3(Addr));
		for(i = 0 ; i < PageLength ; i++) {HardSPI_SwapBytes(*Dat++);}
		W25Qxx_Stop();

		while (W25Qxx_ReadBusy() & W25Qxx_Flag_Busy) {Delay_Ms(1);}

		Addr += PageLength;
		Length -= PageLength;
	}
}






void W25Qxx_Erase_Chip(void)
{
	W25Qxx_Start();
	HardSPI_SwapBytes(W25Qxx_Cmd_ChipErase);
	W25Qxx_Stop();
}






void W25Qxx_Erase_Block(uint32_t Addr)
{
	Addr = Addr << 12;
	W25Qxx_Start();
	HardSPI_SwapBytes(W25Qxx_Cmd_BlockErase);
	HardSPI_SwapBytes(Addr_1(Addr));
	HardSPI_SwapBytes(Addr_2(Addr));
	HardSPI_SwapBytes(Addr_3(Addr));
	W25Qxx_Stop();
}






void W25Qxx_Erase_Sector(uint32_t Addr)
{
	Addr = Addr << 12;
	W25Qxx_Start();
	HardSPI_SwapBytes(W25Qxx_Cmd_SectorErase);
	HardSPI_SwapBytes(Addr_1(Addr));
	HardSPI_SwapBytes(Addr_2(Addr));
	HardSPI_SwapBytes(Addr_3(Addr));
	W25Qxx_Stop();
}





static inline uint8_t W25Qxx_ReadByte(uint32_t Addr)
{
	uint8_t Byte;
	
	W25Qxx_Start();
	HardSPI_SwapBytes(W25Qxx_Cmd_ReadData);
	HardSPI_SwapBytes(Addr_1(Addr));
	HardSPI_SwapBytes(Addr_2(Addr));
	HardSPI_SwapBytes(Addr_3(Addr));
	Byte = HardSPI_SwapBytes(0xff);
	W25Qxx_Stop();

	return Byte;
}





void W25Qxx_GetIndex(void)
{
	uint32_t Addr_p = 0, Addr_tmp = 0xffffffff;
	uint8_t tmp;

	FlashIndex_CNT = 0;
	
    for(uint16_t i = 0 ; i < (FileIndex_SectorNum*W25Qxx_SectorSize/FileIndex_Size) ; i++)
    {
        tmp = W25Qxx_ReadByte(Addr_p);

        if((tmp == 0x00) && ((Addr_tmp == 0xffffffff) || (Addr_p > Addr_tmp))) {Addr_tmp = Addr_p;}
        if(tmp == 0xff)
        {
            Addr_p = (Addr_p + W25Qxx_SectorSize) / W25Qxx_SectorSize;
            Addr_p *= W25Qxx_SectorSize;
        }
        else
        {
            Addr_p += FileIndex_Size;
        }

        if(Addr_p >= FileIndex_SectorNum*W25Qxx_SectorSize) {break;}
    }

    if(Addr_tmp == 0xffffffff) {return;}

    Addr_tmp += FileIndex_Size;
    if(Addr_tmp >= (FileIndex_SectorNum*W25Qxx_SectorSize)) {Addr_tmp = 0;}

    tmp = W25Qxx_ReadByte(Addr_tmp);
    for(uint16_t i = 0 ; tmp != 0xff ; i++)
    {
        FlashIndex_CNT++;
        if(FlashIndex_CNT > FileIndex_Quantity)
        {
            FlashIndex_CNT = FileIndex_Quantity;
            break;
        }

        W25Qxx_ReadData(Addr_tmp + FileIndex_2b_SectorAddr, &FlashIndex[i*FlsIdx_Size], FlsIdx_Size);

        Addr_tmp += FileIndex_Size;
        if(Addr_tmp >= (FileIndex_SectorNum*W25Qxx_SectorSize)) {Addr_tmp = 0;}
        tmp = W25Qxx_ReadByte(Addr_tmp);
    }
}

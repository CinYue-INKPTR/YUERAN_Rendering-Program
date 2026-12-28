/*
 * YUERAN (‘√»Ω) - CH32V203 ‰÷»æ≥Ã–Ú
 * Copyright (C) 2026 ‹À‘¬ (CinYue)
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#ifndef __YUERAN_DEFINE_H__
#define __YUERAN_DEFINE_H__





#include <stdint.h>





// FPS
#define TIM_FPS         50

// Type
#define Type_Disable    0
#define Type_Picture    1
#define Type_ASCIIchr   2
#define Type_GB2312chr  3
#define Type_DrawBlock  4
#define Type_MidFRAME   5

// Layer size INFO
#define E_Layer_Size        16
#define FRAME_PageSize      8
#define FRAME_ListSize      128
#define E_Size              1024
#define Text_ByteLength     32

// MidFRAME
#define MidFRAME_Index_PgSz     0
#define MidFRAME_Index_LsSz     1
#define MidFRAME_Index_PgCnt    2
#define MidFRAME_Index_LsCnt    3

#define MidFRAME_EnSz_p1_Page   0
#define MidFRAME_EnSz_p1_List   1

// Flash index
#define FileIndex_Size         16
#define FileIndex_SectorNum    6
#define FileIndex_Quantity     639
#define FileIndex_ItemDatSz    4
// File index content point
#define FileIndex_10b_AsciiName     0
#define FileIndex_2b_SectorSize     10
#define FileIndex_2b_SectorAddr     12
#define FileIndex_1b_ListSize       14
#define FileIndex_1b_PageSize       15
// Flash indes content pointer
#define FlsIdx_p2_Add		0
#define FlsIdx_p1_Xsize		2
#define FlsIdx_p1_Ysize		3
#define FlsIdx_Size         4

// USART_BUFFER content pointer
#define USART_BUFFER_HeadFlag_p     0
#define USART_BUFFER_ByteLength_p   1
#define USART_BUFFER_CmdNum_p       2
#define USART_BUFFER_CmdData_p      3
#define USART_BUFFER_MidFrmPg       3
#define USART_BUFFER_MidFrmLs       4
#define USART_BUFFER_MidFrmDat      5
// Buffer size INFO
#define USART_BUFFER_Size           256
#define USART_BackData_Size         256

// GlobalFlag
#define GlobalFlag_WaitRendering	0x80
#define GlobalFlag_TimeFull         0x40
#define GlobalFlag_FrameClr		    0x20
#define GlobalFlag_MidFrameClr      0x10
#define GlobalFlag_USART_CmdIn      0x08
#define GlobalFlag_USART_CmdFn      0x04

// Pipeline flag
#define PipelineFlag_AlphaE         0x80
#define PipelineFlag_MidPath        0x01

// MidFRAME INFO
#define MidFRAME_Flag_RollEn                    0x80
#define MidFRAME_Flag_RollDir_1Right_0Left      0x40 // D7 - Direction
#define MidFRAME_Flag_RollValue_1Step_0Freeze   0x20 // D6 - SpeedMode

#define MidFRAME_Flag_GetRollEn(Dat)            ((Dat) & MidFRAME_Flag_RollEn)
#define MidFRAME_Flag_GetRollDir(Dat)           ((Dat) & MidFRAME_Flag_RollDir_1Right_0Left)
#define MidFRAME_Flag_GetRollValueMode(Dat)     ((Dat) & MidFRAME_Flag_RollValue_1Step_0Freeze)
#define MidFRAME_Flag_GetLayer(Dat)             ((Dat) & 0x0f)

#define MidFRAME_RollValue_RollValueFreezeRAISE     0x10
#define MidFRAME_RollValue_GetRollValueStep(Dat)    ((Dat) & 0x0f)
#define MidFRAME_RollValue_GetRollValueFreeze(Dat)  ((Dat) >> 4)





typedef struct
{
    // Type of layer
    // ________________
    // > Type_Disable
    // > Type_Picture
    // > Type_ASCIIchr
    // > Type_GB2312chr
    // > Type_DrawBlock
    // > Type_MidFRAME
    uint8_t Type;

    uint8_t PipelineFlag;

    uint8_t Xsize; // Element X size
    uint8_t Ysize; // Element Y size (Page)

    // Select mode for mixing in EtoFRAME
    // _____________________
    // > MixMode_Coverage
    // > MixMode_OR
    // > MixMode_AND
    // > MixMode_ExclusiveOR
    uint8_t MixMode;

    int8_t Xpos;
    int8_t Xpos_Target;
    uint8_t Xpos_Fcn; // D7~6 select mode, D5~0 value
    uint8_t Xpos_Fcn_SDstep; // X pos SDstep Record
    uint8_t Xpos_Fcn_SUstep; // X pos SUstep Record
    int8_t Ypos;
    int8_t Ypos_Target;
    uint8_t Ypos_Fcn; // D7~6 select mode, D5~0 speed value
    uint8_t Ypos_Fcn_SDstep; // Y pos SDstep Record
    uint8_t Ypos_Fcn_SUstep; // Y pos SUstep Record

    uint8_t Alpha;
    uint8_t Alpha_Target;
    uint8_t Alpha_Fcn; // D7~5 select mode,  D4 uniform-speed/#nonstop, D3~0 speed value

	uint8_t Block_Xsize;
	uint8_t Block_Xsize_Target;
	uint8_t Block_Xsize_Fcn; // D7~6 select mode, D5~0 speed value
    uint8_t Block_Xsize_Fcn_SDstep; // X size SDstep Record
    uint8_t Block_Xsize_Fcn_SUstep; // X size SUstep Record
	
	uint8_t Block_Ysize;
	uint8_t Block_Ysize_Target;
	uint8_t Block_Ysize_Fcn; // D7~6 select mode, D5~0 speed value
    uint8_t Block_Ysize_Fcn_SDstep; // Y size SDstep Record
    uint8_t Block_Ysize_Fcn_SUstep; // Y size SUstep Record
	 
    // D7 beveled / #rounded corners, D6~0 value
    // __________________________
    // | Corners    | Value
    // --------------------------
    // | Beveled    | 0~8 (|0x80)
    // | Rounded    | 0~6
    uint8_t Block_Corners;

    uint16_t Flash_Item;

    uint16_t Picture_Add;

    uint8_t Text[Text_ByteLength];
    uint8_t Text_Length;
    
    uint16_t StreamAdd;
    uint16_t StreamAdd_Target;
    uint8_t StreamAdd_Fcn; // D7~6 select mode, D5~0 speed value
    uint8_t StreamAdd_Fcn_SUstep;
    uint16_t Stream_Attributes; // D15 direction, D14 circulation, D13~7 step-length, D6~0 frame-freeze-value
    uint8_t Stream_Pause; // D7 Stream pause flag, D6~0 frame-freeze-value count
    int32_t StreamOffset; // Stream offset value
} Element;





extern Element E_Layer[E_Layer_Size];
extern volatile uint8_t MidFRAME_Index[4];
extern volatile uint8_t MidFRAME[FRAME_PageSize][FRAME_ListSize];
extern uint8_t MidFRAME_Flag; // D7 Enable, D6 Direction, D5 SpeedMode, D3~0 Layer
extern uint8_t MidFRAME_RollValue; // D7~4 frame-freeze-value count, D3~0 value
extern uint8_t FRAME[FRAME_PageSize][FRAME_ListSize];
extern uint8_t E[E_Size];
extern uint16_t RenderingTime;

extern uint8_t FlashIndex[FileIndex_Quantity * FileIndex_ItemDatSz];
extern uint16_t FlashIndex_CNT;

extern volatile uint8_t USART_BUFFER[USART_BUFFER_Size];
extern volatile uint8_t USART_BUFFER_CNT;
extern volatile uint8_t USART_BUFFER_TomeoutCNT;
extern uint8_t USART_BackData[USART_BackData_Size];
extern uint8_t BackData_Head;

extern volatile uint8_t GlobalFlag;





void NVIC_Interrupt_GroupInit(void);





#endif

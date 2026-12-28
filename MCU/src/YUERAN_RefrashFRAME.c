/*
 * YUERAN (‘√»Ω) - CH32V203 ‰÷»æ≥Ã–Ú
 * Copyright (C) 2026 ‹À‘¬ (CinYue)
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "YUERAN_RefrashFRAME.h"
#include <stdint.h>
#include "YUERAN_Define.h"
#include "OLEDspi.h"
#include "HardSPI.h"





// Push the full-screen cache FRAME onto the screen
void RefrashFRAME(void)
{
    uint8_t i, j;

    OLED_Draw_CmdHead_WholeArea();
    for(i = 0 ; i < FRAME_PageSize ; i++)
    {
        for(j = 0 ; j < FRAME_ListSize ; j++) {OLED_Draw_CmdData(FRAME[i][j]);}
    }
    OLED_Draw_CmdTail();

    if(GlobalFlag & GlobalFlag_FrameClr)
    {
        for(i = 0 ; i < FRAME_PageSize ; i++)
        {
            for(j = 0 ; j < FRAME_ListSize ; j++) {FRAME[i][j] = 0;}
        }
    }

    if(GlobalFlag & GlobalFlag_MidFrameClr)
    {
        for(i = 0 ; i < E_Layer[MidFRAME_Flag_GetLayer(MidFRAME_Flag)].Ysize ; i++)
        {
            for(j = 0 ; j < E_Layer[MidFRAME_Flag_GetLayer(MidFRAME_Flag)].Xsize ; j++) {MidFRAME[i][j] = 0;}
        }
    }
}

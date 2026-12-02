#include "types.h"

extern u16 gGXState[];
extern void GX_VRAMCNT_SetLCDC_(u32);

#define R(a) (*(volatile u8 *)(a))

void GX_SetBankForBG(s32 bankMask)
{
    gGXState[0] = ~bankMask & (gGXState[0] | gGXState[1]);
    gGXState[1] = bankMask;
    switch (bankMask) {
    case 8:
        R(0x4000243) = 0x81;
        break;
    case 12:
        R(0x4000243) = 0x89;
    case 4:
        R(0x4000242) = 0x81;
        break;
    case 14:
        R(0x4000243) = 0x91;
    case 6:
        R(0x4000242) = 0x89;
    case 2:
        R(0x4000241) = 0x81;
        break;
    case 15:
        R(0x4000243) = 0x99;
    case 7:
        R(0x4000242) = 0x91;
    case 3:
        R(0x4000241) = 0x89;
    case 1:
        R(0x4000240) = 0x81;
        break;
    case 11:
        R(0x4000240) = 0x81;
        R(0x4000241) = 0x89;
        R(0x4000243) = 0x91;
        break;
    case 13:
        R(0x4000243) = 0x91;
    case 5:
        R(0x4000240) = 0x81;
        R(0x4000242) = 0x89;
        break;
    case 9:
        R(0x4000240) = 0x81;
        R(0x4000243) = 0x89;
        break;
    case 10:
        R(0x4000241) = 0x81;
        R(0x4000243) = 0x89;
        break;
    case 0x70:
        R(0x4000246) = 0x99;
    case 0x30:
        R(0x4000245) = 0x91;
    case 0x10:
        R(0x4000244) = 0x81;
        break;
    case 0x50:
        R(0x4000246) = 0x91;
        R(0x4000244) = 0x81;
        break;
    case 0x60:
        R(0x4000246) = 0x89;
    case 0x20:
        R(0x4000245) = 0x81;
        break;
    case 0x40:
        R(0x4000246) = 0x81;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gGXState[0]);
}

#include "types.h"
extern u16 gGXState[];
extern void GX_VRAMCNT_SetLCDC_(u32);
void GX_SetBankForTex(s32 m) {
    gGXState[0] = ~m & (gGXState[0] | gGXState[4]);
    gGXState[4] = m;
    if (m == 0) {
        *(vu16 *)0x04000060 &= 0xcffe;
    } else {
        *(vu16 *)0x04000060 = (*(vu16 *)0x04000060 & ~0x3000) | 1;
        switch (m) {
        case 0:
            break;
        case 5:
            *(vu8 *)0x04000240 = 0x83;
            *(vu8 *)0x04000242 = 0x8b;
            break;
        case 9:
            *(vu8 *)0x04000240 = 0x83;
            *(vu8 *)0x04000243 = 0x8b;
            break;
        case 10:
            *(vu8 *)0x04000241 = 0x83;
            *(vu8 *)0x04000243 = 0x8b;
            break;
        case 11:
            *(vu8 *)0x04000240 = 0x83;
            *(vu8 *)0x04000241 = 0x8b;
            *(vu8 *)0x04000243 = 0x93;
            break;
        case 13:
            *(vu8 *)0x04000240 = 0x83;
            *(vu8 *)0x04000242 = 0x8b;
            *(vu8 *)0x04000243 = 0x93;
            break;
        case 8:
            *(vu8 *)0x04000243 = 0x83;
            break;
        case 12:
            *(vu8 *)0x04000243 = 0x8b;
        case 4:
            *(vu8 *)0x04000242 = 0x83;
            break;
        case 14:
            *(vu8 *)0x04000243 = 0x93;
        case 6:
            *(vu8 *)0x04000242 = 0x8b;
        case 2:
            *(vu8 *)0x04000241 = 0x83;
            break;
        case 15:
            *(vu8 *)0x04000243 = 0x9b;
        case 7:
            *(vu8 *)0x04000242 = 0x93;
        case 3:
            *(vu8 *)0x04000241 = 0x8b;
        case 1:
            *(vu8 *)0x04000240 = 0x83;
            break;
        }
    }
    GX_VRAMCNT_SetLCDC_(gGXState[0]);
}

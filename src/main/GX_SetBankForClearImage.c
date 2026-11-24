#include "types.h"
extern u16 gGXState[];
extern void GX_VRAMCNT_SetLCDC_(u32);
void GX_SetBankForClearImage(s32 m) {
    gGXState[0] = ~m & (gGXState[0] | gGXState[6]);
    gGXState[6] = m;
    switch (m) {
    case 3:
        *(vu8 *)0x04000240 = 0x93;
    case 2:
        *(vu8 *)0x04000241 = 0x9b;
        *(vu16 *)0x04000060 |= 0x4000;
        break;
    case 12:
        *(vu8 *)0x04000242 = 0x93;
    case 8:
        *(vu8 *)0x04000243 = 0x9b;
        *(vu16 *)0x04000060 |= 0x4000;
        break;
    case 0:
        *(vu16 *)0x04000060 &= ~0x4000;
        break;
    case 1:
        *(vu8 *)0x04000240 = 0x9b;
        *(vu16 *)0x04000060 |= 0x4000;
        break;
    case 4:
        *(vu8 *)0x04000242 = 0x9b;
        *(vu16 *)0x04000060 |= 0x4000;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gGXState[0]);
}

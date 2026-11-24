#include "types.h"
extern u16 gGXState[];
extern void GX_VRAMCNT_SetLCDC_(u32);
void GX_SetBankForBGExtPltt(s32 m) {
    gGXState[0] = ~m & (gGXState[0] | gGXState[7]);
    gGXState[7] = m;
    switch (m) {
    case 0x10:
        *(vu32 *)0x04000000 |= 0x40000000;
        *(vu8 *)0x04000244 = 0x84;
        break;
    case 0x40:
        *(vu32 *)0x04000000 |= 0x40000000;
        *(vu8 *)0x04000246 = 0x8c;
        break;
    case 0x60:
        *(vu8 *)0x04000246 = 0x8c;
    case 0x20:
        *(vu8 *)0x04000245 = 0x84;
        *(vu32 *)0x04000000 |= 0x40000000;
        break;
    case 0:
        *(vu32 *)0x04000000 &= ~0x40000000;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gGXState[0]);
}

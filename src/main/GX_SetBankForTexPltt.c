#include "types.h"
extern u16 gGXState[];
extern void GX_VRAMCNT_SetLCDC_(u32);
void GX_SetBankForTexPltt(s32 m) {
    gGXState[0] = ~m & (gGXState[0] | gGXState[5]);
    gGXState[5] = m;
    switch (m) {
    case 0x60:
        *(vu8 *)0x04000246 = 0x8b;
    case 0x20:
        *(vu8 *)0x04000245 = 0x83;
        break;
    case 0x40:
        *(vu8 *)0x04000246 = 0x83;
        break;
    case 0x70:
        *(vu8 *)0x04000246 = 0x9b;
    case 0x30:
        *(vu8 *)0x04000245 = 0x93;
    case 0x10:
        *(vu8 *)0x04000244 = 0x83;
        break;
    case 0:
        break;
    }
    GX_VRAMCNT_SetLCDC_(gGXState[0]);
}

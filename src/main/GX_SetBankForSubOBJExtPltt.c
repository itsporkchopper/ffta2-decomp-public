#include "types.h"
extern u16 gGXState[];
extern void GX_VRAMCNT_SetLCDC_(u32);
void GX_SetBankForSubOBJExtPltt(s32 m) {
    gGXState[0] = ~m & (gGXState[0] | gGXState[12]);
    gGXState[12] = m;
    if (m != 0) {
        if (m == 0x100) {
            *(vu32 *)0x04001000 |= 0x80000000;
            *(vu8 *)0x04000249 = 0x83;
        }
    } else {
        *(vu32 *)0x04001000 &= ~0x80000000;
    }
    GX_VRAMCNT_SetLCDC_(gGXState[0]);
}

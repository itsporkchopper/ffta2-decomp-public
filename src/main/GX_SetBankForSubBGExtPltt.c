#include "types.h"
extern u16 gGXState[];
extern void GX_VRAMCNT_SetLCDC_(u32);
void GX_SetBankForSubBGExtPltt(s32 m) {
    gGXState[0] = ~m & (gGXState[0] | gGXState[11]);
    gGXState[11] = m;
    if (m != 0) {
        if (m == 0x80) {
            *(vu32 *)0x04001000 |= 0x40000000;
            *(vu8 *)0x04000248 = 0x82;
        }
    } else {
        *(vu32 *)0x04001000 &= ~0x40000000;
    }
    GX_VRAMCNT_SetLCDC_(gGXState[0]);
}

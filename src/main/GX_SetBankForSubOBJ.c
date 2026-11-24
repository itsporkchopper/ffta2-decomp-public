#include "types.h"
extern u16 gGXState[];
extern void GX_VRAMCNT_SetLCDC_(u32);
void GX_SetBankForSubOBJ(s32 m) {
    gGXState[0] = ~m & (gGXState[0] | gGXState[10]);
    gGXState[10] = m;
    switch (m) {
    case 0:
        break;
    case 8:
        *(vu8 *)0x04000243 = 0x84;
        break;
    case 0x100:
        *(vu8 *)0x04000249 = 0x82;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gGXState[0]);
}

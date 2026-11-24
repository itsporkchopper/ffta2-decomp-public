#include "types.h"
extern u16 gGXState;
extern void GX_VRAMCNT_SetLCDC_(u32);
void GX_SetBankForLCDC(u32 m) {
    gGXState |= m;
    GX_VRAMCNT_SetLCDC_(m);
}

#include "types.h"
extern u16 gGXState;
extern void GX_VRAMCNT_SetLCDC_(u32);
u32 resetBankForX_(u16 *p) {
    u16 v = *p;
    *p = 0;
    gGXState |= v;
    GX_VRAMCNT_SetLCDC_(v);
    return v;
}

#include "types.h"
extern u16 gGxSubObjExtPaletteVramBanks;
extern u32 resetBankForX_(u16 *);
u32 GX_ResetBankForSubOBJExtPltt(void) {
    *(vu32 *)0x04001000 &= ~0x80000000;
    return resetBankForX_(&gGxSubObjExtPaletteVramBanks);
}

#include "types.h"
extern u16 gGxSubObjExtPaletteVramBanks;
extern u32 disableBankForX_(u16 *);
u32 GX_DisableBankForSubOBJExtPltt(void) {
    *(vu32 *)0x04001000 &= ~0x80000000;
    return disableBankForX_(&gGxSubObjExtPaletteVramBanks);
}

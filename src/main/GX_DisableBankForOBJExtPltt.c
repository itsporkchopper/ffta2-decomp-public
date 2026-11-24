#include "types.h"
extern u16 gGxObjExtPaletteVramBanks;
extern u32 disableBankForX_(u16 *);
u32 GX_DisableBankForOBJExtPltt(void) {
    *(vu32 *)0x04000000 &= ~0x80000000;
    return disableBankForX_(&gGxObjExtPaletteVramBanks);
}

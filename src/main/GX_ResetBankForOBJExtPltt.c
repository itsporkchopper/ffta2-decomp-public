#include "types.h"
extern u16 gGxObjExtPaletteVramBanks;
extern u32 resetBankForX_(u16 *);
u32 GX_ResetBankForOBJExtPltt(void) {
    *(vu32 *)0x04000000 &= ~0x80000000;
    return resetBankForX_(&gGxObjExtPaletteVramBanks);
}

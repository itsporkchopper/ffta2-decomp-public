#include "types.h"
extern u16 gGxBgExtPaletteVramBanks;
extern u32 resetBankForX_(u16 *);
u32 GX_ResetBankForBGExtPltt(void) {
    *(vu32 *)0x04000000 &= ~0x40000000;
    return resetBankForX_(&gGxBgExtPaletteVramBanks);
}

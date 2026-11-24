#include "types.h"
extern u16 gGxBgExtPaletteVramBanks;
extern u32 disableBankForX_(u16 *);
u32 GX_DisableBankForBGExtPltt(void) {
    *(vu32 *)0x04000000 &= ~0x40000000;
    return disableBankForX_(&gGxBgExtPaletteVramBanks);
}

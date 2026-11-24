#include "types.h"
extern u16 gGxSubBgExtPaletteVramBanks;
extern u32 disableBankForX_(u16 *);
u32 GX_DisableBankForSubBGExtPltt(void) {
    *(vu32 *)0x04001000 &= ~0x40000000;
    return disableBankForX_(&gGxSubBgExtPaletteVramBanks);
}

#include "types.h"
extern u16 gGxSubBgExtPaletteVramBanks;
extern u32 resetBankForX_(u16 *);
u32 GX_ResetBankForSubBGExtPltt(void) {
    *(vu32 *)0x04001000 &= ~0x40000000;
    return resetBankForX_(&gGxSubBgExtPaletteVramBanks);
}

#include "types.h"
extern u16 gGxTexturePaletteVramBanks;
extern u32 resetBankForX_(u16 *);
u32 GX_ResetBankForTexPltt(void) {
    return resetBankForX_(&gGxTexturePaletteVramBanks);
}

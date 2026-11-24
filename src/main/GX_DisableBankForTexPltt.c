#include "types.h"
extern u16 gGxTexturePaletteVramBanks;
extern u32 disableBankForX_(u16 *);
u32 GX_DisableBankForTexPltt(void) {
    return disableBankForX_(&gGxTexturePaletteVramBanks);
}

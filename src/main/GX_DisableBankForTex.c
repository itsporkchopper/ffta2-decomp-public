#include "types.h"
extern u16 gGxTextureVramBanks;
extern u32 disableBankForX_(u16 *);
u32 GX_DisableBankForTex(void) {
    return disableBankForX_(&gGxTextureVramBanks);
}

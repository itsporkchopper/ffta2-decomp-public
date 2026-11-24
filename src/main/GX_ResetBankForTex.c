#include "types.h"
extern u16 gGxTextureVramBanks;
extern u32 resetBankForX_(u16 *);
u32 GX_ResetBankForTex(void) {
    return resetBankForX_(&gGxTextureVramBanks);
}

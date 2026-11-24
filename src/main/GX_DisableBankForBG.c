#include "types.h"
extern u16 gGxBgVramBanks;
extern u32 disableBankForX_(u16 *);
u32 GX_DisableBankForBG(void) {
    return disableBankForX_(&gGxBgVramBanks);
}

#include "types.h"
extern u16 gGxSubBgVramBanks;
extern u32 disableBankForX_(u16 *);
u32 GX_DisableBankForSubBG(void) {
    return disableBankForX_(&gGxSubBgVramBanks);
}

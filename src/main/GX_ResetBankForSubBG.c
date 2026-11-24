#include "types.h"
extern u16 gGxSubBgVramBanks;
extern u32 resetBankForX_(u16 *);
u32 GX_ResetBankForSubBG(void) {
    return resetBankForX_(&gGxSubBgVramBanks);
}

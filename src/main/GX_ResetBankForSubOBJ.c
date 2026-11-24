#include "types.h"
extern u16 gGxSubObjVramBanks;
extern u32 resetBankForX_(u16 *);
u32 GX_ResetBankForSubOBJ(void) {
    return resetBankForX_(&gGxSubObjVramBanks);
}

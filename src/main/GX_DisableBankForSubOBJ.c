#include "types.h"
extern u16 gGxSubObjVramBanks;
extern u32 disableBankForX_(u16 *);
u32 GX_DisableBankForSubOBJ(void) {
    return disableBankForX_(&gGxSubObjVramBanks);
}

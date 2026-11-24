#include "types.h"
extern u16 gGxObjVramBanks;
extern u32 disableBankForX_(u16 *);
u32 GX_DisableBankForOBJ(void) {
    return disableBankForX_(&gGxObjVramBanks);
}

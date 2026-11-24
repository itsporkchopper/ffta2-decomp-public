#include "types.h"
extern u16 gGxClearImageVramBanks;
extern u32 disableBankForX_(u16 *);
u32 GX_DisableBankForClearImage(void) {
    return disableBankForX_(&gGxClearImageVramBanks);
}

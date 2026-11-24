#include "types.h"
extern u16 gGxClearImageVramBanks;
extern u32 resetBankForX_(u16 *);
u32 GX_ResetBankForClearImage(void) {
    return resetBankForX_(&gGxClearImageVramBanks);
}

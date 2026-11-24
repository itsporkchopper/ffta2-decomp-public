#include "types.h"
extern u16 data_0211e8f0;
extern u32 disableBankForX_(u16 *);
u32 GX_DisableBankForClearImage(void) {
    return disableBankForX_(&data_0211e8f0);
}

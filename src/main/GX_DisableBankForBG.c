#include "types.h"
extern u16 data_0211e8e6;
extern u32 disableBankForX_(u16 *);
u32 GX_DisableBankForBG(void) {
    return disableBankForX_(&data_0211e8e6);
}

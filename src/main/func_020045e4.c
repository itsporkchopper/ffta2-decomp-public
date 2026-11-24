#include "types.h"
extern u16 data_0211e8f8;
extern u32 disableBankForX_(u16 *);
u32 func_020045e4(void) {
    return disableBankForX_(&data_0211e8f8);
}

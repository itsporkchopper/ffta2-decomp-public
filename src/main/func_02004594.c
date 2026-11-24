#include "types.h"
extern u16 data_0211e8ee;
extern u32 disableBankForX_(u16 *);
u32 func_02004594(void) {
    return disableBankForX_(&data_0211e8ee);
}

#include "types.h"
extern u16 data_0211e8ee;
extern u32 resetBankForX_(u16 *);
u32 func_02004390(void) {
    return resetBankForX_(&data_0211e8ee);
}

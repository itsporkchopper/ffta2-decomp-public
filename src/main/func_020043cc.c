#include "types.h"
extern u16 data_0211e8f8;
extern u32 resetBankForX_(u16 *);
u32 func_020043cc(void) {
    return resetBankForX_(&data_0211e8f8);
}

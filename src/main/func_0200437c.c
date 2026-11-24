#include "types.h"
extern u16 data_0211e8ec;
extern u32 resetBankForX_(u16 *);
u32 func_0200437c(void) {
    return resetBankForX_(&data_0211e8ec);
}

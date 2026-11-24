#include "types.h"
extern u16 data_0211e8ee;
extern u32 resetBankForX_(u16 *);
u32 GX_ResetBankForTexPltt(void) {
    return resetBankForX_(&data_0211e8ee);
}

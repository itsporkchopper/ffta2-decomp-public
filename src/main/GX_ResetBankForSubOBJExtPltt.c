#include "types.h"
extern u16 data_0211e8fc;
extern u32 resetBankForX_(u16 *);
u32 GX_ResetBankForSubOBJExtPltt(void) {
    *(vu32 *)0x04001000 &= ~0x80000000;
    return resetBankForX_(&data_0211e8fc);
}

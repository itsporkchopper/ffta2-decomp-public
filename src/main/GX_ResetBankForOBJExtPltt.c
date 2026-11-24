#include "types.h"
extern u16 data_0211e8f4;
extern u32 resetBankForX_(u16 *);
u32 GX_ResetBankForOBJExtPltt(void) {
    *(vu32 *)0x04000000 &= ~0x80000000;
    return resetBankForX_(&data_0211e8f4);
}

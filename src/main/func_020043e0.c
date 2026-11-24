#include "types.h"
extern u16 data_0211e8fa;
extern u32 resetBankForX_(u16 *);
u32 func_020043e0(void) {
    *(vu32 *)0x04001000 &= ~0x40000000;
    return resetBankForX_(&data_0211e8fa);
}

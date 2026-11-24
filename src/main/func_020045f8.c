#include "types.h"
extern u16 data_0211e8fa;
extern u32 disableBankForX_(u16 *);
u32 func_020045f8(void) {
    *(vu32 *)0x04001000 &= ~0x40000000;
    return disableBankForX_(&data_0211e8fa);
}

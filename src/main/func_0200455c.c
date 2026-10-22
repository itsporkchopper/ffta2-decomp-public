#include "types.h"
extern u16 data_0211e8f4;
extern u32 func_02004430(u16 *);
u32 func_0200455c(void) {
    *(vu32 *)0x04000000 &= ~0x80000000;
    return func_02004430(&data_0211e8f4);
}

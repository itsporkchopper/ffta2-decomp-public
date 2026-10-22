#include "types.h"
extern u16 data_0211e8f2;
extern u32 func_02004430(u16 *);
u32 func_02004538(void) {
    *(vu32 *)0x04000000 &= ~0x40000000;
    return func_02004430(&data_0211e8f2);
}

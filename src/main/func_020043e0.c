#include "types.h"
extern u16 data_0211e8fa;
extern u32 func_02004300(u16 *);
u32 func_020043e0(void) {
    *(vu32 *)0x04001000 &= ~0x40000000;
    return func_02004300(&data_0211e8fa);
}

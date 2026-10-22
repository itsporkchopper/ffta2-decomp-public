#include "types.h"
extern u16 data_0211e8f2;
extern u32 func_02004300(u16 *);
u32 func_02004334(void) {
    *(vu32 *)0x04000000 &= ~0x40000000;
    return func_02004300(&data_0211e8f2);
}

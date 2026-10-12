#include "types.h"
extern u8 *data_ov003_0213f0a0;
extern void func_ov003_0213eb88();
extern u32 func_0201db30();
void func_ov003_0213ebdc(u8 a)
{
    data_ov003_0213f0a0[0x8375] = a;
    *(u32 *)(data_ov003_0213f0a0 + 0x1b8) = func_0201db30(6, func_ov003_0213eb88, 0x400, 0xa3);
}

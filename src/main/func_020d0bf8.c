#include "types.h"
extern u8 *func_020d0be4(void);
extern void BitArray_Test(u8 *, u32);
void func_020d0bf8(u32 a)
{
    if (a > 0x7ff) a = 0x7ff;
    BitArray_Test(func_020d0be4(), a);
}

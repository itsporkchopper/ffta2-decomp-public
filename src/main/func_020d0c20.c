#include "types.h"
extern u8 *func_020d0be4(void);
extern void BitArray_Set(u8 *, u32, u32);
void func_020d0c20(u32 a, u32 b)
{
    if (a > 0x7ff) a = 0x7ff;
    BitArray_Set(func_020d0be4(), a, b);
}

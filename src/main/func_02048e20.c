#include "types.h"
extern void *func_020cb560(u32 a);
extern void BitArray_Test(void *p, u32 n);
void func_02048e20(u32 a)
{
    BitArray_Test(func_020cb560(0xcc), a * 2);
}

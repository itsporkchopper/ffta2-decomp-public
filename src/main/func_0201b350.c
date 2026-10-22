#include "types.h"

extern u32 data_02123dc0[];

void func_0201b350(u32 n)
{
    data_02123dc0[1] &= ~(1 << n);
}

#include "types.h"

extern u32 data_02123dc0[];
extern void func_02009c10(u32 a, u32 b);

void func_0201b304(u32 m)
{
    if (m == 0) {
        return;
    }
    func_02009c10(m, 0);
    data_02123dc0[2] &= ~m;
}

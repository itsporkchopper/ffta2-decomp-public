#include "types.h"

extern u8 data_0211e87c[];
extern void func_021121f0(u32 a);

void func_021114bc(u32 a)
{
    func_021121f0(1);
    data_0211e87c[0xc] = a;
    if ((s32)a >= 5) {
        data_0211e87c[0xc] = 4;
    }
}

#include "types.h"

extern u16 data_02126160;
extern u16 data_0212615c;
extern u16 data_02126162;
extern u16 data_0212615e;
extern void func_02101230(u32 a);

void func_0201f4f8(u32 a)
{
    u16 x = data_02126160;
    u16 y = data_0212615c;
    data_02126162 = x;
    *(&data_02126162 + 1) = y;
    data_0212615e = a | 0x8000;
    func_02101230(a);
}

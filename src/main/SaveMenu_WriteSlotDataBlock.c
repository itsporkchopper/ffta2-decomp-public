#include "types.h"

extern void func_0210d16c(u32 a, u32 b, u32 c, u32 d, u32 e);

void SaveMenu_WriteSlotDataBlock(u32 a, u32 b, u32 c, u32 d)
{
    func_0210d16c(a, d, c, 0x1608, b * 0x1608 + 0xd1d8);
}

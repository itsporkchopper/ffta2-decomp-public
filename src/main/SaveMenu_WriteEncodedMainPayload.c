#include "types.h"

extern void func_0210d16c(u32 a, u32 b, u32 c, u32 d, u32 e);

void SaveMenu_WriteEncodedMainPayload(u32 a, u32 idx, u32 c, u32 d)
{
    func_0210d16c(a, d, c, 0x3408, idx * 0x3408 + 0x1b8);
}

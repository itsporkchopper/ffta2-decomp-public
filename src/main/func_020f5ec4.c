#include "types.h"
extern struct { u32 p; u32 f4; u32 f8; } data_02131b60;
extern void func_020f4af8(u32);
void func_020f5ec4(u32 x)
{
    if (data_02131b60.f4 != 0) {
        return;
    }
    func_020f4af8(x);
}

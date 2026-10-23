#include "types.h"
extern struct { u32 p; u32 f4; u32 f8; } data_02131b60;
extern s32 func_020f4d04();
extern void func_020f4e38(u32);
void func_020f5f8c(u32 x)
{
    switch (func_020f4d04()) {
    default:
        return;
    case 2:
        break;
    }
    if (data_02131b60.f8 != 0) {
        return;
    }
    func_020f4e38(x);
}

#include "types.h"
extern s32 func_020d0bf8(u32);
extern void func_020d0c20(u32, s32);
void func_020f5fc0(u32 x)
{
    u32 id;
    if (x >= 0x80) {
        return;
    }
    id = (u16)(x + 0x204);
    if (func_020d0bf8(id) != 0) {
        return;
    }
    func_020d0c20(id, 1);
}

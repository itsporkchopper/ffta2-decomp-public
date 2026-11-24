#include "types.h"
extern void func_020cb308(u32 id);
extern u8 *func_020f4960(u32 id);
extern s32 SaveData_GetFlag(u32 v);
extern s32 func_020f4988(u32 id);
s32 func_020f49fc(u32 id)
{
    u8 *p;
    if (id >= 0x80) return 0;
    func_020cb308(id);
    p = func_020f4960(id);
    if (p == 0) return 0;
    if (SaveData_GetFlag((u16)(id + 0x184)) != 0) return 3;
    if (p[0] != 0) return 1;
    if (func_020f4988(id) != 1) return 0;
    return 2;
}

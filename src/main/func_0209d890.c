#include "types.h"
extern u32 EventScript_GetResult(void);
extern void func_020f1358(u32, s32);
s32 func_0209d890(void *o, u8 *p)
{
    u32 v = (u16)(p[2] | (p[3] << 8));
    s32 s = (s8)p[4];
    if (v == 0xffff) v = (u16)EventScript_GetResult();
    func_020f1358(v, s);
    return 0x10;
}

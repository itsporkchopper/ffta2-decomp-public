#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd80[];
extern u32 Unit_GetProperty(s32, s32);
extern u32 func_02021668(u32, u8 *, s32, s32);
extern void func_020218a4(u32, s32);
typedef struct { u8 pad[0x208]; u32 f208; } S;
s32 func_020d92c0(S *s)
{
    s32 b, a, c, d;
    u32 r;
    u8 buf[1];
    ScriptVm_ReadArguments(s, data_0211dd80, &a, &b, &c, &d);
    if (a == 0) r = 1; else r = Unit_GetProperty(a, 2) & 0xff;
    buf[0] = Unit_GetProperty(b, 2);
    s->f208 = func_02021668(r, buf, 1, c);
    func_020218a4(s->f208, d);
    return 2;
}

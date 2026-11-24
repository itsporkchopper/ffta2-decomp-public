#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd50[];
extern void func_02091fe4(s16 *, s16 *, s16 *, s32, s32, s32);
s32 func_020d90a4(void *s)
{
    s32 a, b, c;
    s16 x, y, z;
    ScriptVm_ReadArguments(s, data_0211dd50, &a, &b, &c);
    func_02091fe4(&x, &y, &z, (s16)a, (s16)b, (s16)c);
    return 2;
}

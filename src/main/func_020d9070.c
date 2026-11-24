#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd48[];
extern void func_0206e294(s32, s32);
s32 func_020d9070(void *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211dd48, &a, &b);
    func_0206e294(a, b);
    return 2;
}

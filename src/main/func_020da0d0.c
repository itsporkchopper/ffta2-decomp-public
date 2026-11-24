#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de60[];
extern void func_020ad2dc(s32 *, s32, s32);
s32 func_020da0d0(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211de60, &a);
    func_020ad2dc(&a, 1, 1);
    return 2;
}

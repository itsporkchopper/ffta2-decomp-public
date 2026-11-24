#include "types.h"
extern const char data_0211c6a8[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void func_020adca4(s32, s32);
s32 func_0206c320(void *s)
{
    s32 b;
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c6a8, &a, &b);
    if (b != 0) {
        func_020adca4(a, 1);
    } else {
        func_020adca4(a, 0);
    }
    return 2;
}

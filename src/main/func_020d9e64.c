#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de28[];
extern s32 func_020424ec(s32);
extern s32 func_02042268(s32);
typedef struct V { u8 pad[0xc]; void (*f)(s32); } V;
s32 func_020d9e64(u8 *s)
{
    V **t = *(V ***)(s + 0x2d0);
    s32 a, r;
    ScriptVm_ReadArguments(s, data_0211de28, &a);
    r = func_020424ec(a);
    goto c;
b:
    (*t)->f(1);
c:
    if (func_02042268(r) == 0) goto b;
    *(s32 *)(s + 0x208) = r;
    return 2;
}

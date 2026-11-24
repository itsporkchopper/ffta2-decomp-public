#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de94[];
extern s32 func_020459b0(u8 *, s32);
s32 func_020da3d8(u8 *s)
{
    s32 a;
    s32 *b, *c;
    u8 buf[2];
    ScriptVm_ReadArguments(s, data_0211de94, &a, &b, &c);
    *(s32 *)(s + 0x208) = func_020459b0(buf, a);
    *b = buf[0];
    *c = buf[1];
    return 2;
}

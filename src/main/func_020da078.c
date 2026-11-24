#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de58[];
extern s32 func_02027cec(s32, s32);
s32 func_020da078(u8 *s)
{
    u8 *t = *(u8 **)(s + 0x2d0);
    s32 a;
    ScriptVm_ReadArguments(s, data_0211de58, &a);
    *(s32 *)(s + 0x208) = func_02027cec(*(s32 *)(t + 0x110), a);
    return 2;
}

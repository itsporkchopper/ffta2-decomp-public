#include "types.h"
extern void func_02009594(void *, s32, s32);
extern s32 func_020817a0(s32, s32, void *, s32);
s32 func_02081af8(s32 a, s32 b, s32 c)
{
    u32 buf;
    func_02009594(&buf, 0, 4);
    return func_020817a0(a, b, &buf, c);
}

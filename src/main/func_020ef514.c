#include "types.h"
extern BOOL func_020b59a8(u32, u32, s32);
extern void func_0208a6a4(void *, s32, u32);
void func_020ef514(u32 a, u32 b, u32 *out)
{
    s32 i = 0x90;
    out[0] = 0;
    out[1] = 0;
    goto cond;
body:
    if (func_020b59a8(a, b, i) != 0) func_0208a6a4(out, i - 0x8f, 1);
    i++;
cond:
    if (i <= 0xb2) goto body;
}

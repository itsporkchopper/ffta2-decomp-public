#include "types.h"
extern void func_020f16a0(void *o, u32 i, s32 v);
void func_020f160c(void *o)
{
    s32 i;
    if (o == 0) return;
    i = 0;
    goto cond;
body:
    func_020f16a0(o, i & 0xff, 1);
    i++;
cond:
    if (i < 5) goto body;
}

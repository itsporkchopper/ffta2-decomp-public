#include "types.h"
extern void *func_020caed0(s32 n);
extern void func_020f4838(u32 id);
void func_020f54d0(void)
{
    u32 i;
    if (func_020caed0(11) == 0) return;
    i = 0;
    goto cond;
body:
    func_020f4838((u16)i);
    i++;
cond:
    if ((s32)i < 0x200) goto body;
}

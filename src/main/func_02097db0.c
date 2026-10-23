#include "types.h"

extern u8 *func_020bca94(void);
extern void *func_020b5278(void *, s32);
extern void func_02097bf0(void *);

void func_02097db0(void)
{
    u8 *p = func_020bca94();
    s32 i = 0;
    goto cond;
body:
    func_02097bf0(func_020b5278(p, 0x4a));
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}

#include "types.h"
extern u8 *func_020bca94(void);
extern void func_0209478c();
void func_0209475c(void)
{
    u8 *p = func_020bca94();
    s32 i = 0;
    goto cond;
body:
    func_0209478c(p);
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}

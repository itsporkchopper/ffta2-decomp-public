#include "types.h"

extern u8 *func_020bca94(void);
extern void *func_020b5278(void *p, u32 n);

u8 *func_020ba1f4(u8 *idx)
{
    u8 *p;
    u32 i;

    p = func_020bca94();
    i = 0;
    goto cond;
body:
    if (func_020b5278(p, 0x4a) == 0) {
        if (idx != 0) *idx = i;
        return p;
    }
    i++;
    p += 0x48;
cond:
    if ((s32)i < 0x12) goto body;
    return 0;
}

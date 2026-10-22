#include "types.h"

extern s32 func_02011d70(void *buf, u32 ch);
extern void func_020140a0(void *dst, void *src, u32 n);

u32 func_02011d8c(u8 *dst, u16 *src, u32 max)
{
    u32 n;
    u8 tmp[4];
    u32 len = 0;
    if (dst == 0 || src == 0) return 0;
    do {
        u32 l;
        if (*src == 0) {
            dst[len] = 0;
            break;
        }
        l = func_02011d70(tmp, *src++);
        if (len + l > max) break;
        func_020140a0(dst + len, tmp, l);
        len += l;
    } while (len <= max);
    return len;
}

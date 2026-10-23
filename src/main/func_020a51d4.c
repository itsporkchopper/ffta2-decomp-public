#include "types.h"
typedef struct { void *f0; u8 *f4; u8 *f8; u32 fc; } E;
extern E data_0212f2cc[];
extern s32 func_020a4ebc(u32 b);
extern void func_02009650(void *dst, void *src, u32 n);
u32 func_020a51d4(void *a, u32 b)
{
    E *e;
    u32 r;
    u8 *p;
    u8 *q;
    s32 t;
    e = &data_0212f2cc[func_020a4ebc(b)];
    r = 0;
    if (e->f0 != 0) return r;
    p = e->f4;
    if (p != 0 && (q = e->f8) != 0) {
        goto cond;
body:
        b = (u16)(b - 0x100);
cond:
        if (b >= 0x100) goto body;
        t = (p + ((s32)b >> 1))[4];
        if (b & 1) t = t >> 4;
        r = t & 3;
        if (a != 0) func_02009650(q + (b << 7), a, 0x80);
    }
    return r;
}

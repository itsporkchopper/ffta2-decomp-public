#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    u32 *p;
    u8 pad[4];
    u8 b8[4];
    u8 bc;
} O;

extern void func_02009650(void *, void *, u32);
extern u32 *func_02030214(u32, u32);

u8 *func_02021d04(O *o, u8 *src)
{
    s32 i;

    func_02009650(src, (u8 *)o + 8, 2);
    o->bc = src[2];
    src += 3;
    if (o->bc != 0) {
        o->p = func_02030214(o->bc << 3, 0);
        i = 0;
        goto cond;
    body:
        func_02009650(src, &o->p[i * 2], 4);
        func_02009650(src + 4, &o->p[i * 2 + 1], 4);
        src += 8;
        i++;
    cond:
        if (i < o->bc) goto body;
    }
    return src;
}

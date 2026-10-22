#include "types.h"

extern void func_02030454(void *p);
extern u8 *func_02030214(s32 a, s32 b);

typedef struct { u8 **tab; } G;
extern G *data_02128b64;

u8 *func_02028eac(s32 idx, u8 mode, s32 size)
{
    u8 *p;
    G *g;
    if (idx != 0) {
        if (data_02128b64->tab[idx] != 0) {
            func_02030454(data_02128b64->tab[idx]);
            data_02128b64->tab[idx] = 0;
        }
        goto alloc;
    } else {
        idx = 1;
        g = data_02128b64;
        goto cond;
    body:
        if (g->tab[idx] != 0) goto inc;
    alloc:
        p = func_02030214(size, 0);
        if (p == 0) return 0;
        p[0x9e] = mode;
        *(u16 *)(p + 0x9c) = idx;
        data_02128b64->tab[idx] = p;
        return p;
    inc:
        idx++;
    cond:
        if (idx < 0x20) goto body;
        return 0;
    }
}

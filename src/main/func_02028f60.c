#include "types.h"

extern u8 *func_02028eac(s32 idx, u8 mode, s32 size);
extern void func_02009650(void *src, void *dst, s32 n);
extern void func_020285f4(void *a, void *b);
extern void func_02029408(void *a, void *b);

typedef struct { u8 **tab; } G;
extern G *data_02128b64;
extern s32 data_027e1368;

u8 *func_02028f60(u8 *src, s32 size)
{
    u8 *old;
    u8 *p;
    u32 id;
    u8 *e;
    G *g = data_02128b64;
    id = *(u16 *)src;
    old = g->tab[id & 0xff];
    p = func_02028eac(id & 0xff, src[2], size);
    if (p == 0) return 0;
    func_02009650(src + 4, p, size);
    func_020285f4(p, p + data_027e1368);
    e = src + 4;
    if (old != 0) func_02029408(old, p);
    return e + size;
}

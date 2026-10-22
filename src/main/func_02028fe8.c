#include "types.h"

extern void func_020285f4(void *a, void *b);

typedef struct { u8 **tab; } G;
extern G *data_02128b64;
extern s32 data_027e1368;

u8 *func_02028fe8(u8 *src, s32 size)
{
    u8 *p = src + 4;
    u32 id = *(u16 *)src & 0xff;
    p[0x9e] = ((s8 *)src)[2];
    *(u16 *)(p + 0x9c) = id;
    data_02128b64->tab[id] = p;
    func_020285f4(p, p + data_027e1368);
    return src + 4 + size;
}

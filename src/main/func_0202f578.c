#include "types.h"

typedef struct G { u8 **p; } G;
typedef struct Sr { u16 h; s8 b; u8 pad; u8 d[1]; } Sr;
extern G *data_02128b84;
extern u8 *data_027e1368;
extern u8 *func_0202f4c0(u32 idx, u8 b, s32 size);
extern void func_02009650(u8 *src, u8 *dst, s32 n);
extern void func_0202dcf4(u8 *a, u8 *b);
extern void func_0202ffb0(u8 *a, u8 *b);

u8 *func_0202f578(Sr *s, s32 n)
{
    u8 *old = data_02128b84->p[s->h];
    u8 *e;
    u8 *r = func_0202f4c0(s->h, s->b, n);
    if (r == 0) return 0;
    func_02009650(s->d, r, n);
    func_0202dcf4(r, r + (u32)data_027e1368);
    e = s->d;
    if (old != 0) func_0202ffb0(old, r);
    return e + n;
}

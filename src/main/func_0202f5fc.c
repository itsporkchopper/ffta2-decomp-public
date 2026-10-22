#include "types.h"

typedef struct G { u8 **p; } G;
typedef struct R { u8 pad[0x220]; u16 id; s8 b222; } R;
typedef struct Sr { u16 h; s8 b; u8 pad; R d; } Sr;
extern G *data_02128b84;
extern u8 *data_027e1368;
extern void func_0202dcf4(u8 *a, u8 *b);

u8 *func_0202f5fc(Sr *s, s32 n)
{
    u16 h = s->h;
    R *r = &s->d;
    r->b222 = s->b;
    r->id = h;
    data_02128b84->p[h] = (u8 *)r;
    func_0202dcf4((u8 *)r, (u8 *)r + (u32)data_027e1368);
    return (u8 *)&s->d + n;
}

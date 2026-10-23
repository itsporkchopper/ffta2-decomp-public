#include "types.h"
typedef struct { s16 a, b; u32 c, d; } D;
typedef struct { u8 pad[0xc]; s16 n; s16 m; } H;
extern u8 *func_0203c160(H *);
extern u32 func_0203c16c(H *);
extern void func_02009650(u8 *, u8 *, u32);
void func_0203c1c8(D *d, H *h, u32 a, u32 b)
{
    u8 *p;
    d->a = h->m;
    d->b = h->n;
    d->c = a;
    d->d = b;
    p = func_0203c160(h);
    func_02009650(p, (u8 *)d + 0xc, func_0203c16c(h));
}

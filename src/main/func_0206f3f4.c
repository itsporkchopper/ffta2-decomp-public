#include "types.h"
extern void func_02057a5c(void *a, s32 *b);
extern void func_02057a78(void *a, s32 b, void *c);
extern void func_02057ad8(void *a, void *b, s32 c, s32 d);
extern void func_0201f188(void *p);
typedef struct { u8 pad[0xc]; void (*cb)(s32); } M;
typedef struct { u8 pad[0x14]; void *f14; u8 pad2[0xc]; u8 *f24; } O;
void func_0206f3f4(O *o, M *m)
{
    u8 *g;
    void *p;
    s32 x;
    s32 *w;
    p = o->f14;
    g = o->f24;
    func_02057a5c(p, &x);
    func_02057a78(p, x, m);
    for (;;) {
        w = *(s32 **)(g + 0xc454);
        if (w != 0) break;
        m->cb(1);
    }
    func_02057ad8(g + 0x9db8, p, x, w[2]);
    func_0201f188(o->f14);
    o->f14 = 0;
}

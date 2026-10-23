#include "types.h"
typedef struct { u32 a : 12; u32 c : 10; u32 d : 2; u32 e : 8; } B;
typedef struct { u16 list[8]; B b[4]; } O;
typedef struct { u16 a, c; u8 d, e; } G;
typedef struct { u8 p[0x34]; G g[4]; } T;
extern T *func_020cb288(u32 id);
extern void func_02009594(void *p, s32 v, u32 n);
extern s32 func_020f2478(u32 id, u16 *buf);
void func_020f3be4(u32 id, O *o)
{
    u16 w[14];
    T *t;
    u16 *p;
    s32 n, i, j;
    t = func_020cb288(id);
    func_02009594(o, 0, 0x24);
    n = func_020f2478(id, w);
    o->list[0] = w[1];
    j = i = 1;
    p = &w[2];
    goto c0;
b0:
    {
        u16 v = p[i];
        i++;
        if (w[1] != v) o->list[j++] = v;
    }
c0:
    if (i < n) goto b0;
    o->b[0].a = t->g[0].a;
    o->b[0].c = t->g[0].c;
    o->b[0].d = t->g[0].d;
    o->b[0].e = t->g[0].e;
    o->b[1].a = t->g[1].a;
    o->b[1].c = t->g[1].c;
    o->b[1].d = t->g[1].d;
    o->b[1].e = t->g[1].e;
    o->b[2].a = t->g[2].a;
    o->b[2].c = t->g[2].c;
    o->b[2].d = t->g[2].d;
    o->b[2].e = t->g[2].e;
    o->b[3].a = t->g[3].a;
    o->b[3].c = t->g[3].c;
    o->b[3].d = t->g[3].d;
    o->b[3].e = t->g[3].e;
}

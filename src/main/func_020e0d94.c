#include "types.h"
typedef struct { u32 pad0[2]; u32 pad1 : 22; u32 f : 1; } E;
typedef struct { u32 pad; E **arr; u32 n; } L;
typedef struct { u8 pad[0x24]; L sub; u8 pad2[0x60 - 0xc]; } P;
extern P *func_020df1ac(s32);
extern void func_020ca724(void *, u32);
void func_020e0d94(s32 a, u32 b)
{
    P *p = func_020df1ac(a);
    u32 i;
    E *e;
    if (p == 0) return;
    i = 0;
    e = (E *)i;
    if (&p->sub == 0) goto c2;
    goto c1;
b1: e = p->sub.arr[i]; i++; e->f = b;
c1: if (i < p->sub.n) goto b1;
    goto end;
b2: i++; e->f = b;
c2: if (i < p->sub.n) goto b2;
end:;
    func_020ca724((u8 *)p + 0x8c, b & 0xff);
}

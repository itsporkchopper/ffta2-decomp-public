#include "types.h"
typedef struct { u8 pad[0x10]; void *f10; } E;
typedef struct {
    u8 pad[0x3dc0];
    s32 f3dc0; E *f3dc4; u32 f3dc8; u32 f3dcc; void *f3dd0; void *f3dd4;
} C;
extern void func_0201f188(void *p);
extern E *func_020415ec(E *a, E *b);
extern void func_0203d78c(void *p, s32 v);
extern void func_0203cafc(void *p);
void func_0203cb3c(C *p)
{
    E *e;
    s32 v;
    func_0201f188(p->f3dd4);
    for (;;) {
        e = p->f3dc4;
        if (e == 0) break;
        p->f3dc4 = func_020415ec(e, e);
        func_0201f188(e->f10);
    }
    goto c2;
b2:
    func_0203d78c(p, v);
c2:
    v = p->f3dc0;
    if (v != 0) goto b2;
    func_0203cafc(p->f3dd0);
}

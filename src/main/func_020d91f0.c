#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *func_020672ec(void);
extern const char data_0211dd70[];
extern void func_0206e8f8(s32, u32, u32);
extern s32 func_020643cc(void *, s32);
typedef struct { struct { u8 pad[0xc]; void (*f)(s32); } *vt; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 func_020d91f0(S *s)
{
    s32 a, b, c;
    W *w = s->f2d0;
    func_01ff9218(s, data_0211dd70, &a, &b, &c);
    func_0206e8f8(a, b & 0xff, (u16)c);
    goto cond;
body:
    w->vt->f(1);
cond:
    if (func_020643cc(func_020672ec() + 0x1b8 + 0x9c00, a) == 0) goto body;
    return 2;
}

#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211dccc[];
extern void *func_02041624(void *, s32);
extern void *func_020415ec(void *, void *);
extern void func_020d78c0(void *);
typedef struct { u8 pad[0x11c]; void *f11c; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 func_020d86e8(S *s)
{
    s32 a;
    void *p;
    W *w = s->f2d0;
    func_01ff9218(s, data_0211dccc, &a);
    p = func_02041624(w->f11c, a);
    w->f11c = func_020415ec(w->f11c, p);
    func_020d78c0(p);
    return 2;
}

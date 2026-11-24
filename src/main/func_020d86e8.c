#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211dccc[];
extern void *List_FindByKey(void *, s32);
extern void *List_Remove(void *, void *);
extern void func_020d78c0(void *);
typedef struct { u8 pad[0x11c]; void *f11c; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 func_020d86e8(S *s)
{
    s32 a;
    void *p;
    W *w = s->f2d0;
    func_01ff9218(s, data_0211dccc, &a);
    p = List_FindByKey(w->f11c, a);
    w->f11c = List_Remove(w->f11c, p);
    func_020d78c0(p);
    return 2;
}

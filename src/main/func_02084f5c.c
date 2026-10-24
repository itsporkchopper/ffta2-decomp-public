#include "types.h"
typedef struct { u8 f0; u8 f1; u16 f2; void *f4; u32 f8; u8 fc : 1; } S;
extern void *func_0204b328(void *);
extern void *func_02086094();
extern void func_02009650(void *, void *, u32);
extern u8 func_02084d58(u16, void *, s32);
void func_02084f5c(void *a, u16 b, u32 c, S *s)
{
    void *r;
    s->f2 = b;
    s->f1 = 1;
    r = func_0204b328(a);
    goto cond;
body:
    s->f1++;
    r = func_0204b328(r);
cond:
    if (r != 0) goto body;
    s->fc = 1;
    s->f4 = func_02086094(5, s->f2);
    func_02009650(a, s->f4, s->f2);
    s->f8 = 0;
    s->f0 = func_02084d58(s->f2, s->f4, 0);
}

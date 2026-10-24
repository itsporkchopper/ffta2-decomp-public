#include "types.h"
#pragma opt_propagation off
typedef struct { u8 f0; u8 f1; u16 f2; void *f4; u32 f8; u8 fc : 1; } S;
typedef struct { u32 f0, f4, f8, fc; u8 *f10; u32 f14, f18, f1c; } E;
extern E data_0212e4e8[];
extern s32 func_02084844();
extern s32 func_0208481c();
extern s32 func_02084a98();
extern u32 func_02002cc0();
extern void *func_02086094();
extern void func_02009650(void *, void *, u32);
extern u8 func_02084d58(u16, void *, s32);
void func_02084e74(u32 x, S *s)
{
    u32 off;
    u16 *p;
    u8 *d;
    u32 idx;
    s32 k;
    s32 v;
    E *e;
    s->fc = 1;
    k = func_02084844(x);
    if (func_02084a98(func_0208481c(k)) != 2) return;
    e = &data_0212e4e8[k];
    idx = (u16)func_02002cc0(x, 1000);
    d = e->f10;
    if (*(u16 *)d <= idx) return;
    off = idx * 10;
    func_02009650(d + (off + 2), &s->f2, 4);
    func_02009650(d + (off + 6), &v, 4);
    s->f1 = d[(idx + 1) * 10];
    s->f4 = func_02086094(5, s->f2);
    func_02009650(d + v, s->f4, s->f2);
    s->f8 = 0;
    s->f0 = func_02084d58(s->f2, s->f4, 0);
}

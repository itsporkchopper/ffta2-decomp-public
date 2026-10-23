#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 a; u32 sz; } N;
typedef struct L { u32 f0; u32 f4; N *fl; N *ul; } L;

extern N *func_02086304(u32 a, N *n);
extern N *func_020861a0(u32 a, u32 b, u32 c);
extern void func_020861ac(u32 a, N *n);
extern void func_0208632c(N *n, N **h, u32 a);
extern void func_020858ac(N *n, N **h);

s32 func_020865d0(L *l, u32 key, u32 a, u32 b)
{
    N *f;
    N *n;

    f = func_02086304(key, l->ul);
    if (f == 0) {
        return 0;
    }
    n = func_020861a0(a, b, 0x14);
    n->a = f->a;
    n->sz = f->sz;
    func_0208632c(n, &l->fl, a);
    func_020858ac(f, &l->ul);
    func_020861ac(a, f);
    return 1;
}

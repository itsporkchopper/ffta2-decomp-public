#include "types.h"
#pragma opt_strength_reduction off

typedef struct { void *p; u32 b; u32 c; } E;
typedef struct { s32 n; E e[1]; } L;

extern void func_02027e44(void *p);
extern void func_0211460c(void);

void func_0207c410(L *l)
{
    s32 i = 0;
    goto cond;
body:
    func_02027e44(l->e[i].p);
    i++;
cond:
    if (i < ((volatile L *)l)->n) goto body;
    func_0211460c();
}

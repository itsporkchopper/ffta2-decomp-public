#include "types.h"

typedef struct N { struct N *next; u8 pad[0xc]; u32 f10; } N;
typedef struct { void *f0; N *f4; } L;

extern s32 func_0207d16c(u32 a);
extern void func_0207d114(L *l, N *n);
extern N *Mem_AllocHeap5Tail(u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Unit_GetProperty(u32 a, u32 k);
extern u32 func_02021cdc(u32 a);
extern N *List_Append(N *head, N *n);

void BattleVisual_CreateTrackedUnitEffect(L *l, u32 a)
{
    N *n = l->f4;
    N *nx;
    N *m;
    goto cond;
body:
    nx = n->next;
    if (func_0207d16c(n->f10) != 0) func_0207d114(l, n);
    n = nx;
cond:
    if (n != 0) goto body;
    m = Mem_AllocHeap5Tail(0x14);
    MI_CpuFill8(m, 0, 0x14);
    m->f10 = func_02021cdc((u8)Unit_GetProperty(a, 2));
    l->f4 = List_Append(l->f4, m);
}

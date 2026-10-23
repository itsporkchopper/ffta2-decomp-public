#include "types.h"

typedef struct N { struct N *next; u8 pad[0xc]; u32 f10; } N;
typedef struct { void *f0; N *f4; } L;

extern s32 func_0207d16c(u32 a);
extern void func_0207d114(L *l, N *n);
extern N *func_020427b8(u32 n);
extern void func_02009594(void *p, u32 v, u32 n);
extern u32 func_020b4e18(u32 a, u32 k);
extern u32 func_02021cdc(u32 a);
extern N *func_020415a0(N *head, N *n);

void func_0207d1ac(L *l, u32 a)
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
    m = func_020427b8(0x14);
    func_02009594(m, 0, 0x14);
    m->f10 = func_02021cdc((u8)func_020b4e18(a, 2));
    l->f4 = func_020415a0(l->f4, m);
}

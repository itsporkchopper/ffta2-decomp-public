#include "types.h"
extern void func_02059a48(void *n, s32 f);
typedef struct N { struct N *next; } N;
typedef struct { u8 p[0x2000]; u8 q[0x5a0]; N *f5a0; } A;
void func_02059a8c(A *a, s32 f)
{
    N *n = a->f5a0;
    goto cond;
body:
    func_02059a48(n, f);
    n = n->next;
cond:
    if (n != 0) goto body;
}

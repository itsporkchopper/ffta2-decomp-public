#include "types.h"

typedef struct N { struct N *next; u8 pad[0x68]; u32 f6c; } N;
typedef struct { N *f0; } L;

extern N *func_020415ec(N *head, N *n);
extern void func_0206df54(u32 a, u32 b);
extern void func_0201f188(void *p);

void func_0207d230(L *l)
{
    N *n = l->f0;
    N *nx;
    u32 z = 0;
    goto cond;
body:
    nx = n->next;
    l->f0 = func_020415ec(l->f0, n);
    func_0206df54(n->f6c, z);
    func_0201f188(n);
    n = nx;
cond:
    if (n != 0) goto body;
}

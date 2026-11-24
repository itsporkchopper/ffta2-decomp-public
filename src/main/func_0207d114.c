#include "types.h"

typedef struct { void *next; u8 pad[0xc]; u32 f10; } N;
typedef struct { void *f0; N *f4; } L;

extern void func_020219fc(u32 a);
extern N *List_Remove(N *head, N *n);
extern void Mem_Free(void *p);

void func_0207d114(L *l, N *n)
{
    func_020219fc(n->f10);
    l->f4 = List_Remove(l->f4, n);
    Mem_Free(n);
}

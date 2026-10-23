#include "types.h"

typedef struct { void *next; u8 pad[0xc]; u32 f10; } N;
typedef struct { void *f0; N *f4; } L;

extern void func_020219fc(u32 a);
extern N *func_020415ec(N *head, N *n);
extern void func_0201f188(void *p);

void func_0207d114(L *l, N *n)
{
    func_020219fc(n->f10);
    l->f4 = func_020415ec(l->f4, n);
    func_0201f188(n);
}

#include "types.h"

extern void func_0203eef4(void *g, void *n);
extern void *func_020415ec(void *p, void *n);
extern void *func_020415a0(void *p, void *n);

typedef struct N {
    struct N *next;
} N;

typedef struct {
    u8 pad[0x5fa4];
    N *fa4;
    u32 fa8;
} G;

void func_0203f180(G *g)
{
    N *n;
    if (g->fa8 & 1) return;
    n = g->fa4;
    goto c;
b:
    func_0203eef4(g, n);
    n = n->next;
c:
    if (n != 0) goto b;
    n = g->fa4;
    if (n == 0) return;
    g->fa4 = func_020415ec(n, n);
    g->fa4 = func_020415a0(g->fa4, n);
}

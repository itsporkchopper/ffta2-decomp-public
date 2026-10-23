#include "types.h"

extern void func_0203eb80(void *p);

typedef struct N {
    struct N *next;
} N;

typedef struct {
    u8 pad[0x5fa4];
    N *fa4;
} G;

u32 func_0203ebc8(G *g)
{
    N *n = g->fa4;
    goto c;
b:
    func_0203eb80(n);
    n = n->next;
c:
    if (n != 0) goto b;
    return 1;
}

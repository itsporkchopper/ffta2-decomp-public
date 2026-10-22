#include "types.h"

typedef struct N { u8 pad[0x18]; struct N *next; } N;
extern void func_02031860(N *, void *, u32);

void func_0202e964(u8 *o)
{
    N *n;
    N *nx;
    if (*(u32 *)(o + 0xec) == 0 || (n = *(N **)(o + 0xf8)) == 0) return;
    goto cond;
body:
    nx = n->next;
    func_02031860(n, o, 0x2000);
    n = nx;
cond:
    if (n != 0) goto body;
}

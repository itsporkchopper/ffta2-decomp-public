#include "types.h"
extern void func_0205e984(void *a, s32 b);
typedef struct N { struct N *next; } N;
void func_0207244c(u8 *g)
{
    N *p = *(N **)(g + 0x25a0);
    goto cond;
body:
    func_0205e984(p, 0x7fff);
    p = p->next;
cond:
    if (p != 0) goto body;
}

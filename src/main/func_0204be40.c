#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; } N;
extern N *gTextObjectLists;
extern void func_0204bdac(N *n);

void func_0204be40(void)
{
    N *n = gTextObjectLists;
    N *nx;
    goto cond;
body:
    nx = n->next;
    func_0204bdac(n);
    n = nx;
cond:
    if (n != 0) goto body;
}

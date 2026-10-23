#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; } N;
extern N *data_021299d0;
extern void func_0204bdac(N *n);

void func_0204be40(void)
{
    N *n = data_021299d0;
    N *nx;
    goto cond;
body:
    nx = n->next;
    func_0204bdac(n);
    n = nx;
cond:
    if (n != 0) goto body;
}

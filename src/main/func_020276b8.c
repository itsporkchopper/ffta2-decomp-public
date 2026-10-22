#include "types.h"

typedef struct N { u8 pad[0x1d4]; struct N *next; } N;
extern N *data_021289f0[4];
extern void func_02027768(N *n);

void func_020276b8(s32 idx)
{
    N *n;
    N *nx;
    n = data_021289f0[idx];
    if (n == 0) return;
    goto test;
body:
    nx = n->next;
    func_02027768(n);
    n = nx;
test:
    if (n != 0) goto body;
    data_021289f0[idx] = 0;
}

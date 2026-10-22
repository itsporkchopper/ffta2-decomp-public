#include "types.h"

typedef struct N { u8 pad[0x1d4]; struct N *next; } N;
extern N *data_021289f0[4];
extern void func_02027768(N *n);

void func_02027668(void)
{
    s32 i = 0;
    N *n;
    N *nx;
    N *z = 0;
    goto ftest;
floop:
    n = data_021289f0[i];
    if (n == 0) goto next;
    goto test;
body:
    nx = n->next;
    func_02027768(n);
    n = nx;
test:
    if (n != 0) goto body;
    data_021289f0[i] = z;
next:
    i++;
ftest:
    if (i < 4) goto floop;
}

#include "types.h"

typedef struct N { u8 pad[8]; struct N *next; } N;
extern N *data_021289e0[4];
extern void func_020275a0(N *n);
extern void func_02027668(void);

void func_0202754c(void)
{
    s32 i = 0;
    N *n;
    N *nx;
    N *z = 0;
    goto ftest;
floop:
    n = data_021289e0[i];
    if (n == 0) goto next;
    goto test;
body:
    nx = n->next;
    func_020275a0(n);
    n = nx;
test:
    if (n != 0) goto body;
    data_021289e0[i] = z;
next:
    i++;
ftest:
    if (i < 4) goto floop;
    func_02027668();
}

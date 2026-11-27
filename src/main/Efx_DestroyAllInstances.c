#include "types.h"

typedef struct N { u8 pad[0x1d4]; struct N *next; } N;
extern N *gEfxInstancesByType[4];
extern void Efx_DestroyInstance(N *n);

void Efx_DestroyAllInstances(void)
{
    s32 i = 0;
    N *n;
    N *nx;
    N *z = 0;
    goto ftest;
floop:
    n = gEfxInstancesByType[i];
    if (n == 0) goto next;
    goto test;
body:
    nx = n->next;
    Efx_DestroyInstance(n);
    n = nx;
test:
    if (n != 0) goto body;
    gEfxInstancesByType[i] = z;
next:
    i++;
ftest:
    if (i < 4) goto floop;
}

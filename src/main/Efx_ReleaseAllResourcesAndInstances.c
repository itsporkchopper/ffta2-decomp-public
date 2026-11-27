#include "types.h"

typedef struct N { u8 pad[8]; struct N *next; } N;
extern N *gEfxResourceGroupsByType[4];
extern void Efx_ReleaseResourceGroup(N *n);
extern void Efx_DestroyAllInstances(void);

void Efx_ReleaseAllResourcesAndInstances(void)
{
    s32 i = 0;
    N *n;
    N *nx;
    N *z = 0;
    goto ftest;
floop:
    n = gEfxResourceGroupsByType[i];
    if (n == 0) goto next;
    goto test;
body:
    nx = n->next;
    Efx_ReleaseResourceGroup(n);
    n = nx;
test:
    if (n != 0) goto body;
    gEfxResourceGroupsByType[i] = z;
next:
    i++;
ftest:
    if (i < 4) goto floop;
    Efx_DestroyAllInstances();
}

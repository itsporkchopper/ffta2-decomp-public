#include "types.h"

typedef struct N { u8 pad[0x1d4]; struct N *next; } N;
extern N *gEfxInstancesByType[4];
extern void Efx_DestroyInstance(N *n);

void Efx_ReleaseInstancesByType(s32 idx)
{
    N *n;
    N *nx;
    n = gEfxInstancesByType[idx];
    if (n == 0) return;
    goto test;
body:
    nx = n->next;
    Efx_DestroyInstance(n);
    n = nx;
test:
    if (n != 0) goto body;
    gEfxInstancesByType[idx] = 0;
}

#include "types.h"

extern void Efx_RequestHandleRelease(void *);

void WorldMap_ReleaseEffectSlot(u16 *a) {
    Efx_RequestHandleRelease(*(void **)(a + 8));
    a[0] = 0;
}

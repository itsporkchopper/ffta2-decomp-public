#include "types.h"

extern void Efx_RequestHandleRelease(void *);

void WorldMap_ReleaseEffectSlot(u16 *slot) {
    Efx_RequestHandleRelease(*(void **)(slot + 8));
    slot[0] = 0;
}

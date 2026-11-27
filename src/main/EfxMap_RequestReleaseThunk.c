#include "types.h"

extern void EfxMap_RequestRelease(void);

void EfxMap_RequestReleaseThunk(void)
{
    EfxMap_RequestRelease();
}

#include "types.h"

extern void EfxPool_RequestReleaseThunk(u32 h);
extern void EfxCommon_ReleaseHandle(u32 h);
extern void EfxMap_RequestReleaseThunk(u32 h);

void Efx_RequestHandleRelease(u32 handle)
{
    switch ((handle >> 28) & 0xf) {
    case 1:
        EfxPool_RequestReleaseThunk(handle);
        break;
    case 2:
        EfxCommon_ReleaseHandle(handle);
        break;
    case 3:
        EfxMap_RequestReleaseThunk(handle);
        break;
    }
}

#include "types.h"

extern void Efx_ReleaseAllResourcesAndInstancesThunk(void);
extern void func_02030180(void);
extern void EfxAudio_ResetArchiveCache(void);
extern void EfxCommon_ClearInstancesAndAuxiliaryResources(void);

void func_02026e88(void)
{
    Efx_ReleaseAllResourcesAndInstancesThunk();
    func_02030180();
    EfxAudio_ResetArchiveCache();
    EfxCommon_ClearInstancesAndAuxiliaryResources();
}

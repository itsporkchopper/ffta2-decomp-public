#include "types.h"

extern void Efx_ReleaseAllResourcesAndInstancesThunk(void);
extern void Efx_NoopSceneRuntimeCleanupHook(void);
extern void EfxAudio_ResetArchiveCache(void);
extern void EfxCommon_ClearInstancesAndAuxiliaryResources(void);

void Efx_ReleaseSceneRuntimeResources(void)
{
    Efx_ReleaseAllResourcesAndInstancesThunk();
    Efx_NoopSceneRuntimeCleanupHook();
    EfxAudio_ResetArchiveCache();
    EfxCommon_ClearInstancesAndAuxiliaryResources();
}

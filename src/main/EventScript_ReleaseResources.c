#include "types.h"
typedef struct { s32 f[8]; } G;
extern G gEventResources;
extern void Mem_Free();
extern void ScriptVm_Destroy();
void EventScript_ReleaseResources(void)
{
    if (gEventResources.f[0] != -1) Mem_Free(gEventResources.f[0]);
    if (gEventResources.f[1] != -1) Mem_Free(gEventResources.f[1]);
    if (gEventResources.f[7] != -1) ScriptVm_Destroy(gEventResources.f[7]);
    if (gEventResources.f[2] != -1) Mem_Free(gEventResources.f[2]);
    gEventResources.f[0] = -1;
    gEventResources.f[1] = -1;
    gEventResources.f[2] = -1;
    gEventResources.f[3] = -1;
    gEventResources.f[4] = -1;
    gEventResources.f[5] = -1;
    gEventResources.f[6] = -1;
    gEventResources.f[7] = -1;
}

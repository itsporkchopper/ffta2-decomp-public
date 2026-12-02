#include "types.h"

extern void EfxMap_RequestReleaseThunk(u32 handle);

typedef struct {
    u32 mapEffectResourceId;
    u32 effectHandle;
    u8 lastSequenceSelector;
    u8 pad[3];
    u32 d;
    u32 rectangleCutoutBuffer;
} G;

G gEfxMapController;

extern void ResourceHeap_InitExternalRegion(u32);
extern u32 EfxMap_CreateLoadRequest(u32);

void EfxMapController_InitializeLoad(u32 mapEffectResourceId, u32 externalRegionAddress)
{
    gEfxMapController.mapEffectResourceId = mapEffectResourceId;
    ResourceHeap_InitExternalRegion(externalRegionAddress);
    gEfxMapController.effectHandle = EfxMap_CreateLoadRequest(gEfxMapController.mapEffectResourceId);
    gEfxMapController.lastSequenceSelector = 0;
    gEfxMapController.d = 0;
}

extern void ResourceHeap_ClearExternalRegion(void);
extern void Map_SetRectangleCutoutsEnabled(u32);
extern void Mem_FreeThunk(u32);

void EfxMapController_ReleaseResources(void)
{
    if (gEfxMapController.mapEffectResourceId == 0 || gEfxMapController.effectHandle == 0) {
        return;
    }
    EfxMap_RequestReleaseThunk(gEfxMapController.effectHandle);
    ResourceHeap_ClearExternalRegion();
    gEfxMapController.effectHandle = 0;
    gEfxMapController.lastSequenceSelector = 0;
    Map_SetRectangleCutoutsEnabled(0);
    if (gEfxMapController.rectangleCutoutBuffer == 0) {
        return;
    }
    Mem_FreeThunk(gEfxMapController.rectangleCutoutBuffer);
    gEfxMapController.rectangleCutoutBuffer = 0;
}

extern u32 EfxMapController_GetStatus(void);
extern s32 EfxMap_CreateInstance(u32, u32, u32, u32);
extern s32 Map_HasActiveRectangleCutouts(void);
extern s32 Map_GetRectangleCutoutCount(void);
extern u32 Mem_AllocSigned(u32, u32);
extern void MI_CpuFill8(u32, u32, u32);

s32 EfxMapController_CreateInstance(void)
{
    s32 instanceHandle = 0;

    if (gEfxMapController.effectHandle != 0) {
        if (EfxMapController_GetStatus() == 3) {
            return instanceHandle;
        }
        gEfxMapController.lastSequenceSelector = 0;
        instanceHandle = EfxMap_CreateInstance(0, 0, 0, gEfxMapController.effectHandle);
    }
    Map_SetRectangleCutoutsEnabled(1);
    if (Map_HasActiveRectangleCutouts() != 0 && Map_GetRectangleCutoutCount() != 0) {
        gEfxMapController.rectangleCutoutBuffer = Mem_AllocSigned(3, Map_GetRectangleCutoutCount() << 3);
        MI_CpuFill8(gEfxMapController.rectangleCutoutBuffer, 0, Map_GetRectangleCutoutCount() << 3);
    }
    return instanceHandle;
}

extern s32 EfxMap_StartSequence(u32 handle, s32 sequenceSelector);

void EfxMapController_LoadAndStartSequenceTask(G *task)
{
    gEfxMapController.effectHandle = EfxMap_CreateLoadRequest(gEfxMapController.mapEffectResourceId);
    goto cond;
body:
    ((void (*)(u32))task->d)(1);
cond:
    if (EfxMapController_GetStatus() != 2) goto body;
    if (EfxMap_CreateInstance(0, 0, 0, gEfxMapController.effectHandle) != 0) {
        EfxMap_StartSequence(gEfxMapController.effectHandle, gEfxMapController.lastSequenceSelector);
    }
}

extern void Task_Create(u32, void *, u32, u32);
extern s32 EfxMap_StartSequence(u32 handle, s32 sequenceSelector);

u32 EfxMapController_RequestSequence(u32 sequenceSelector)
{
    if (sequenceSelector == 0) {
        return 0;
    }
    if (gEfxMapController.effectHandle != 0) {
        if (EfxMapController_GetStatus() == 0) {
            Task_Create(4, EfxMapController_LoadAndStartSequenceTask, 0x800, 0xad);
            return 1;
        }
        if (sequenceSelector != 10) {
            gEfxMapController.lastSequenceSelector = sequenceSelector;
        }
        return EfxMap_StartSequence(gEfxMapController.effectHandle, sequenceSelector);
    }
    return 0;
}

extern u32 EfxMap_GetHandleStatus(u32);

u32 EfxMapController_GetStatus(void)
{
    return EfxMap_GetHandleStatus(gEfxMapController.effectHandle);
}

extern u32 EfxMapController_RequestSequence(u32);

void EfxMapController_InterruptOrRestoreSequence(u32 interrupt, u32 b)
{
    gEfxMapController.d = interrupt;
    if (interrupt != 0) {
        if (b != 0) {
            EfxMapController_RequestSequence(10);
        } else {
            EfxMap_RequestReleaseThunk(gEfxMapController.effectHandle);
        }
    } else {
        EfxMapController_RequestSequence(gEfxMapController.lastSequenceSelector);
    }
}


u32 EfxMapController_GetRectangleCutoutBuffer(void)
{
    return gEfxMapController.rectangleCutoutBuffer;
}

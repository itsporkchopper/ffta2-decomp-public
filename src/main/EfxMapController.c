#include "types.h"

extern void EfxMap_RequestReleaseThunk(u32 handle);

typedef struct {
    u32 a;
    u32 b;
    u8 c;
    u8 pad[3];
    u32 d;
    u32 e;
} G;

G gEfxMapController;

extern void ResourceHeap_InitExternalRegion(u32);
extern u32 EfxMap_CreateLoadRequest(u32);

void EfxMapController_InitializeLoad(u32 a, u32 b)
{
    gEfxMapController.a = a;
    ResourceHeap_InitExternalRegion(b);
    gEfxMapController.b = EfxMap_CreateLoadRequest(gEfxMapController.a);
    gEfxMapController.c = 0;
    gEfxMapController.d = 0;
}

extern void ResourceHeap_ClearExternalRegion(void);
extern void Map_SetRectangleCutoutsEnabled(u32);
extern void Mem_FreeThunk(u32);

void EfxMapController_ReleaseResources(void)
{
    if (gEfxMapController.a == 0 || gEfxMapController.b == 0) {
        return;
    }
    EfxMap_RequestReleaseThunk(gEfxMapController.b);
    ResourceHeap_ClearExternalRegion();
    gEfxMapController.b = 0;
    gEfxMapController.c = 0;
    Map_SetRectangleCutoutsEnabled(0);
    if (gEfxMapController.e == 0) {
        return;
    }
    Mem_FreeThunk(gEfxMapController.e);
    gEfxMapController.e = 0;
}

extern u32 EfxMapController_GetStatus(void);
extern s32 EfxMap_CreateInstance(u32, u32, u32, u32);
extern s32 Map_HasActiveRectangleCutouts(void);
extern s32 Map_GetRectangleCutoutCount(void);
extern u32 Mem_AllocSigned(u32, u32);
extern void MI_CpuFill8(u32, u32, u32);

s32 EfxMapController_CreateInstance(void)
{
    s32 r = 0;

    if (gEfxMapController.b != 0) {
        if (EfxMapController_GetStatus() == 3) {
            return r;
        }
        gEfxMapController.c = 0;
        r = EfxMap_CreateInstance(0, 0, 0, gEfxMapController.b);
    }
    Map_SetRectangleCutoutsEnabled(1);
    if (Map_HasActiveRectangleCutouts() != 0 && Map_GetRectangleCutoutCount() != 0) {
        gEfxMapController.e = Mem_AllocSigned(3, Map_GetRectangleCutoutCount() << 3);
        MI_CpuFill8(gEfxMapController.e, 0, Map_GetRectangleCutoutCount() << 3);
    }
    return r;
}

extern s32 EfxMap_StartSequence(u32 handle, s32 sequenceSelector);

void EfxMapController_LoadAndStartSequenceTask(G *g)
{
    gEfxMapController.b = EfxMap_CreateLoadRequest(gEfxMapController.a);
    goto cond;
body:
    ((void (*)(u32))g->d)(1);
cond:
    if (EfxMapController_GetStatus() != 2) goto body;
    if (EfxMap_CreateInstance(0, 0, 0, gEfxMapController.b) != 0) {
        EfxMap_StartSequence(gEfxMapController.b, gEfxMapController.c);
    }
}

extern void Task_Create(u32, void *, u32, u32);
extern s32 EfxMap_StartSequence(u32 handle, s32 sequenceSelector);

u32 EfxMapController_RequestSequence(u32 cmd)
{
    if (cmd == 0) {
        return 0;
    }
    if (gEfxMapController.b != 0) {
        if (EfxMapController_GetStatus() == 0) {
            Task_Create(4, EfxMapController_LoadAndStartSequenceTask, 0x800, 0xad);
            return 1;
        }
        if (cmd != 10) {
            gEfxMapController.c = cmd;
        }
        return EfxMap_StartSequence(gEfxMapController.b, cmd);
    }
    return 0;
}

extern u32 EfxMap_GetHandleStatus(u32);

u32 EfxMapController_GetStatus(void)
{
    return EfxMap_GetHandleStatus(gEfxMapController.b);
}

extern u32 EfxMapController_RequestSequence(u32);

void EfxMapController_InterruptOrRestoreSequence(u32 a, u32 b)
{
    gEfxMapController.d = a;
    if (a != 0) {
        if (b != 0) {
            EfxMapController_RequestSequence(10);
        } else {
            EfxMap_RequestReleaseThunk(gEfxMapController.b);
        }
    } else {
        EfxMapController_RequestSequence(gEfxMapController.c);
    }
}


u32 EfxMapController_GetRectangleCutoutBuffer(void)
{
    return gEfxMapController.e;
}

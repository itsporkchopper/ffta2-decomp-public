#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
} A;

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
} E;

extern A gEfxPoolSharedMagicResourceHandle;
extern u8 gEfxPoolResourceHeapOverrideIds[];
extern struct {
    u8 pad[0x284];
    u32 *p284;
} gEfxPoolEntryAndLoadStatePrefix;
extern u8 gEfxSceneActorAlphaTransitionPhaseStorage[];
extern E gEfxFirstActorPaletteTransitionByteCount[];
extern u8 gEfxScenePaletteTransitionControlStorage[];
extern void EfxElement_SetSceneActorCaptureEnabled(u32);
extern void EfxPool_RequestReleaseThunk(u32);
extern void EfxAudio_RequestArchiveReleaseAll(void);
extern void Mem_FreeAny(u32);
extern void MI_CpuFill8(void *, u32, u32);

void EfxPool_RequestSharedResourceCleanup(void)
{
    E *e;
    s32 i;

    if (gEfxPoolSharedMagicResourceHandle.w10 != 0) {
        return;
    }
    gEfxPoolSharedMagicResourceHandle.w10 = 1;
    if (gEfxPoolSharedMagicResourceHandle.w8 != 0) {
        EfxElement_SetSceneActorCaptureEnabled(1);
        gEfxPoolResourceHeapOverrideIds[0x7d] = 0;
        EfxPool_RequestReleaseThunk(gEfxPoolSharedMagicResourceHandle.w8);
        gEfxPoolSharedMagicResourceHandle.w8 = 0;
        gEfxPoolSharedMagicResourceHandle.wc = 0;
    }
    if (gEfxPoolEntryAndLoadStatePrefix.p284 != 0) {
        EfxPool_RequestReleaseThunk(*gEfxPoolEntryAndLoadStatePrefix.p284);
    }
    EfxAudio_RequestArchiveReleaseAll();
    MI_CpuFill8(gEfxSceneActorAlphaTransitionPhaseStorage, 0, 0x38);
    i = 0;
    goto cond;
body:
    e = &gEfxFirstActorPaletteTransitionByteCount[i];
    if (e->w4 != 0) {
        Mem_FreeAny(e->w4);
        e->w4 = 0;
    }
    if (e->w8 != 0) {
        Mem_FreeAny(e->w8);
        e->w8 = 0;
    }
    if (e->wc != 0) {
        Mem_FreeAny(e->wc);
        e->wc = 0;
    }
    MI_CpuFill8(e, 0, 0x14);
    i++;
cond:
    if (i < 0x12) goto body;
    MI_CpuFill8(gEfxScenePaletteTransitionControlStorage, 0, 0x424);
}

#include "types.h"

extern struct {
    u8 b0;
    u8 b1;
} gEfxSceneRuntimeInitClearedBytePair;
extern struct {
    u8 pad[0x34];
    u8 b34;
} gEfxSceneActorAlphaTransitionPhaseStorage;
extern u32 gEfxSceneRuntimeControl;
extern void Efx_InitInstanceAndResourceState(void);
extern void Efx_ResetDrawControlCodeAndValueThunk(void);
extern void EfxPool_InitializeEntries(void);
extern void EfxCommon_InitForScene(void);
extern void EfxMap_Init(void);
extern void Rand_SeedLcg(u32);
extern void EfxAudio_InitArchiveCache(void);
extern void Efx_SetNewSpriteTextureXFlipEnabled(u32);
extern void EfxElement_SetSceneOffsetScale(u32);
extern void Mem_ResetAllocMode(void);
extern void Efx_ResetTextureResourceHeapSelection(void);

void Efx_InitializeSceneRuntime(void)
{
    vu16 *d;

    Efx_InitInstanceAndResourceState();
    Efx_ResetDrawControlCodeAndValueThunk();
    EfxPool_InitializeEntries();
    EfxCommon_InitForScene();
    EfxMap_Init();
    Rand_SeedLcg(0x11b9);
    gEfxSceneRuntimeInitClearedBytePair.b0 = 0;
    gEfxSceneRuntimeInitClearedBytePair.b1 = 0;
    EfxAudio_InitArchiveCache();
    gEfxSceneActorAlphaTransitionPhaseStorage.b34 = 0x1f;
    Efx_SetNewSpriteTextureXFlipEnabled(0);
    EfxElement_SetSceneOffsetScale(0x1000);
    gEfxSceneRuntimeControl = 0;
    d = (vu16 *)0x4000060;
    *d = (*d & ~0x3000) | 4;
    *(vu16 *)0x4000340 = 0;
    *d = (*d & ~0x3000) | 8;
    Mem_ResetAllocMode();
    Efx_ResetTextureResourceHeapSelection();
}

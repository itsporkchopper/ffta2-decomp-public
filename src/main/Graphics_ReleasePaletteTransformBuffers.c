#include "types.h"

typedef struct {
    u32 f0;
    u32 baseColorsAddress;
    u32 redStepsFx12Address;
    u32 greenStepsFx12Address;
    u32 blueStepsFx12Address;
    u32 outputColorsAddress;
    u32 f18;
    u32 f1c;
} ScenePaletteTransformBufferRecordView;

typedef struct UnitActorPaletteListLinkView {
    struct UnitActorPaletteListLinkView *next;
} UnitActorPaletteListLinkView;

extern struct { u8 pad[0x2b6]; u8 actorPaletteCount; u8 p[5]; s32 untrackedPaletteAllocationKey; } gGraphicsCurrentScreenFadeValues;
extern ScenePaletteTransformBufferRecordView gGraphicsFirstActorPaletteTransformBufferState[];
extern ScenePaletteTransformBufferRecordView gGraphicsMapPaletteTransformState[];
extern u32 gGraphicsBackdropPaletteTransformBuffers[];
extern u8 gGraphicsPaletteTransformElapsedSteps[];
extern u8 *Battle_GetContext(void);
extern s32 Graphics_IsPaletteTransformComplete(void);
extern void Mem_FreeAny(u32 address);
extern void UnitActor_SetPaletteUpdatesEnabled(UnitActorPaletteListLinkView *actor, s32 enabled);
extern s32 Scene3D_HasWeatherResource(void);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Graphics_ReleasePaletteTransformBuffers(void)
{
    s32 paletteEntryIndex;
    ScenePaletteTransformBufferRecordView *actorPaletteTransform;
    UnitActorPaletteListLinkView *actorCursor;
    ScenePaletteTransformBufferRecordView *mapPaletteTransform;
    u32 *backdropBufferAddresses;

    actorCursor = *(UnitActorPaletteListLinkView **)(Battle_GetContext() + 0xc358);
    if (Graphics_IsPaletteTransformComplete() == 0) {
        return;
    }
    paletteEntryIndex = 0;
    goto c1;
b1:
    actorPaletteTransform = &gGraphicsFirstActorPaletteTransformBufferState[paletteEntryIndex];
    if (actorPaletteTransform->baseColorsAddress) Mem_FreeAny(actorPaletteTransform->baseColorsAddress);
    if (actorPaletteTransform->outputColorsAddress) Mem_FreeAny(actorPaletteTransform->outputColorsAddress);
    if (actorPaletteTransform->redStepsFx12Address) Mem_FreeAny(actorPaletteTransform->redStepsFx12Address);
    if (actorPaletteTransform->greenStepsFx12Address) Mem_FreeAny(actorPaletteTransform->greenStepsFx12Address);
    if (actorPaletteTransform->blueStepsFx12Address) Mem_FreeAny(actorPaletteTransform->blueStepsFx12Address);
    if (actorCursor != 0) {
        UnitActor_SetPaletteUpdatesEnabled(actorCursor, 1);
        actorCursor = actorCursor->next;
    }
    paletteEntryIndex++;
c1:
    if (paletteEntryIndex < gGraphicsCurrentScreenFadeValues.actorPaletteCount) goto b1;
    paletteEntryIndex = 0;
    goto c2;
b2:
    if (paletteEntryIndex == 1) {
        if (Scene3D_HasWeatherResource() == 0) goto n2;
    }
    mapPaletteTransform = &gGraphicsMapPaletteTransformState[paletteEntryIndex];
    if (mapPaletteTransform->baseColorsAddress) Mem_FreeAny(mapPaletteTransform->baseColorsAddress);
    if (mapPaletteTransform->outputColorsAddress) Mem_FreeAny(mapPaletteTransform->outputColorsAddress);
    if (mapPaletteTransform->redStepsFx12Address) Mem_FreeAny(mapPaletteTransform->redStepsFx12Address);
    if (mapPaletteTransform->greenStepsFx12Address) Mem_FreeAny(mapPaletteTransform->greenStepsFx12Address);
    if (mapPaletteTransform->blueStepsFx12Address) Mem_FreeAny(mapPaletteTransform->blueStepsFx12Address);
n2:
    paletteEntryIndex++;
c2:
    if (paletteEntryIndex < 2) goto b2;
    backdropBufferAddresses = gGraphicsBackdropPaletteTransformBuffers;
    if (backdropBufferAddresses[0]) Mem_FreeAny(backdropBufferAddresses[0]);
    if (backdropBufferAddresses[1]) Mem_FreeAny(backdropBufferAddresses[1]);
    if (backdropBufferAddresses[2]) Mem_FreeAny(backdropBufferAddresses[2]);
    if (backdropBufferAddresses[3]) Mem_FreeAny(backdropBufferAddresses[3]);
    MI_CpuFill8(gGraphicsPaletteTransformElapsedSteps, 0, 0x2a8);
    gGraphicsCurrentScreenFadeValues.untrackedPaletteAllocationKey = -1;
}

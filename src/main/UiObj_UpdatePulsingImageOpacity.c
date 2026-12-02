#pragma opt_strength_reduction off
#include "ui_object.h"
#include "ui_entry_result_presets.h"
typedef struct { u16 pulseCountdown; u8 imageElementTableIndex; u8 pad; } UiPulsingImageOpacityStateView;
typedef struct { u8 pad[0x8a]; UiPulsingImageOpacityStateView pulsingImageStates[3]; } UiObjectPulsingImageOpacityPrefixView;
extern const s16 gFxSinCosTable[];
extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiImage_SetOpacityWeight(void *imageElement, u32 opacityWeight);
void UiObj_UpdatePulsingImageOpacity(UiObjectPulsingImageOpacityPrefixView *object)
{
    u8 *pulseStateByteBase;
    s32 pulseIndex;
    u32 opacityWeight;
    u32 previousPulseCountdown;
    UiPulsingImageOpacityStateView *pulseState;
    pulseIndex = 0;
    goto c;
b:
    pulseStateByteBase = (u8 *)object + 0x8a;
    previousPulseCountdown = *(u16 *)(pulseStateByteBase + (pulseIndex << 2));
    pulseState = (UiPulsingImageOpacityStateView *)(pulseStateByteBase + (pulseIndex << 2));
    opacityWeight = 0;
    if (previousPulseCountdown == 0) {
        pulseState->pulseCountdown = 0x24;
    } else {
        pulseState->pulseCountdown = previousPulseCountdown - 1;
    }
    if (pulseState->pulseCountdown < 0x18) {
        s32 angleNumerator = (s32)pulseState->pulseCountdown << 15;
        s32 opacitySampleFx12 = gFxSinCosTable[(u16)(angleNumerator / 24) >> 4 << 1];
        opacityWeight = ((opacitySampleFx12 * 31) / 4096) & 0xff;
    }
    UiImage_SetOpacityWeight(UiElement_FindById(&((UiObj *)object)->elementStorage, gUiObjPulsingImageElementIds.pulsingImageElementIds[pulseState->imageElementTableIndex]), opacityWeight);
    pulseIndex++;
c:
    if (pulseIndex < 3) goto b;
}

#include "types.h"
typedef struct { u8 indicatorOriginXByte; u8 indicatorOriginYByte; u8 animationPhase; u8 phaseTick; } UiEntryResultCounterIndicatorAnimationStateView;
typedef struct { u8 pad[0x24]; u8 b24[0x8e]; s16 counterChanges[4]; UiEntryResultCounterIndicatorAnimationStateView e[4]; } UiEntryResultCounterAnimationPrefixView;
typedef struct { u8 pad[4]; u16 positiveIndicatorElementId; u16 nonpositiveIndicatorElementId; u32 f8; } UiEntryResultAnimatedCounterElementIdsView;
extern UiEntryResultAnimatedCounterElementIdsView gUiWindowEntryResultCounterElementIds[];
extern const u8 gUiWindowEntryResultCounterPhaseDurationsStorage[];
extern s16 gFxSinCosFirstQuadrantView[];
extern s32 _s32_div_f(s32 dividend, s32 divisor);
extern u8 *UiElement_FindById(void *elementStorage, s32 elementId);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void UiWindow_AnimateEntryResultCounterIndicators(UiEntryResultCounterAnimationPrefixView *window)
{
    u8 *indicatorElementAddress;
    s32 counterIndex;
    UiEntryResultCounterIndicatorAnimationStateView *indicatorState;
    UiEntryResultAnimatedCounterElementIdsView *counterElementIds;
    UiEntryResultCounterAnimationPrefixView *animationWindow;
    s32 indicatorYOffset;
    u32 bounceAngle;
    u32 phaseDurationTicks;
    s32 counterChange;
    animationWindow = window;
    counterIndex = 0;
    goto cond;
body:
    counterChange = animationWindow->counterChanges[counterIndex];
    if (counterChange == 0) goto next;
    indicatorState = &((UiEntryResultCounterIndicatorAnimationStateView *)((u8 *)animationWindow + 0xc4))[counterIndex];
    if (indicatorState->animationPhase == 4) goto next;
    counterElementIds = &gUiWindowEntryResultCounterElementIds[counterIndex];
    phaseDurationTicks = gUiWindowEntryResultCounterPhaseDurationsStorage[indicatorState->animationPhase];
    switch (indicatorState->animationPhase) {
    case 0:
        bounceAngle = (u16)_s32_div_f(indicatorState->phaseTick << 14, phaseDurationTicks);
        break;
    case 1:
        bounceAngle = (u16)_s32_div_f((phaseDurationTicks - indicatorState->phaseTick) << 14, phaseDurationTicks);
        break;
    case 2:
        bounceAngle = 0;
        break;
    }
    indicatorYOffset = (gFxSinCosFirstQuadrantView[((s32)bounceAngle >> 4) * 2] * 4) / 0x1000;
    if (counterChange > 0) {
        indicatorElementAddress = UiElement_FindById(animationWindow->b24, counterElementIds->positiveIndicatorElementId);
        indicatorYOffset = -indicatorYOffset;
    } else {
        indicatorElementAddress = UiElement_FindById(animationWindow->b24, counterElementIds->nonpositiveIndicatorElementId);
    }
    *(s16 *)(indicatorElementAddress + 0xe) = indicatorState->indicatorOriginYByte + indicatorYOffset;
    if (++indicatorState->phaseTick >= phaseDurationTicks) {
        indicatorState->phaseTick = 0;
        if (++indicatorState->animationPhase == 3) indicatorState->animationPhase = 0;
    }
next:
    counterIndex++;
cond:
    if (counterIndex < 4) goto body;
}

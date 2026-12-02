#include "ui_object.h"
typedef struct { u8 pad[0x81]; u8 baseElementYByte; u8 phaseIndex; u8 phaseFrame; u8 textureRectCycleIndex; u8 textureRectFrameCounter; } ItemRewardIndicatorView;
extern const u8 gUiWindowItemRewardIndicatorPhaseDurationsStorage[];
extern const s16 gFxSinCosTable[];
extern s32 _s32_div_f(s32 a, s32 b);
extern UiElement *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiImage_SetTextureRectIndex(void *imageElement, u8 textureRectIndex);
void UiWindow_AnimateItemRewardIndicator(ItemRewardIndicatorView *indicator)
{
    u32 phaseDuration;
    u32 phaseAngle;
    s32 sineValue;
    if (indicator->phaseIndex == 4) return;
    phaseDuration = gUiWindowItemRewardIndicatorPhaseDurationsStorage[indicator->phaseIndex];
    switch (indicator->phaseIndex) {
    case 0:
        phaseAngle = (u16)_s32_div_f(indicator->phaseFrame << 14, phaseDuration);
        break;
    case 1:
        phaseAngle = (u16)_s32_div_f((phaseDuration - indicator->phaseFrame) << 14, phaseDuration);
        break;
    case 2:
        phaseAngle = 0;
        break;
    }
    sineValue = ((const volatile s16 *)gFxSinCosTable)[((s32)phaseAngle >> 4) * 2];
    UiElement_FindById(&((UiObj *)indicator)->elementStorage, 0xd)->y = indicator->baseElementYByte - (sineValue * 4) / 0x1000;
    if (++indicator->phaseFrame >= phaseDuration) {
        indicator->phaseFrame = 0;
        if (++indicator->phaseIndex == 3) indicator->phaseIndex = 0;
    }
    if (++indicator->textureRectFrameCounter < 0x10) return;
    indicator->textureRectFrameCounter = 0;
    if (++indicator->textureRectCycleIndex >= 4) indicator->textureRectCycleIndex = 0;
    UiImage_SetTextureRectIndex(UiElement_FindById(&((UiObj *)indicator)->elementStorage, 0xe), indicator->textureRectCycleIndex + 0x43);
}

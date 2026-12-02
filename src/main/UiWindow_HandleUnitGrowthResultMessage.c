#include "ui_object.h"
#include "ui_transition_preset.h"
typedef struct { u32 maximumBonusSelected : 1; u32 hideBonusDisplay : 1; u32 growthStageIncreased : 1; u32 rest : 29; } UiUnitGrowthResultRuntimeFlags;
typedef struct { s32 maximumBonusSelected : 1; s32 hideBonusDisplay : 1; s32 rest : 30; } UiUnitGrowthResultCreationFlags;
typedef struct { u32 unitAddress; u8 unitResultCount; u8 unitResultIndex; u8 resultCode; u8 growthGain; u16 growthBonus; u16 pada; UiUnitGrowthResultCreationFlags resultFlags; u32 layoutDataAddress; } UiUnitGrowthResultCreationArgs;
typedef struct { s32 messageId; UiUnitGrowthResultCreationArgs *creationArgs; u32 id; } UiUnitGrowthResultMessagePrefixView;
typedef struct {
    u8 pad[0x7c];
    u8 lifecyclePhase;
    u8 pad7d[3];
    u32 unitAddress;
    u8 unitResultCount;
    u8 unitResultIndex;
    u8 resultCode;
    u8 growthGain;
    u16 growthBonus;
    u8 pad8a[14];
    UiUnitGrowthResultRuntimeFlags resultFlags;
} UiUnitGrowthResultWindowView;
extern const UiTransitionPreset gUiWindowUnitGrowthResultTransitionPreset;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 layoutDataAddress, s32 layoutId, void *parentObject);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiWindow_ApplyAndDisplayUnitGrowthResults(UiUnitGrowthResultWindowView *window);
extern void UiObj_UpdatePulsingImageOpacity(UiUnitGrowthResultWindowView *object);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(void *object, void *descriptors);
extern void UiObj_ShowTree(void *object);
extern void UiObj_SaveRenderCounters(void *object);
extern void UiObj_RestoreRenderCounters(void *object);
extern s32 Stub_ReturnZero(void *o, s32 a);
s32 UiWindow_HandleUnitGrowthResultMessage(UiUnitGrowthResultWindowView *window, UiUnitGrowthResultMessagePrefixView *message)
{
    UiTransitionPreset transitionPair;
    UiLayoutHeader *layoutHeader;
    UiUnitGrowthResultCreationArgs *creationArgs;
    UiElement *resultElement;
    u32 layoutDataAddress;
    switch (message->messageId) {
    case 1:
        creationArgs = message->creationArgs;
        window->unitAddress = creationArgs->unitAddress;
        window->unitResultCount = creationArgs->unitResultCount;
        window->unitResultIndex = creationArgs->unitResultIndex;
        window->resultCode = creationArgs->resultCode;
        window->growthGain = creationArgs->growthGain;
        window->growthBonus = creationArgs->growthBonus;
        window->resultFlags.maximumBonusSelected = creationArgs->resultFlags.maximumBonusSelected;
        window->resultFlags.hideBonusDisplay = creationArgs->resultFlags.hideBonusDisplay;
        window->resultFlags.growthStageIncreased = 0;
        layoutDataAddress = creationArgs->layoutDataAddress;
        if (window == 0) layoutHeader = 0;
        else layoutHeader = UiElements_BuildFromLayout(&((UiObj *)window)->elementStorage, layoutDataAddress, 4, window);
        resultElement = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x3e);
        resultElement->flagsWord |= UI_ELEMENT_FLAG_BOUNDS_COLLECTION;
        UiWindow_ApplyAndDisplayUnitGrowthResults(window);
        window->lifecyclePhase = 3;
        UiObj_SetRect(window, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        transitionPair = gUiWindowUnitGrowthResultTransitionPreset;
        UiObj_ConfigureTransitions(window, &transitionPair);
        UiObj_ShowTree(window);
        break;
    case 5:
        window->lifecyclePhase = 4;
        break;
    case 10:
        if (((s32)(*(u32 *)&window->resultFlags << 31) >> 31) != 0) UiObj_UpdatePulsingImageOpacity(window);
        if (window->unitResultIndex != window->unitResultCount - 1) UiObj_SaveRenderCounters(window);
        break;
    case 11:
        if (window->unitResultIndex != window->unitResultCount - 1) UiObj_RestoreRenderCounters(window);
        break;
    case 6:
        window->lifecyclePhase = 6;
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

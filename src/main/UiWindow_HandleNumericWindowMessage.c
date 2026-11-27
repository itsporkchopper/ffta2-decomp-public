#include "types.h"
extern void UiWindow_RegisterNumericWindow(s32, void *);
extern void MI_CpuCopy8(void *, void *, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void *ResourceLoad_Start(void *, s32, void *);
extern void *ResourceLoad_GetFilePayloadByKey(void *, void *);
extern void *UiElements_BuildFromLayout(void *, void *, s32, void *);
extern void *UiElement_FindById(void *, u32);
extern void UiElement_SetVisibleWithChildren(void *, u32);
extern void UiWindow_RefreshDisplayedNumericValue(void *);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiObj_ShowTree(void *);
extern void LineStepper_StepYMajor(void *);
extern u8 *SaveData_GetUnitRosterBase(void);
extern void SaveData_AdjustBoundedIntCounter(s32);
extern void SaveData_AdjustChargeAmountClamped(s32);
extern void UiWindow_PlayNumericAdjustmentSound(void *);
extern void UiObj_RequestDestroy(void *);
extern void ResourceLoad_RequestDestroy(void *);
extern s32 Stub_ReturnZero(void *, s32);
extern u32 gUiWindowNumericLayoutLoadDescriptor[2];
extern u8 gUiWindowNumericLayoutKeyStorage[];
extern u32 gUiWindowNumericVariantElementIds[];
extern u16 gUiWindowNumericTransitionPreset[8];

typedef struct { s32 closeRequested : 1; u32 r : 31; } C4;
typedef struct { u32 w[2]; } W2;
typedef struct { u16 h[8]; } B;

typedef struct {
    u8 pad0[0x78]; u32 f78; u32 displayType; s32 lifecyclePhase; s32 valueSourceMode; u32 localValue; s32 placementMode; s16 xPlacementOperand; s16 yPlacementOperand;
    u32 animatedValue; u8 pad1[0x24]; s32 remainingAnimationSteps; u32 displayedValue; C4 fc4; void *resourceLoadRequest;
} UiNumericWindowStateView;

s32 UiWindow_HandleNumericWindowMessage(UiNumericWindowStateView *window, u32 *message) {
    switch (message[0]) {
    case 1: {
        W2 loadDescriptor = *(W2 *)gUiWindowNumericLayoutLoadDescriptor;
        *(u32 *)&window->fc4 = 0;
        {
            u32 t = message[1];
            window->displayType = t;
            UiWindow_RegisterNumericWindow(t, window);
        }
        if (message[2] != 0) MI_CpuCopy8((void *)message[2], (u8 *)window + 0x84, 0x10);
        else MI_CpuFill8((u8 *)window + 0x84, 0, 0x10);
        if (window->displayType == 4 && window->valueSourceMode == 0) window->valueSourceMode = 2;
        window->lifecyclePhase = 1;
        MI_CpuFill8((u8 *)window + 0x94, 0, 0x2c);
        window->resourceLoadRequest = ResourceLoad_Start(&loadDescriptor, 1, window);
        break;
    }
    case 7: {
        void *layoutData;
        u8 *layoutRect;
        s32 selectedVariantIndex, variantIndex;
        s16 windowX, windowY, windowWidth, windowHeight;
        B transitionPreset;
        layoutData = ResourceLoad_GetFilePayloadByKey(window->resourceLoadRequest, gUiWindowNumericLayoutKeyStorage);
        if (window == 0) layoutRect = 0;
        else layoutRect = UiElements_BuildFromLayout((u8 *)window + 0x24, layoutData, 6, window);
        switch (window->displayType) {
        case 1: selectedVariantIndex = 0; break;
        case 0: case 2: selectedVariantIndex = 1; break;
        case 3: selectedVariantIndex = 2; break;
        case 4: selectedVariantIndex = 3; break;
        default: break;
        }
        variantIndex = 0;
        goto c7;
    b7:
        {
            void *q = UiElement_FindById((u8 *)window + 0x24, gUiWindowNumericVariantElementIds[variantIndex]);
            UiElement_SetVisibleWithChildren(q, (u8)(variantIndex == selectedVariantIndex ? 1 : 0));
        }
        variantIndex++;
    c7:
        if ((u32)variantIndex < 4) goto b7;
        UiWindow_RefreshDisplayedNumericValue(window);
        {
            s32 mode = window->placementMode;
            windowX = *(s16 *)(layoutRect + 4);
            windowY = *(s16 *)(layoutRect + 6);
            windowWidth = *(s16 *)(layoutRect + 8);
            windowHeight = *(s16 *)(layoutRect + 10);
            switch (mode) {
            case 1: case 2:
                if (window->xPlacementOperand > 0x800) window->xPlacementOperand = windowX + (window->xPlacementOperand - 0xfff);
                if (window->yPlacementOperand > 0x800) window->yPlacementOperand = windowY + (window->yPlacementOperand - 0xfff);
                windowX = window->xPlacementOperand;
                windowY = window->yPlacementOperand;
                if (window->placementMode == 2) windowY = windowY - windowHeight;
                break;
            case 3:
                if (window->xPlacementOperand > 0x800) window->xPlacementOperand = window->xPlacementOperand - 0xfff;
                if (window->yPlacementOperand > 0x800) window->yPlacementOperand = window->yPlacementOperand - 0xfff;
                windowX = windowX + window->xPlacementOperand;
                windowY = windowY + window->yPlacementOperand;
                break;
            case 0:
            default:
                break;
            }
        }
        UiObj_SetRect(window, windowX, windowY, (u16)windowWidth, (u16)windowHeight);
        transitionPreset = *(B *)gUiWindowNumericTransitionPreset;
        if (window->displayType == 4) {
            transitionPreset.h[1] = 0x40;
            transitionPreset.h[5] = 0x40;
        }
        UiObj_ConfigureTransitions(window, &transitionPreset);
        window->lifecyclePhase = 3;
        UiObj_ShowTree(window);
        break;
    }
    case 5:
        window->lifecyclePhase = 4;
        break;
    case 8:
        if (window->lifecyclePhase == 4) {
            u32 currentSourceValue;
            if (window->remainingAnimationSteps > 0) {
                LineStepper_StepYMajor((u8 *)window + 0x94);
                switch (window->valueSourceMode) {
                case 0:
                    {
                        u32 integerCounterValue = *(u32 *)(SaveData_GetUnitRosterBase() + 0x25dc);
                        SaveData_AdjustBoundedIntCounter(window->animatedValue - integerCounterValue);
                    }
                    break;
                case 2:
                    {
                        u32 chargeAmountValue = *(u16 *)(SaveData_GetUnitRosterBase() + 0x25e0);
                        SaveData_AdjustChargeAmountClamped(window->animatedValue - chargeAmountValue);
                    }
                    break;
                default:
                    window->localValue = window->animatedValue;
                    break;
                }
                UiWindow_RefreshDisplayedNumericValue(window);
                if (window->remainingAnimationSteps <= 0) UiWindow_PlayNumericAdjustmentSound(window);
            } else {
                switch (window->valueSourceMode) {
                case 0: currentSourceValue = *(u32 *)(SaveData_GetUnitRosterBase() + 0x25dc); break;
                case 2: currentSourceValue = *(u16 *)(SaveData_GetUnitRosterBase() + 0x25e0); break;
                default: currentSourceValue = window->localValue; break;
                }
                if (window->displayedValue != currentSourceValue) UiWindow_RefreshDisplayedNumericValue(window);
                if (window->fc4.closeRequested) {
                    UiObj_RequestDestroy(window);
                    window->lifecyclePhase = 5;
                    if (window != 0) window->f78 |= 0x80;
                    window->fc4.closeRequested = 0;
                }
            }
        }
        break;
    case 2:
        if (window->resourceLoadRequest) {
            ResourceLoad_RequestDestroy(window->resourceLoadRequest);
            window->resourceLoadRequest = 0;
        }
        UiWindow_RegisterNumericWindow(window->displayType, 0);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

#include "types.h"
typedef struct UiEntryResultsListWindowView UiEntryResultsListWindowView;
struct UiEntryResultsListWindowView {
    u8 pad0[0x7c]; u8 lifecyclePhase; u8 pad7d[3]; u16 saturatingUpdateCount; u16 inputAndCloseDelayFrames; u16 entryId; u8 pad86[0x3a];
    u32 itemIconTextureBuffer; u8 counterIndicatorAnimationStates[0x10]; u8 pad_d4[0];
    UiEntryResultsListWindowView *resultListController;
    s32 resultsMessageChildEnabled : 1; s32 hasLeadingNonItemRow : 1; s32 fd8_2 : 1; s32 closeDelayActive : 1; s32 fd8_r : 28;
    u32 resultsMessageChildAddress; u32 layoutDataAddress; u32 resourceLoadRequest;
};
typedef struct { u32 messageId; u8 *initializationParameters; } UiEntryResultsListMessage;
typedef struct { u8 pad[4]; s16 xPosition; s16 yPosition; u16 width; u16 height; } UiEntryResultsLayoutRectView;
typedef struct { u8 pad[0x14]; UiEntryResultsListWindowView *listController; } UiEntryResultsListElementView;
typedef struct { u16 entryId; u16 pad; u32 f4; u32 layoutDataAddress; } UiEntryResultsListInitView;
extern u8 gUiWindowEntryResultsListLoadDescriptors[];
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 ResourceLoad_Start(void *loadDescriptors, s32 descriptorCount, void *completionReceiver);
extern void ResourceLoad_RequestDestroy(u32 loadRequestAddress);
extern u32 ResourceLoad_GetSoundPlayerByKey(u32 loadRequestAddress, s32 soundPlayerKey);
extern u32 ResourceLoad_GetItemIconTexture(u32 loadRequestAddress);
extern void SndPlayer_Start(u32 soundPlayerAddress, s32 sequenceId);
extern void SndPlayer_FadeVolume(u32 soundPlayerAddress, s32 fadeStepCount, s32 targetVolumePercent);
extern void WorldMap_SetAreaTextureVisibleThunk(s32 a);
extern UiEntryResultsLayoutRectView *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResourceAddress, s32 layoutId, void *parentObject);
extern UiEntryResultsListElementView *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiList_SetItemDrawCallback(void *listController, void *itemDrawCallback);
extern void UiWindow_DrawEntryResultsListRow(void);
extern void UiImage_SetTexture(void *imageElement, u32 textureAddress);
extern void MenuWidget_MarkRepresentativeEntryGroupFlagged(u32 entryId);
extern void SaveData_UpdateFlaggedEntryCount(void);
extern void MenuWidget_ApplyEntryStateFourteenTransition(u32 entryId);
extern void UiWindow_ApplyAndDisplayEntryResults(UiEntryResultsListWindowView *resultsWindow);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, u32 width, u32 height);
extern void UiObj_ShowTree(void *object);
extern u32 UiWindow_CreateEntryResultsMessageChild(u32 layoutResourceAddress);
extern void UiWindow_AnimateEntryResultCounterIndicators(UiEntryResultsListWindowView *resultsWindow);
extern void UiObj_HideTree(UiEntryResultsListWindowView *object);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *xOut, u8 *yOut);
extern void MenuGraphics_ClearEntryResultCounterChangesPending(void);
extern void UiWindow_RequestEntryResultsChildDestroy(u32 messageChildAddress);
extern void Mem_Free(u32 allocationAddress);
extern void Stub_ReturnZero(void *o, s32 a);
s32 UiWindow_HandleEntryResultsListMessage(UiEntryResultsListWindowView *window, UiEntryResultsListMessage *message)
{
    UiEntryResultsListInitView *initialization;
    UiEntryResultsLayoutRectView *layoutRect;
    u32 k;
    u32 v;
    u32 listRenderChildAddress;
    u8 touchCoordinates[2];
    switch (message->messageId) {
    case 1:
        initialization = (UiEntryResultsListInitView *)message->initializationParameters;
        *(u32 *)((u8 *)window + 0xd8) = 0;
        window->entryId = initialization->entryId;
        window->fd8_2 = initialization->f4;
        window->layoutDataAddress = initialization->layoutDataAddress;
        window->itemIconTextureBuffer = 0;
        window->resultsMessageChildAddress = 0;
        window->saturatingUpdateCount = 0;
        window->inputAndCloseDelayFrames = 0x3c;
        window->lifecyclePhase = 1;
        MI_CpuFill8(window->counterIndicatorAnimationStates, 0, 0x10);
        window->resourceLoadRequest = ResourceLoad_Start(gUiWindowEntryResultsListLoadDescriptors, 2, window);
        break;
    case 7:
        WorldMap_SetAreaTextureVisibleThunk(0);
        k = window->layoutDataAddress;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout((u8 *)window + 0x24, k, 1, window);
        }
        window->resultListController = UiElement_FindById((u8 *)window + 0x24, 0x48)->listController;
        UiList_SetItemDrawCallback(window->resultListController, UiWindow_DrawEntryResultsListRow);
        v = ResourceLoad_GetItemIconTexture(window->resourceLoadRequest);
        if (window->resultListController != 0) {
            listRenderChildAddress = *(u32 *)((u8 *)window->resultListController + 0x7c);
        } else {
            listRenderChildAddress = 0;
        }
        UiImage_SetTexture(UiElement_FindById((u8 *)listRenderChildAddress + 0x24, 3), v);
        if (window->fd8_2) MenuWidget_MarkRepresentativeEntryGroupFlagged(window->entryId);
        SaveData_UpdateFlaggedEntryCount();
        MenuWidget_ApplyEntryStateFourteenTransition(window->entryId);
        UiWindow_ApplyAndDisplayEntryResults(window);
        UiObj_SetRect(window, layoutRect->xPosition, layoutRect->yPosition, layoutRect->width, layoutRect->height);
        UiObj_ShowTree(window);
        break;
    case 3:
        SndPlayer_Start(ResourceLoad_GetSoundPlayerByKey(window->resourceLoadRequest, 0x2d), 0);
        window->lifecyclePhase = 3;
        break;
    case 5:
        if (window->resultsMessageChildEnabled) window->resultsMessageChildAddress = UiWindow_CreateEntryResultsMessageChild(window->layoutDataAddress);
        window->lifecyclePhase = 4;
        break;
    case 8:
        if (window->saturatingUpdateCount < 0x1e0) window->saturatingUpdateCount++;
        UiWindow_AnimateEntryResultCounterIndicators(window);
        if (window->closeDelayActive) {
            if (window->inputAndCloseDelayFrames != 0) window->inputAndCloseDelayFrames--;
            if (window->inputAndCloseDelayFrames == 0) {
                UiObj_HideTree(window);
                window->lifecyclePhase = 5;
            }
        }
        break;
    case 12:
        if (window->lifecyclePhase != 4) break;
        if (window->closeDelayActive) break;
        if (window->inputAndCloseDelayFrames != 0) {
            window->inputAndCloseDelayFrames--;
            break;
        }
        v = Pad_GetPressed();
        k = Touch_GetFlags();
        if (Touch_GetPos(&touchCoordinates[1], &touchCoordinates[0]) != 0) {
            if (k & 2) v = 3;
        }
        if ((v & 3) == 0) break;
        if (window->saturatingUpdateCount >= 0x1e0) {
            UiObj_HideTree(window);
            window->lifecyclePhase = 5;
            break;
        }
        SndPlayer_FadeVolume(ResourceLoad_GetSoundPlayerByKey(window->resourceLoadRequest, 0x2d), 0x1e, 0);
        window->inputAndCloseDelayFrames = 0x26;
        window->closeDelayActive = 1;
        break;
    case 4:
        WorldMap_SetAreaTextureVisibleThunk(1);
        MenuGraphics_ClearEntryResultCounterChangesPending();
        if (window->resultsMessageChildAddress != 0) {
            UiWindow_RequestEntryResultsChildDestroy(window->resultsMessageChildAddress);
            window->resultsMessageChildAddress = 0;
        }
        break;
    case 6:
        window->lifecyclePhase = 6;
        break;
    case 2:
        if (window->resourceLoadRequest != 0) {
            ResourceLoad_RequestDestroy(window->resourceLoadRequest);
            window->resourceLoadRequest = 0;
        }
        if (window->itemIconTextureBuffer != 0) {
            if (window->itemIconTextureBuffer != 0) Mem_Free(window->itemIconTextureBuffer);
            window->itemIconTextureBuffer = 0;
        }
        break;
    default:
        Stub_ReturnZero(window, 0);
        return;
    }
    return 0;
}

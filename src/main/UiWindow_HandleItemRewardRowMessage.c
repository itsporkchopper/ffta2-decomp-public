#include "ui_object.h"
#include "ui_transition_preset.h"
typedef struct {
    UiObj base; u8 rowLifecycleState; u8 pad7d[3]; u8 rowIndex; u8 hideCountdown; u16 itemId; u32 itemIconTexture; u32 layoutResource; u32 resourceLoadGroup;
} ItemRewardRowStatePrefixView;
typedef struct { u32 messageId; u8 *initializationParameters; } ItemRewardRowMessagePrefixView;
typedef struct { u8 rowIndex; u8 b1; u16 itemId; u32 itemIconTexture; u32 layoutResource; } ItemRewardRowInitializationView;
extern const UiTransitionPreset gUiWindowItemRewardRowTransitions;
extern u32 ItemIcon_GetBankIndex(u32 itemId);
extern u32 ResourceLoad_Start(void *descriptors, s32 descriptorCount, void *completionReceiver);
extern void ResourceLoad_RequestDestroy(u32 loadGroup);
extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResource, s32 layoutId, void *parentObject);
extern void UiWindow_PopulateItemRewardRow(void *rowWindow, u32 itemIconTexture);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(void *object, void *transitionDescriptors);
extern void UiObj_ShowTree(void *object);
extern void UiObj_HideTree(void *object);
extern s32 Stub_ReturnZero(void *object, s32 value);
s32 UiWindow_HandleItemRewardRowMessage(ItemRewardRowStatePrefixView *rowWindow, ItemRewardRowMessagePrefixView *message)
{
    ItemRewardRowInitializationView *initializationParameters;
    u32 v;
    u32 layoutResource;
    UiLayoutHeader *layoutHeader;
    UiTransitionPreset transitionStorage;
    struct { u8 resourceKind; u8 allocationHeapId; u32 packedIconLoadArgument; } iconLoadDescriptor;
    switch (message->messageId) {
    case 1:
        initializationParameters = (ItemRewardRowInitializationView *)message->initializationParameters;
        rowWindow->rowIndex = initializationParameters->rowIndex;
        rowWindow->hideCountdown = 0;
        rowWindow->itemId = initializationParameters->itemId;
        rowWindow->itemIconTexture = initializationParameters->itemIconTexture;
        rowWindow->layoutResource = initializationParameters->layoutResource;
        rowWindow->rowLifecycleState = 1;
        v = ItemIcon_GetBankIndex(rowWindow->itemId);
        iconLoadDescriptor.resourceKind = 10;
        iconLoadDescriptor.allocationHeapId = 5;
        iconLoadDescriptor.packedIconLoadArgument = v << 16;
        rowWindow->resourceLoadGroup = ResourceLoad_Start(&iconLoadDescriptor, 1, rowWindow);
        break;
    case 7:
        layoutResource = rowWindow->layoutResource;
        if (rowWindow == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(&rowWindow->base.elementStorage, layoutResource, 6, rowWindow);
        }
        UiWindow_PopulateItemRewardRow(rowWindow, rowWindow->itemIconTexture);
        if (rowWindow->resourceLoadGroup != 0) {
            ResourceLoad_RequestDestroy(rowWindow->resourceLoadGroup);
            rowWindow->resourceLoadGroup = 0;
        }
        rowWindow->rowLifecycleState = 3;
        UiObj_SetRect(rowWindow, layoutHeader->originX, (s16)(layoutHeader->originY + layoutHeader->height * rowWindow->rowIndex), layoutHeader->width, layoutHeader->height);
        transitionStorage = gUiWindowItemRewardRowTransitions;
        UiObj_ConfigureTransitions(rowWindow, &transitionStorage);
        UiObj_ShowTree(rowWindow);
        break;
    case 5:
        rowWindow->rowLifecycleState = 4;
        break;
    case 8:
        v = rowWindow->hideCountdown;
        if (v != 0) {
            v--;
            rowWindow->hideCountdown = v;
            if ((v & 0xff) == 0) UiObj_HideTree(rowWindow);
        }
        break;
    case 6:
        rowWindow->rowLifecycleState = 6;
        break;
    default:
        return Stub_ReturnZero(rowWindow, 0);
    }
    return 0;
}

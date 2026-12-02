#include "ui_object.h"
#include "ui_transition_preset.h"
typedef struct { s32 type; u32 *resourceArgPtr; u32 id; } EntryUnitGrowthMessage;
typedef struct { u8 pad[0x7c]; u8 lifecyclePhase; } EntryUnitGrowthWindowView;
extern const UiTransitionPreset gUiWindowEntryUnitGrowthLayoutTransitions;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, u32 resourceArg, s32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(void *object, void *descriptors);
extern void UiObj_ShowTree(void *treeCursor);
extern s32 Stub_ReturnZero(void *o, s32 a);
s32 UiWindow_HandleEntryUnitGrowthLayoutMessage(EntryUnitGrowthWindowView *object, EntryUnitGrowthMessage *message)
{
    UiTransitionPreset transitionPreset;
    UiLayoutHeader *layoutHeader;
    u32 resourceArg;
    switch (message->type) {
    case 1:
        resourceArg = *message->resourceArgPtr;
        if (object == 0) layoutHeader = 0;
        else layoutHeader = UiElements_BuildFromLayout(&((UiObj *)object)->elementStorage, resourceArg, 0, object);
        UiObj_SetRect(object, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        transitionPreset = gUiWindowEntryUnitGrowthLayoutTransitions;
        UiObj_ConfigureTransitions(object, &transitionPreset);
        UiObj_ShowTree(object);
        break;
    case 5:
        object->lifecyclePhase = 4;
        break;
    case 6:
        object->lifecyclePhase = 6;
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}

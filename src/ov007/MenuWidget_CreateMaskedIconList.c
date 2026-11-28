#include "types.h"

typedef struct { s32 skipShowTransition : 1; s32 skipHideTransition : 1; } MenuWidgetMaskedIconListTransitionFlags;
typedef struct { u32 cellRecords, initialSelectionIndex, layoutResource, eventReceiver; MenuWidgetMaskedIconListTransitionFlags transitionFlags; } MenuWidgetMaskedIconListInitArguments;
typedef struct { u32 x; void *initArguments; u32 y; } MenuWidgetMaskedIconListCreateMessageView;

extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 UiObj_Create(u32 objectStorage, u32 objectSize, void *messageHandler, void *createMessage);
extern void MenuWidget_HandleMaskedIconListMessage();

u32 MenuWidget_CreateMaskedIconList(u32 cellRecords, u32 initialSelectionIndex, u32 layoutResource, u32 eventReceiver, MenuWidgetMaskedIconListTransitionFlags *transitionFlags)
{
    MenuWidgetMaskedIconListCreateMessageView createMessage;
    MenuWidgetMaskedIconListInitArguments initArguments;
    MI_CpuFill8(&initArguments, 0, 0x14);
    initArguments.cellRecords = cellRecords;
    initArguments.initialSelectionIndex = initialSelectionIndex;
    initArguments.layoutResource = layoutResource;
    initArguments.eventReceiver = eventReceiver;
    if (transitionFlags != 0) {
        initArguments.transitionFlags.skipShowTransition = transitionFlags->skipShowTransition;
        initArguments.transitionFlags.skipHideTransition = transitionFlags->skipHideTransition;
    }
    createMessage.initArguments = &initArguments;
    return UiObj_Create(0, 0xa4, MenuWidget_HandleMaskedIconListMessage, &createMessage);
}

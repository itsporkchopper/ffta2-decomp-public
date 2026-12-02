#include "menu_widget_kinds.h"

typedef struct { s32 skipShowTransition : 1; s32 skipHideTransition : 1; } MenuWidgetListHostTransitionFlags;
typedef struct { u32 layoutResource; MenuWidgetListHostTransitionFlags transitionFlags; } MenuWidgetListHostInitStorage;
typedef struct { u32 x; void *initArgs; u32 y; } MenuWidgetCreateMessageStorage;

extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void *UiObj_Create(u32 objectStorage, u32 size, void *handlerAddress, void *initMessage);
extern void MenuWidget_HandleListHostMessage();

MenuWidgetListHost *MenuWidget_CreateListHost(u32 layoutResource, MenuWidgetListHostTransitionFlags *transitionFlags)
{
    MenuWidgetCreateMessageStorage createMessage;
    MenuWidgetListHostInitStorage initStorage;
    MI_CpuFill8(&initStorage, 0, 8);
    initStorage.layoutResource = layoutResource;
    if (transitionFlags != 0) {
        initStorage.transitionFlags.skipShowTransition = transitionFlags->skipShowTransition;
        initStorage.transitionFlags.skipHideTransition = transitionFlags->skipHideTransition;
    }
    createMessage.initArgs = &initStorage;
    return UiObj_Create(0, sizeof(MenuWidgetListHost), MenuWidget_HandleListHostMessage, &createMessage);
}

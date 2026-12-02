#include "menu_widget_kinds.h"
typedef struct { s32 hitRegionEnabled : 1; s32 contentPanelOnly : 1; } MenuWidgetCompositeInputFlags;
typedef struct { u32 hitRegionEnabled : 1; u32 contentPanelOnly : 1; } MenuWidgetCompositeInitFlags;
typedef struct { u8 menuKind; u8 pad; u16 contentId; MenuWidgetCompositeInitFlags flags; } MenuWidgetCompositeInitStorage;
typedef struct { u32 x; MenuWidgetCompositeInitStorage *initArgs; u32 initialPageSelection; } MenuWidgetCompositeCreateMessage;
extern void MenuWidget_HandleCompositeMenuMessage(void);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void *UiObj_Create(u32 objectStorage, u32 size, void *handlerAddress, void *initMessage);
MenuWidgetCompositeMenu *MenuWidget_CreateCompositeMenu(u8 menuKind, u16 contentId, MenuWidgetCompositeInputFlags *inputFlags, u32 initialPageSelection)
{
    MenuWidgetCompositeInitStorage initStorage;
    MenuWidgetCompositeCreateMessage createMessage;
    MI_CpuFill8(&initStorage, 0, 8);
    initStorage.menuKind = menuKind;
    initStorage.contentId = contentId;
    if (inputFlags != 0) {
        initStorage.flags.hitRegionEnabled = inputFlags->hitRegionEnabled;
        initStorage.flags.contentPanelOnly = inputFlags->contentPanelOnly;
    }
    createMessage.initArgs = &initStorage;
    createMessage.initialPageSelection = initialPageSelection;
    return UiObj_Create(0, sizeof(MenuWidgetCompositeMenu), MenuWidget_HandleCompositeMenuMessage, &createMessage);
}

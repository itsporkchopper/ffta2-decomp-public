#include "menu_widget_kinds.h"

extern void MI_CpuFill8(void *, int, int);
extern void *UiObj_Create(void *objectStorage, u32 size, u32 handlerAddress, void *initMessage);
struct MenuWidgetContentListsEvent;
extern u32 MenuWidget_HandleContentListsMessage(MenuWidgetContentLists *window, struct MenuWidgetContentListsEvent *message);

typedef struct {
    u8 contentMode;
    u8 menuKind;
    u8 pageView;
    u8 pad3;
    u16 contentId;
    u8 pad6[0xb];
    u8 initialPreviewIndex;
    u8 pad12[0xe];
} MenuWidgetPresetContentInitStorage;

MenuWidgetContentLists *MenuWidget_CreatePresetContentLists(u16 contentId, u8 initialPreviewIndex)
{
    struct { u32 x; MenuWidgetPresetContentInitStorage *initArgs; u32 y; } createMessage;
    MenuWidgetPresetContentInitStorage initStorage;
    MI_CpuFill8(&initStorage, 0, 0x20);
    initStorage.contentMode = 1;
    initStorage.menuKind = 5;
    initStorage.pageView = 3;
    initStorage.contentId = contentId;
    initStorage.initialPreviewIndex = initialPreviewIndex;
    createMessage.initArgs = &initStorage;
    return UiObj_Create(0, sizeof(MenuWidgetContentLists), (u32)MenuWidget_HandleContentListsMessage, &createMessage);
}

#include "menu_widget_kinds.h"

extern void MI_CpuFill8(void *, int, int);
extern void *UiObj_Create(int, int, void *, void *);
extern void MenuWidget_HandleContentListsMessage(void);

typedef struct {
    u8 contentMode;
    u8 menuKind;
    u8 viewIndex;
    u8 pad3;
    u16 contentId;
    u16 pad6;
    u32 stringTable;
    u32 fc;
    u8 initialStringListIndex;
    u8 pad11[3];
    u32 iconSourceData;
    u32 secondaryIconSourceData;
    u32 previewResourceLoadGroup;
} MenuWidgetContentListsInitStorage;

MenuWidgetContentLists *MenuWidget_CreateContentLists(u8 menuKind, u8 pageView, u16 contentId, u32 stringTable, u32 e, u8 stringListInitialIndex, u32 iconSourceData, u32 secondaryIconSourceData, u32 previewResourceLoadGroup)
{
    struct { u32 x; MenuWidgetContentListsInitStorage *initArgs; u32 y; } createMessage;
    MenuWidgetContentListsInitStorage initStorage;
    MI_CpuFill8(&initStorage, 0, 0x20);
    initStorage.contentMode = 0;
    initStorage.menuKind = menuKind;
    initStorage.viewIndex = pageView;
    initStorage.contentId = contentId;
    initStorage.stringTable = stringTable;
    initStorage.fc = e;
    initStorage.initialStringListIndex = stringListInitialIndex;
    initStorage.iconSourceData = iconSourceData;
    initStorage.secondaryIconSourceData = secondaryIconSourceData;
    initStorage.previewResourceLoadGroup = previewResourceLoadGroup;
    createMessage.initArgs = &initStorage;
    return UiObj_Create(0, sizeof(MenuWidgetContentLists), MenuWidget_HandleContentListsMessage, &createMessage);
}

#include "types.h"

extern void MI_CpuFill8(void *, int, int);
extern void UiObj_Create(int, int, void *, void *);
extern void MenuWidget_HandleContentListsMessage(void);

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3;
    u16 f4;
    u16 pad6;
    u32 stringTable;
    u32 fc;
    u8 f10;
    u8 pad11[3];
    u32 iconSourceData;
    u32 secondaryIconSourceData;
    u32 previewResourceLoadGroup;
} MenuWidgetContentListsInitStorage;

void MenuWidget_CreateContentLists(u8 a, u8 b, u16 c, u32 stringTable, u32 e, u8 f, u32 iconSourceData, u32 secondaryIconSourceData, u32 previewResourceLoadGroup)
{
    struct { u32 x; MenuWidgetContentListsInitStorage *initArgs; u32 y; } createMessage;
    MenuWidgetContentListsInitStorage initStorage;
    MI_CpuFill8(&initStorage, 0, 0x20);
    initStorage.f0 = 0;
    initStorage.f1 = a;
    initStorage.f2 = b;
    initStorage.f4 = c;
    initStorage.stringTable = stringTable;
    initStorage.fc = e;
    initStorage.f10 = f;
    initStorage.iconSourceData = iconSourceData;
    initStorage.secondaryIconSourceData = secondaryIconSourceData;
    initStorage.previewResourceLoadGroup = previewResourceLoadGroup;
    createMessage.initArgs = &initStorage;
    UiObj_Create(0, 0x408, MenuWidget_HandleContentListsMessage, &createMessage);
}

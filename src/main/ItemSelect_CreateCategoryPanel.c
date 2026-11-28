#include "types.h"

typedef struct {
    u8 a;
    u32 categoryTable;
    u32 layoutHandle;
} ItemSelectCategoryPanelCreationArgs;

typedef struct {
    ItemSelectCategoryPanelCreationArgs creationArgs;
    u32 x;
    ItemSelectCategoryPanelCreationArgs *arguments;
    u32 y;
} ItemSelectCategoryPanelCreationStorage;

extern s32 ItemSelect_HandleCategoryPanelMessage();
extern s32 UiObj_Create(s32 objectStorage, s32 byteCount, void *messageHandler, void *initMessage);

s32 ItemSelect_CreateCategoryPanel(u8 a, u32 categoryTable, u32 layoutHandle)
{
    ItemSelectCategoryPanelCreationStorage creationStorage;

    creationStorage.creationArgs.a = a;
    creationStorage.creationArgs.categoryTable = categoryTable;
    creationStorage.creationArgs.layoutHandle = layoutHandle;
    creationStorage.arguments = &creationStorage.creationArgs;
    return UiObj_Create(0, 0x1d4, ItemSelect_HandleCategoryPanelMessage, &creationStorage.x);
}

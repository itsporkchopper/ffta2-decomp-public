#include "types.h"

typedef struct {
    u16 itemId;
    u32 layoutHandle;
} ItemSelectHelpPanelCreationArgs;

typedef struct {
    ItemSelectHelpPanelCreationArgs creationArgs;
    u32 x;
    ItemSelectHelpPanelCreationArgs *arguments;
    u32 y;
} ItemSelectHelpPanelCreationStorage;

extern s32 ItemSelect_HandleHelpPanelEvent();
extern s32 UiObj_Create(s32 objectStorage, s32 byteCount, void *messageHandler, void *initMessage);

s32 ItemSelect_CreateHelpPanel(u16 itemId, u32 layoutHandle)
{
    ItemSelectHelpPanelCreationStorage creationStorage;

    creationStorage.creationArgs.itemId = itemId;
    creationStorage.creationArgs.layoutHandle = layoutHandle;
    creationStorage.arguments = &creationStorage.creationArgs;
    return UiObj_Create(0, 0x88, ItemSelect_HandleHelpPanelEvent, &creationStorage.x);
}

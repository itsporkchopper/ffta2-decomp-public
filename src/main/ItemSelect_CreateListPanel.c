#include "types.h"

typedef struct {
    u8 a;
    u32 contents;
    u32 layoutHandle;
    u32 parentSelector;
    u32 resourceOwner;
} ItemSelectListPanelCreationArgs;

typedef struct {
    ItemSelectListPanelCreationArgs creationArgs;
    u32 x;
    ItemSelectListPanelCreationArgs *arguments;
    u32 y;
} ItemSelectListPanelCreationStorage;

extern s32 ItemSelect_HandleListPanelMessage();
extern s32 UiObj_Create(s32 objectStorage, s32 byteCount, void *messageHandler, void *initMessage);

s32 ItemSelect_CreateListPanel(u8 a, u32 contents, u32 layoutHandle, u32 parentSelector, u32 resourceOwner)
{
    ItemSelectListPanelCreationStorage creationStorage;

    creationStorage.creationArgs.a = a;
    creationStorage.creationArgs.contents = contents;
    creationStorage.creationArgs.layoutHandle = layoutHandle;
    creationStorage.creationArgs.parentSelector = parentSelector;
    creationStorage.creationArgs.resourceOwner = resourceOwner;
    creationStorage.arguments = &creationStorage.creationArgs;
    return UiObj_Create(0, 0x1f0, ItemSelect_HandleListPanelMessage, &creationStorage.x);
}

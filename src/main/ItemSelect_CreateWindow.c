#include "types.h"

typedef struct ItemSelectWindowCreationStorage ItemSelectWindowCreationStorage;
struct ItemSelectWindowCreationStorage {
    u8 tag;
    u32 layoutHandle;
    u32 pad;
    ItemSelectWindowCreationStorage *initArguments;
    u32 initialState;
};

extern void *UiObj_Create(s32 objectStorage, s32 byteCount, void *messageHandler, void *initMessage);
extern void ItemSelect_HandleWindowEvent(void);

void *ItemSelect_CreateWindow(u32 layoutHandle, u32 initialState)
{
    ItemSelectWindowCreationStorage creationStorage;
    creationStorage.initialState = initialState;
    creationStorage.layoutHandle = layoutHandle;
    creationStorage.tag = 2;
    creationStorage.initArguments = &creationStorage;
    return UiObj_Create(0, 0x454, ItemSelect_HandleWindowEvent, &creationStorage.pad);
}

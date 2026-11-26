#include "types.h"

extern void UiObj_Create(u32 a, u32 b, void *c, void *d);
extern s32 MenuWidget_HandleCellOverlayMessage(u8 *a, u32 *b);

void MenuWidget_CreateCellOverlay(u32 layoutResource)
{
    struct { u32 layoutResource; u32 b; u32 *initArgs; u32 d; } createStorage;
    createStorage.layoutResource = layoutResource;
    createStorage.initArgs = &createStorage.layoutResource;
    UiObj_Create(0, 0xb8, MenuWidget_HandleCellOverlayMessage, &createStorage.b);
}

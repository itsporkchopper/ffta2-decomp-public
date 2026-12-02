#include "menu_widget_kinds.h"

extern void *UiObj_Create(u32 objectStorage, u32 size, void *handlerAddress, void *initMessage);
extern s32 MenuWidget_HandleOscillatingCellOverlayMessage(MenuWidgetOscillatingCellOverlay *cellOverlay, u32 *message);

MenuWidgetOscillatingCellOverlay *MenuWidget_CreateOscillatingCellOverlay(u32 layoutResource)
{
    struct { u32 layoutResource; u32 b; u32 *initArgs; u32 d; } createStorage;
    createStorage.layoutResource = layoutResource;
    createStorage.initArgs = &createStorage.layoutResource;
    return UiObj_Create(0, sizeof(MenuWidgetOscillatingCellOverlay), MenuWidget_HandleOscillatingCellOverlayMessage, &createStorage.b);
}

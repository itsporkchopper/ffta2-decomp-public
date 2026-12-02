#include "menu_widget_kinds.h"

extern void MenuWidget_HandleIndexedTextPanelMessage();
extern void *UiObj_Create(u32 objectStorage, u32 size, void *handlerAddress, void *initMessage);

typedef struct { u8 viewId; } MenuWidgetIndexedTextPanelInitArgs;
typedef struct { u32 x; void *initArgs; u32 y; } MenuWidgetIndexedTextPanelCreateMessage;

MenuWidgetIndexedTextPanel *MenuWidget_CreateIndexedTextPanel(u8 viewId)
{
    MenuWidgetIndexedTextPanelInitArgs initArgs;
    MenuWidgetIndexedTextPanelCreateMessage createMessage;
    initArgs.viewId = viewId;
    createMessage.initArgs = &initArgs;
    return UiObj_Create(0, sizeof(MenuWidgetIndexedTextPanel), MenuWidget_HandleIndexedTextPanelMessage, &createMessage);
}

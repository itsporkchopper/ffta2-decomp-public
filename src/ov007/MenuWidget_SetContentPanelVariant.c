#include "menu_widget_kinds.h"

extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void MenuWidget_ApplyImageStyle(UiElement *imageElement, u32 messageImageId);

void MenuWidget_SetContentPanelVariant(MenuWidgetContentPanel *contentPanel, u32 menuKind, u32 contentId)
{
    s32 imageElementVisible = 0;
    UiElement *imageElement;
    if (contentPanel == 0) {
        return;
    }
    contentPanel->menuKind = menuKind;
    contentPanel->contentId = contentId;
    imageElement = UiElement_FindById(&contentPanel->widget.object.elementStorage, 0x51);
    if (menuKind == 7) {
        MenuWidget_ApplyImageStyle(imageElement, contentId);
        imageElementVisible = 1;
    }
    imageElement->visible = imageElementVisible;
    if (imageElementVisible != 0) {
        UiElement *repositionedElement = (UiElement *)UiElement_FindById(&contentPanel->widget.object.elementStorage, 0x2f);
        UiElement *positionSourceElement = (UiElement *)UiElement_FindById(&contentPanel->widget.object.elementStorage, 0x52);
        repositionedElement->x = positionSourceElement->x;
        repositionedElement->y = positionSourceElement->y;
    }
}

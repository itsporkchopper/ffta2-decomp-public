#include "menu_widget_kinds.h"

extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiElement_SetVisibleWithChildren(void *element, u8 visible);

void MenuWidget_SetTextRowChildVisibility(MenuWidgetTextRow *textRow, s32 childVisible)
{
    textRow->flags.childHidden = (childVisible == 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(&textRow->object.elementStorage, 0xb), childVisible != 0);
}

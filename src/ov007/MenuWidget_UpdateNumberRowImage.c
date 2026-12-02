#include "menu_widget_kinds.h"

extern void *UiElement_FindById(void *, int);
extern void UiImage_SetTextureRectIndex(void *, int);

void MenuWidget_UpdateNumberRowImage(MenuWidgetNumberRow *numberRow, u32 imageOffset)
{
    if (numberRow == 0) {
        return;
    }
    if (numberRow->widget.kind != MENU_WIDGET_KIND_NUMBER_ROW) {
        return;
    }
    numberRow->imageOffset = imageOffset;
    UiImage_SetTextureRectIndex(UiElement_FindById(&numberRow->widget.object.elementStorage, 5), (u8)(imageOffset + 0x20));
}

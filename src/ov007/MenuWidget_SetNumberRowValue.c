#include "menu_widget_kinds.h"

extern void *UiElement_FindById(void *, int);
extern void UiNumber_UpdateDigitImages(void *, int, int, int, u32);

void MenuWidget_SetNumberRowValue(MenuWidgetNumberRow *numberRow, u32 value)
{
    if (numberRow == 0) {
        return;
    }
    if (numberRow->widget.kind != MENU_WIDGET_KIND_NUMBER_ROW) {
        return;
    }
    numberRow->value = value;
    UiNumber_UpdateDigitImages(UiElement_FindById(&numberRow->widget.object.elementStorage, 6), 0xc, 1, 0, value);
}

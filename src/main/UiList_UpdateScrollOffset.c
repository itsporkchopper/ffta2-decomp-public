#include "ui_list.h"

s32 UiList_UpdateScrollOffset(UiList *list)
{
    s32 negativeScrollColumn = -list->scrollColumn;
    s32 negativeScrollRow = -list->scrollRow;
    s16 renderX = negativeScrollColumn * list->cellWidth;
    s16 renderY = negativeScrollRow * list->cellHeight;
    s32 changed = 0;
    if (list->renderObject->y != renderY) {
        list->renderObject->y = renderY;
        changed = 1;
    }
    if (list->renderObject->x != renderX) {
        changed = 1;
        list->renderObject->x = renderX;
    }
    return changed;
}

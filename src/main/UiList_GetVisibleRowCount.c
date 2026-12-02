#include "ui_list.h"

u32 UiList_GetVisibleRowCount(UiList *list)
{
    if (list != 0) {
        return list->renderObject->elementStorage.cellRowCount;
    }
    return 0;
}

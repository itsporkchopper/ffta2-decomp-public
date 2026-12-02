#include "ui_list.h"

u32 UiList_GetVisibleColumnCount(UiList *list)
{
    if (list != 0) {
        return list->renderObject->elementStorage.cellColumnCount;
    }
    return 0;
}

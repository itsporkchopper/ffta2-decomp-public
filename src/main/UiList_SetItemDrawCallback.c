#include "ui_list.h"

void UiList_SetItemDrawCallback(UiList *list, UiListDrawCallback drawCallback)
{
    if (list != 0) {
        list->drawCallback = drawCallback;
    }
}

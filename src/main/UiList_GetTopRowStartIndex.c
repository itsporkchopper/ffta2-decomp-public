#include "ui_list.h"

s32 UiList_GetTopRowStartIndex(UiList *list)
{
    return list->columnCount * list->scrollRow;
}

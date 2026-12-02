#include "ui_list.h"

extern s32 _s32_div_f(s32 a, s32 b);

s32 UiList_GetRowsForHeight(UiList *list, s32 height)
{
    s32 cellHeight;
    if (list == 0) {
        return 0;
    }
    cellHeight = list->cellHeight;
    return _s32_div_f(height + cellHeight - 1, cellHeight);
}

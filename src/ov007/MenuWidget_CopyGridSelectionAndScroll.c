#include "menu_widget_grid.h"

extern void MI_CpuCopy8(void *src, void *dst, u32 n);

u32 MenuWidget_CopyGridSelectionAndScroll(MenuWidgetEntryGrid *grid, MenuWidgetGridSelectionAndScroll *selectionAndScrollOut)
{
    if (grid == 0 || selectionAndScrollOut == 0) return 0;
    if (grid->widget.kind != MENU_WIDGET_KIND_ENTRY_GRID) return 0;
    MI_CpuCopy8(&grid->selectionAndScroll, selectionAndScrollOut, sizeof(MenuWidgetGridSelectionAndScroll));
    return 1;
}

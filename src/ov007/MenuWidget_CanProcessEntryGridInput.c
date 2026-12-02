#include "menu_widget_grid.h"

extern u32 MenuWidget_CanProcessGridInput(MenuWidgetEntryGrid *grid);

u32 MenuWidget_CanProcessEntryGridInput(MenuWidgetEntryGrid *grid)
{
    if (grid == 0) return 0;
    if (grid->widget.kind != MENU_WIDGET_KIND_ENTRY_GRID) return 0;
    return MenuWidget_CanProcessGridInput(grid);
}

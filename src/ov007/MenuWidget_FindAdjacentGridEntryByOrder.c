#include "menu_widget_grid.h"
extern s32 MenuWidget_GetEntryGridOrder(u32 entryId);
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_strength_reduction off
u32 MenuWidget_FindAdjacentGridEntryByOrder(MenuWidgetEntryGrid *grid, s32 findPrevious)
{
    s32 bestOrder;
    s32 order;
    u8 * cells;
    s32 currentOrder;
    s32 bestCellIndex;
    s32 i;
    bestCellIndex = 400;

    if (grid == 0) return 0xffff;
    currentOrder = MenuWidget_GetEntryGridOrder(grid->selectedEntryId);
    if (currentOrder == 0xffff) {
        if (findPrevious != 0) currentOrder = 0x200;
        else currentOrder = 0xffff - 0x10000;
    }
    if (findPrevious != 0) bestOrder = 0;
    else bestOrder = 0x200;
    i = 0;
    goto cond;
body:
    cells = (u8 *)grid->cells;
    order = MenuWidget_GetEntryGridOrder(*(u16 *)(cells + i * 4));
    if (order == 0xffff) goto next;
    if (findPrevious != 0) {
        if (order >= currentOrder) goto next;
        if ((u32)order <= (u32)bestOrder) goto next;
    } else {
        if (order <= currentOrder) goto next;
        if ((u32)order >= (u32)bestOrder) goto next;
    }
    bestOrder = order;
    bestCellIndex = i;
next:
    i++;
cond:
    if (i < 400) goto body;
    if (bestCellIndex != 400) { cells = (u8 *)grid->cells; return *(u16 *)(cells + bestCellIndex * 4); }
    cells = (u8 *)grid->cells;
    if (findPrevious != 0) i = grid->lastOrderCellIndex;
    else i = grid->firstOrderCellIndex;
    return *(u16 *)(cells + i * 4);
}

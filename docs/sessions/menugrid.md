# menugrid: ov007 menu entry grid

Owner: agent menugrid, worktree ffta2-decomp-worktrees.noindex/menugrid,
branch agent/menugrid. Task: one shared type for the ov007 menu entry grid
object and its users (44 files held by claude-3 in
build/claude-menugrid-candidates.txt of the main checkout).

Header: include/menu_widget_grid.h. MenuWidgetObject (0x84 prefix bound:
UiObj, kind at +0x7c, lifecycle flags at +0x80, kinds 10-17);
MenuWidgetEntryGrid 0x734 (MenuWidget_CreateEntryGrid.c:13, zero-filled by
UiObj_InitRecord.c:16) with MenuWidgetEntryGridCell[400],
MenuWidgetGridSelectionAndScroll (6), two LineSteppers, 7 named children;
MenuWidgetMaskedIconList 0xa4 (MenuWidget_CreateMaskedIconList.c:25).
include/line_stepper.h: LineStepper 0x16 (LineStepper_Init.c).

State: done. Batches A (21 files), B (14), C (7): 42 files typed, 44/44
functions MATCH. Raw offsets (build/menugrid/count.py, NAME + 0xN and
NAME[0xN]) 150 -> 10; pad members in local views 23 -> 3.

Left on purpose:
- UiList state reads (+0x9e..+0xa8 of the icon list's list) in
  MenuWidget_GetSelectedIconGridCellCenter.c:15 and
  MenuWidget_HandleGridListInput.c:59: no UiList type.
- MenuWidget_ConfigureListRecordGrid.c: a different window (list state at
  +0x1d8), not this object. MenuWidget_IsGridContentChoiceTypeOneAvailable.c
  has no grid access.
- MenuWidget_PopulateEntryGridCell.c:34-36: cell store through
  (u8 *)grid->cells + i * 4 (grid->cells[i] changes codegen); the
  pragma-shaped walks in BuildEntryGrid/FindAdjacentGridEntryByOrder too.
- include/event_script_task.h LINE_STEPPER_SIZE -> sizeof(LineStepper):
  not done; the edit was refused by the tool permission layer.
- Not candidates, could adopt the types: MenuWidget_DrawMaskedIconListItem.c,
  _HandleMaskedIconListMessage.c, _SetMaskedIconListScrollOffset.c, the 7
  child handlers (kind/lifecycle prefix), the LineStepper users.

Tools (build/menugrid/, gitignored): funcs.py, checkfiles.sh, count.py,
showcites.py, repoint.py (remap a header's citations from REV via difflib).

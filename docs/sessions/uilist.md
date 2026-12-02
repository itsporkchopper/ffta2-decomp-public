# uilist: UiList controller type

Owner: agent uilist, worktree ffta2-decomp-worktrees.noindex/uilist, branch
agent/uilist. Task: one shared type for the UiList_Create object and its
users (99 candidates held by claude-3 in build/claude-uilist-candidates.txt,
plus 39 extras in build/claude-uilist-extras.txt, of the main checkout).

Header: include/ui_list.h (includes ui_object.h; a separate header, as for
menu_widget_grid.h and obj_window.h, since ui_object.h is the generic base).
UiList 0xcc (UiList_Create asks UiObj_Create for 0xcc; UiObj_InitRecord
zero-fills it): UiObj base, renderObject, owner, drawCallbackContext,
cellLayout, hitRects, cell size, row/column/item counts, cursor and scroll,
scrollbar fields, key masks, sound ids, hitElementId, text panel ids, the
0xc4 flag word (s32 bitfields; every reader extracts them signed),
drawCallback. UiListCreateInfo 0x1c (UiList_Create.c and UiElementRuntime.c).
ui_element.h childList and menu_widget_grid.h MenuWidgetMaskedIconList.list
are struct UiList *.

State: done. Batches 1 (24 files), 2 (31), 3 (29), 4 (39 extras): 123 files
typed, 209 functions MATCH (build/uilist/last-check.log per batch).
build/uilist/count.py over the 123 files: UiList-shaped local views 74 -> 0;
raw-offset matches 266 -> 61, and the 61 left are window, hit-rect storage
and row-record offsets of other objects, not UiList fields.
drop.txt (15 files) only pass list handles to UiList_* functions.

Left on purpose:
- PartyMenu_UpdateBankedItemRow.c and MenuWidget_GetContentStringColumnBase
  Index.c read the list through casts of a reused local ((UiList *)e,
  (UiList *)p); the variable is shared with another value in the matched code.
- Window fields that hold the list as u8 * / u32 / void * and pass it to
  externs declared with those types keep them; uses cast at the field read.

Open: unk_90, unk_9a, unk_c0[4], flag bits 2-3, 9, 13-31 have no proven
meaning. UiObj_SetHitTestEnabled / UiObj_SetHitRectsEnabled now take a
UiList *; every caller found passes a list (MenuText_ShowModalMessage
forwards its parentWidget).

Tools (build/uilist/, gitignored): conv.py (spec-driven retype: drop views,
rename, raw offsets -> fields), scorefile.sh, checkfiles.sh, funcs.py,
count.py, repoint.py (citation remap from a revision).

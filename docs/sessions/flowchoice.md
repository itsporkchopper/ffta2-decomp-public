# flowchoice: timed-entry flow window and battle menu choice host

Owner: agent flowchoice (worktree ffta2-decomp-worktrees.noindex/flowchoice,
branch agent/flowchoice); candidates in build/claude-flowchoice-candidates.txt.

Headers:
- include/menu_widget_flow.h: MenuWidgetTimedEntryFlowWindow 0xe4 and
  MenuWidgetTimedEntryFlowData 0x67c; the grid content flow's
  MenuWidgetGridContentFlowController 0xa8 and Model 0x688; the ov007
  records both flows embed (packed choice table 0x20, entry group display
  data 0x20, list selection workspace 0x428 / record 0xc, snapshot 0x1e,
  grid content choice list 0x10).
- include/battle_menu_choice.h: BattleMenuChoiceHost 0x7e8,
  BattleMenuChoiceConfiguration 0x14, BattleMenuChoiceResult 0x10,
  BattleMenuAbilityChoiceRow 8.
- include/obj_window.h: ObjListWindowCreateInfo 0x4c, ObjListWindowRowData
  0x510 (Obj_CreateListWindow's inputs).

State: done. Batches 1 (MenuWidgetTimedEntryFlowRuntime.c, 15 functions),
2 (BattleMenuChoiceRuntime.c 28 + BattleMenu_DisableEntry.c 1), 3
(MenuWidgetCompositeListFlowRuntime.c, 16): 60/60 MATCH. Raw offsets
(build/flowchoice/rawcount.py; composite counted as flowModel + 0x..)
67+34+10 -> 0; local-view pad members 13+79+9 -> 0.

Left on purpose (typed form changed codegen; cast at the use instead):
- BattleMenuChoiceRuntime.c root builder: primaryTexts[n + 1] and [n + 2]
  written through (u8 *)rowData->primaryTexts (CSE of n + 1 across a call).
- power-of-ten builder: rows.values store through (u8 *); filtered-unit
  builder: rows.units in Unit_IsTileTraversable through (u8 *).
- BattleMenuAbilityChoiceRow.costOrItemCount is a u8 : 8 bitfield.
Dropped: the 8 ov007 candidates (only call the layout-resource getter) and
BattleMenuChoiceBuilders.c (data table, no function to check).
Adoption candidates, not held: ov007 packed-choice / entry-group /
list-selection helpers; Battle_* and EventScript_* users of the choice
globals; the other Obj_CreateListWindow callers and the Obj_* list readers;
Unit_BuildAbilityRows.c; MenuWidget_BuildGridContentChoiceAvailability.c.

Tools: build/flowchoice/ (checkfiles.sh, rawcount.py, showcites.py, ...).
citecheck --strict --fix can miss one of two cite groups to the same file on
a line; build/menugrid/repoint.py (difflib) handled those.

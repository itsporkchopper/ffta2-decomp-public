# entryrec: saved entry record and world map sub-record views

Owner: agent entryrec, worktree ffta2-decomp-worktrees.noindex/entryrec,
branch agent/entryrec. Task: plan Task 5 follow-ups ranked by
tools/viewcensus.py.

(A) include/entry_state.h (new, self-contained for save_data.h):
MenuWidgetSavedEntryRecord, 0x200 x 4 bytes at main save block +0x2a90
(MenuWidgetSavedEntryStateRuntime.c:80-84): state:4, resultCode:3,
unk_00_7, countdown, stateOrder, and byte 3 as a union of mappingSelector
(states other than 7/8/12) and evaluationSummary (states 7/8/12).

(B) include/world_map_state.h: + WorldMapPoint; WorldMapAreaRect
width/height s16 (read with ldrsh by WorldMap_GetScrollBounds); the
+0x8000 view is gone from Enter/ExitAreaView.

State: phase 2 done. 27 A files (63 functions) and 22 B files (23
functions incl. the HandleMapViewMessage re-check) typed, all MATCH.

viewcensus: gWorldMap 19 files / 58 uses -> 1 / 1 (IsMenuButtonTouched,
a UI object); MenuWidget_GetSavedEntryRecord() 13 / 14 -> 0 / 0.

Waiting: WorldMap_HandleMapViewMessage.c keeps a local WorldMapPointAccess
(cleared for after uielem's UiObj round 3 lands).

Tools (build/entryrec/, gitignored): conv_a.py, conv_a3.py, conv_b.py,
conv_b2.py (rewrite into a directory or --write in place); remap.py
(repoint citations by an exact line diff, REMAP_BASE=ref, overrides file).

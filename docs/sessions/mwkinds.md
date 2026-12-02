# mwkinds: ov007 menu widget kinds

Owner: agent mwkinds, worktree ffta2-decomp-worktrees.noindex/mwkinds, branch
agent/mwkinds. Task: shared, size-proven types for the ov007 menu widget kinds
still read through raw offsets or padded views, and their users (112
candidates in build/claude-mwkinds-candidates.txt plus 41 extras in
build/mwkinds/extras.txt of the main checkout, held by claude-3).

Headers: include/menu_widget_kinds.h (kinds 0-9, 11, 12, 14-17, 0x12, 0x17,
0x18 on MenuWidgetObject; shared records MenuWidgetEntryResultValues 0x1e,
MenuWidgetEntryGroupSummary 0x1c, MenuWidgetCellOverlayMotion 0x34);
include/clan_pub.h (ClanPubWindow 0x2e0, UiObj-based, entries and snapshot).
Every ov007 widget writes its kind at +0x7c (not only 10-17).

State: done. Batches 1 (27 files), 2 (33), 3 (33), 4 (18, clan pub), 5 (41
extras): 152 files, 172/172 functions MATCH (build/mwkinds/last-check.log).
build/mwkinds/count.py over the 152 files, 408e99ee9 -> now: raw offset
expressions 449 -> 53, u8 pad-array members 194 -> 6. The 53 left are mostly
global table indexes and arithmetic constants; one drop
(MenuWidget_SubmitMessageIndexRequest.c).

Left on purpose (typed form changed codegen; cast at the use instead):
- MenuWidget_CopyListSelectionSnapshot.c: workspace records read raw
  (records[i] gives 0x108 vs 0x100 bytes).
- MenuWidget_PopulateItemIconTextList.c, MenuWidget_BuildPreviewUnitLoad
  Descriptors.c, MenuWidget_DrawIndexedMessage(Image)Row.c,
  ClanPub_UpdateEntryEvaluation.c, MenuWidget_HandleListScrollInput.c: byte
  arithmetic on typed fields.

Deferred: grid child pointers (menu_widget_grid.h 0x70c..0x724) and the flow
headers' void * / s32 host fields could take the kind types; flow.h's
clanPubSnapshot bytes could become ClanPubSnapshot (include order).
Adoption candidates (32 files): build/mwkinds/adoption.txt.

Tools (build/mwkinds/, gitignored): checkfiles.sh (asserts the branch),
count.py, barepoint.py (remaps bare ':N' references that citecheck does not
see, from a revision via difflib; review its '~' lines by hand).

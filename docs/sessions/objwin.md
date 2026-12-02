# objwin: Obj window kinds

Owner: agent objwin, worktree ffta2-decomp-worktrees.noindex/objwin,
branch agent/objwin. Task: finish include/obj_window.h (started by uielem)
and type the gObjManager window sources with it.

Header: ObjWindow base 0x274 (new names: screenOverlayAlpha 0x197,
hitRectStorage 0x19c, glyphPaletteOffset 0x26c, title rowIndex +0x58,
bits textCentered/screenOverlayEnabled/linearGlyphUpload; 0x198 stays
unk_198). No base byte means different things in different kinds, so no
union. Kind records, sizes from the creators' allocations: ObjMessageWindow
0x368, ObjFramedWindow 0x390, ObjListWindow 0x908, ObjTileText 0x3a0; shared
ObjWindowTextState 0xe0 (ObjTextWindow = base + text state for kinds 0/1);
ObjWindowList 0x64 with ObjChoiceIndicatorDrawInfo 0x54.

State: done. 103 of the 123 held files edited (the other 20 were typed by
uielem or hold no window view); all 130 functions in the 123 files MATCH
(build/objwin/last-check.log). viewcensus:
Obj_FindById() 13 files / 15 uses -> 1 / 1 (MenuGraphicsUnitStripDisplay
Runtime.c, not held); local gObjManager views 38 files -> 0.

Left on purpose:
- Obj_InitializeTileTextTransferLayout.c:38-39: the tilemapTransferOffsets[k]
  loop stays as byte offsets (the array form changes register allocation).
- Obj_BuildAndUploadTileTextGraphics.c: TileTextEncodedLinePrefixView at
  +0x274 stays (an ObjTileText pointer there changes codegen).
- Obj_DrawWindowFrame.c:84-85: title quads drawn from (u8 *)window + 0x1b4 /
  0x210 (no shared quad record type yet).
- Not window records, still local: framed-window creation parameters (0x24,
  9 files), text object parameters (0x160), texture resource prefixes.
- Skipped by assignment: Obj_BuildWindowTextPage.c, Obj_RunSceneMenuChoiceList.c.

Tools (build/objwin/, gitignored): layouts.py (clang -fdump-record-layouts,
MSVC target so bitfields fill whole units like mwcc), conv.py (view -> header
type by offset), mgr.py (gObjManager views), checkfiles.sh (MATCH all
functions of given files).

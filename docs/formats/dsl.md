# DSL: UI layout files

How the game stores its menu layouts (`menu/dsl_bin/<lang>/<name>_dsl.bin`)
and how the matched code turns one layout into the element records a UI
object draws every frame. The runtime structs are in `include/ui_element.h`;
this page is the file view, with the reader of every field.

Tool: `tools/ffta2dsl.py` (`list`, `dump`, `check`, `png`). PNG previews
go under `build/`, never to git. Statistics come from
`python3 tools/ffta2dsl.py check baserom.nds` on the USA ROM.

## Loading

| step | evidence |
|---|---|
| path `menu/dsl_bin/%s/%s_dsl.bin`, language code then the name | UiDsl_SubmitLoadDescriptor.c:12, UiDslArchivePathFormat.c:1-2 |
| read whole into a load request; request kind 2, or 4 when any of the descriptor's three texture selectors is nonzero | UiDsl_SubmitLoadDescriptor.c:13-22 |
| on completion byte 3 is overwritten; kind 4 also preloads every texture the file names (below) | UiResourceLoadRequestRuntime.c:142-147 |
| `UiLayout_Load(name, mode)` = a request with no selectors | UiLayout_Load.c:3-5, UiDsl_RequestLoad.c:5-12 |
| the shop: `shop_menu` with mode 2 and selector 3 (so its textures preload), plus `help` | ItemMenu_LoadListResources.c:30-36, ItemMenuAndSelectResourceKeys.c:8-13 |

The loaded buffer is the "layout resource" that callers keep (for the
shop, CTRL+4 in docs/native/views/shop.md) and pass to
`UiElements_BuildFromLayout(storage, resource, layoutId, parent)`
(UiElementRuntime.c:227).

## File

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 2 | "DS": not read | |
| 2 | 1 | "L" in the file; set to 0x80 when the texture preload ran, and tested before freeing those textures | UiResource_QueueTexturePreloads.c:53, UiResource_FreeLoadedData.c:16 |
| 3 | 1 | 0 in the file; overwritten with the completion target at load | UiResource_SetDataByteThree.c:3, UiResourceLoadRequestRuntime.c:144 |
| 4 | 2 | layout count N | UiResource_FindLayoutById.c:21, UiResource_GetTextureNameCount.c:6 |
| 6 + 4i | 2 | layout i: offset from the file start | UiResource_FindLayoutById.c:13, :17 |
| 8 + 4i | 2 | layout i: layout id; a linear search returns the first match | UiResource_FindLayoutById.c:14-18 |
| 6 + 4N | 2 | texture-name table offset; 0 = no names | UiResource_GetTextureNameCount.c:6-11, UiResource_GetTextureNameEntry.c:12-17 |

Nothing reads bytes 0-1, so "DSL\0" is not a checked magic; `ffta2dsl.py`
uses it only to find the files.

Texture-name table, at its offset:

| part | layout | evidence |
|---|---|---|
| count | u8 | UiResource_GetTextureNameCount.c:12 |
| entry | u8 length (name + NUL), then the name, NUL-terminated; entry k is found by skipping k entries | UiResource_GetTextureNameEntry.c:18-27 |
| use | image texture id k -> `UiTexture_FindByName(entry k + 1)`; id 0xff = no texture; id 0xf returns no entry | UiResource_ResolveTexture.c:5-8, UiResource_GetTextureNameEntry.c:9-11 |
| preload | each name is loaded as a UI texture (`UiTexture_GetOrLoad`) when it is not resident and fits the heap | UiResource_QueueTexturePreloads.c:24-63 |

A name is a UI texture: `menu/dst_bin/<lang>/<name>_dst.bin` for the 20
localized names, else `menu/dst_bin/<name>_dst.bin` (sprites.md "UI
textures by name"). In shop_menu the names are win_sys_1, shop_win,
com_signal, shop_menu, s_win_sys_2, com_figure, win_misk; shop_menu and
com_signal are localized.

## Layout

Layout header (include/ui_element.h:92-101):

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 1 | element count | UiElementRuntime.c:246 |
| 1 | 1 | stored << 15 in the element storage (+0x14); no reader of that word was found. Equals the layout's table index in all 592 layouts | UiElementRuntime.c:267 |
| 2 | 2 | not read; equals the layout id in all 592 layouts | |
| 4 | 2 | origin x (s16): subtracted from every element x | UiElementRuntime.c:281, UiElement_GetLayoutRelativeX.c:5 |
| 6 | 2 | origin y (s16) | UiElementRuntime.c:282 |
| 8 | 2 | width: the object's rect; for a list cell layout, the cell width | ItemMenu_HandleCategoryPanelEvent.c:61, UiElementRuntime.c:150 |
| 10 | 2 | height; cell height | ItemMenu_HandleCategoryPanelEvent.c:61, UiElementRuntime.c:151 |
| 12 | .. | element descriptors, packed: each kind has its own size | UiLayout_GetElementData.c:5, UiElementRuntime.c:248-256 |

Callers place the object at the layout origin
(`UiObj_SetRect(obj, originX, originY, width, height)`, e.g.
ItemMenu_HandleCategoryPanelEvent.c:59-61) and each element at x - origin x
inside it, so a descriptor's x, y are screen pixels while the object sits
at its origin. Slide-in transitions (`UiObj_ConfigureTransitions`,
ItemMenu_HandleCategoryPanelEvent.c:83-84) come from code tables, not the
file.

### Element descriptor: the 16 bytes every kind starts with

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 2 | element id: code finds elements by id | UiElement_FindById.c:9-12 |
| 2 | 2 | parent id: a kind-1 element counts the following elements whose parent is its id; 0xffff none | UiElement_GetAssociatedRecordSpan.c:14, :23 |
| 4 | 1 | element index (its position; 10140 of 10140 agree) | UiElement_SetVisibleWithChildren.c:10, UiElement_GetFollowingElement.c:5 |
| 5 | 1 | kind: 1 group/number (0x14 bytes), 2 image (0x18), 3 text (0x10), 4 list (0x18); other kinds have size 0 | UiElementRuntime.c:184-198, :279, :294-308 |
| 6 | 1 | flags: bit 0 initial visible (also restored per list cell); bit 1 text glyph pass; bits 2-3 text alignment (1 right, 2 centre); bit 4 number zero padding; bit 5 list scrollbar | UiElementRuntime.c:280, :290-292, UiElements_RestoreEnabledFlags.c:13, UiList_DrawItems.c:67, UiText_DrawElement.c:30-36, UiNumber_SetValue.c:15-18, UiElementRuntime.c:165 |
| 7 | 1 | not read; 0, except 16 in 20 images of World_gra layout 0 | |
| 8 | 2 | x (s16) | UiElementRuntime.c:281 |
| 10 | 2 | y (s16) | UiElementRuntime.c:282 |
| 12 | 2 | width (s16; read unsigned for draw and clip) | UiElementRuntime.c:283, :425 |
| 14 | 2 | height | UiElementRuntime.c:284, :426 |

Every element in the ROM has flag bit 0 set (`check`: flags 0x21 x10026,
others below), so which variants show (selected tab, highlight, marks) is
decided by code each frame. Bit 5 is set on every kind; it is read only for
lists (`unk`, not established, elsewhere).

### Kind 1: group and number (0x14)

| offset | size | field | evidence |
|---|---|---|---|
| 16 | 1 | associated count: how many following elements name this one as parent; nested groups are skipped whole. The span is the number of records covered | UiElement_InitCallbackData.c:7, UiElement_GetAssociatedRecordSpan.c:13-33, UiElementRuntime.c:317-324 |
| 17 | 1 | number mode: 1 = the following images are digits | UiNumber_SetValue.c:10 |
| 18 | 2 | digit rect base: digit d of the value uses texture rect base + d | UiNumber_SetValue.c:20, UiElementRuntime.c:66 |

`UiElement_SetVisibleWithChildren` sets the group and its whole span
(UiElement_SetVisibleWithChildren.c:8-17). A number shows `count` digits
(UiNumber_SetValue.c:20), right-aligned with leading blanks hidden, or zero
padded with flag bit 4, clamped to 10^count - 1
(UiElementRuntime.c:42-73). The digit images' own rect indices in the file
are placeholders. A group can carry a code-set draw callback, cleared at
build (UiElement_InitCallbackData.c:8, UiElementRuntime.c:450-451). The game's
span loop has no bound; `check` recomputes all 1684 spans and every one
stays inside its layout.

### Kind 2: image (0x18)

| offset | size | field | evidence |
|---|---|---|---|
| 16 | 1 | colour index 1 (`menu/dst_bin/menu_color.bin`, u16 RGB555 each) | UiImage_InitFromDescriptor.c:40, UiImage_DrawQuad.c:142, UiColor_Get.c:5-6 |
| 17 | 1 | colour index 2 | UiImage_DrawQuad.c:150-157 |
| 18 | 1 | palette + 1; 0 = use byte 23 | UiImage_InitFromDescriptor.c:28-34 |
| 19 | 1 | draw flags: bit 0 mirror U, bit 1 mirror V (each cleared when the rect is 1 pixel wide/high); bits 2-3 corner-colour mode; bits 4-5 wave mode | UiImage_InitFromDescriptor.c:38-55, UiImage_DrawQuad.c:87-105 |
| 20 | 1 | texture id: index into the name table; 0xff none | UiImage_InitFromDescriptor.c:24, UiResource_ResolveTexture.c:5 |
| 21 | 1 | rect index into the UI texture's rectangles, clamped to the last | UiImage_InitFromDescriptor.c:25, UiTexture_GetRect.c:9-17 |
| 22 | 1 | opacity weight (0x1f in all 7680) | UiImage_InitFromDescriptor.c:26, UiElementRuntime.c:434 |
| 23 | 1 | default palette | UiImage_InitFromDescriptor.c:30 |

Drawing (UiImage_DrawQuad.c:65-178): one quad of the element's width x
height at its x, y; the texture rect's (x, y, w, h) map to its corners, so
the rect is stretched (frames are 9-slices of 1-4 pixel rects). Mirroring
swaps the U (V) ends, less half a texel (:87-105). The palette is palette
index x the bank size of the texture's format (8, 0x20, 0x200, 0x40, 0x10
bytes for GX formats 2, 3, 4, 1, 6; UiImage_GetPaletteAddress.c:13-16,
UiTextureCacheStorage.c:277-289). Colour 0 is transparent
(UiImage_DrawQuad.c:110-117). Vertex colours modulate the texels: mode 0
all corners colour 1; mode 1 top colour 1, bottom colour 2; mode 2 left
colour 1, right colour 2 (:142-159); colour 0 is white (0x7fff), so most
images draw unmodulated. Texture 0xff gives an untextured quad in those
colours (:123-133). An opacity weight below 0x1f, or a GX format 1/6
texture, puts the image on polygon id 0x1c (UiImage_InitFromDescriptor.c:59-64).

Wave mode (the only animation in the file): the image's draw mode is
draw-flag bits 4-5 (UiImage_InitFromDescriptor.c:38), and a nonzero mode
turns on the storage's offset updates (:41-42). Modes 1-3 then move the
image's x by a sine offset each update, negated for mode 1, in three phases
whose lengths are the bytes at `gUiDigitFormatsAndImagePhaseLimits` + 9
(UiElementRuntime.c:497-531). Code can also cut an
image's width to a percentage (UiElementRuntime.c:77-86) and rebind its
texture, rect or palette (e.g. ItemMenu_HandleQuantitySelectorEvent.c:55-58).

### Kind 3: text (0x10)

The 16 common bytes only. The file holds no message id, font, colour or
string: code sets them (`UiText_SetMessage`, e.g.
ItemMenu_HandleCategoryPanelEvent.c:118, ItemMenu_DrawItemRow.c:85;
colour 0x7fff and palette 0 at build, UiText_InitElementData.c:19-20).
Text is drawn at x, y; alignment uses the width (UiText_DrawElement.c:22-36).

### Kind 4: list (0x18)

| offset | size | field | evidence |
|---|---|---|---|
| 16 | 1 | cell layout id (in the same file) | UiElementRuntime.c:143, :176 |
| 17 | 1 | rows | UiElementRuntime.c:155, :163, :173 |
| 18 | 1 | columns | UiElementRuntime.c:154, :164, :174 |
| 19 | 1 | scrollbar track colour index | UiElementRuntime.c:166 |
| 20 | 1 | scrollbar thumb colour index | UiElementRuntime.c:167 |
| 21 | 3 | not read; fb 12 00 (104 lists) or fa 12 00 (16) | |

The list widget's rect comes from the cell layout, not from the element's
x, y: (cell origin - owner origin, cell width x columns, cell height x
rows) (UiElementRuntime.c:150-160). The cell layout is built into a second
storage and drawn once per visible cell, offset (cell width x column, cell
height x row) (UiList_DrawItems.c:59-79). Elements of a cell layout name
the list element's id (in the other layout) as parent: 348 parent ids in
the ROM point outside their layout, all of them to an owning list.

### Draw order, visibility, hit rects

Elements draw in array order; each drawn element steps the depth by 100
(UiElementRuntime.c:420-468), so later elements are on top. An element
whose rect lies off the 256x192 screen is skipped (:427-432). The file has
no hit-rect records: touch rects are built by code from element rects
(ItemMenu_HandleCategoryPanelEvent.c:135-143,
ItemMenu_HandleQuantitySelectorEvent.c:59-106) or by the list widget
(ItemMenu_HandleItemListEvent.c:99).

## Files in the ROM

`check`: 22 names x 4 languages = 88 files, the 88 pc.bin files that begin
with "DSL\0". Header, table, layouts (in table order) and name table tile
each file exactly, then 1-3 zero bytes to a 4-byte boundary; 592 layouts,
1684 group, 7680 image, 656 text, 120 list elements, no kind 0. Every
texture name resolves to a UI texture in its language, every rect index is
in range, every palette fits its texture. Names come from code tokens; the
loaders pass literals (ov003/WorldMap_Init.c:158-159, ov004/AuctionBidderRuntime.c:713-722)
and descriptor values (UiWindowResourceLoadRuntime.c:677). "DELGANTUA"
resolves to the same four files as "World_gra" (a pc.idx hash collision,
archive.md); the tool keeps World_gra. Languages differ: shop_menu's four
files differ, and so do the localized textures' rects, so the rects below
are USA ones.

## shop_menu: the layouts the shop uses

Elements are `id` (array index). Rects are shop_menu (US) texture
rectangles, (x, y, w, h). Reproduce with
`python3 tools/ffta2dsl.py dump baserom.nds shop_menu 0x3` and
`png baserom.nds shop_menu 3 build/dsl/s3.png --hide 0x18,0x10`.

### Layout 2: category tab bar (ItemMenu_HandleCategoryPanelEvent.c:59)

Origin 0,2, size 256x24.

| element | what | art |
|---|---|---|
| 0x01-0x03 (1-3) | bar: top edge, fill, bottom edge, x -1, y 4/6/19, 260 wide | shop_win rects 1, 4, 7 |
| 0x08 (8), 0x09 (9) | L / R arrows at (2,5) and (235,5), 19x16; 9 mirrored; wave modes 1 and 2; shown when > 1 tab enabled (:150-156) | com_signal rect 0 (0,37,19x16) |
| 0x0f/0x10 ... 0x24/0x25 (12-34) | in group 0x0d (10), one group 0x0e + 3c per tab; tab c: selected variant id 0xf+3c (16x24, y 2, rect 20+c), other variant id 0x10+3c (16x16, y 5, rect 28+c); palette 2 (:62-77) | see below |
| 0x26 (35) | category name text at (25,5), 128x16; message 0x4656 + c (:118) | text |
| 0x04-0x07 (4-7) | group at y -23 (off screen), com_signal rect 0 in colour 2; no reader found, role not established | |

Tab slot x (selected and other share it): 115, 129, 142, 157, 173, 188,
203, 217. Each refresh walks c = 7..0 and gives the n-th enabled tab
(counting from 7) the x of slot 7 - n, so enabled tabs pack to the right
(:104-125). Rects: selected 20 (48,48), 21 (101,0), 22 (21,0), 23 (5,0),
24 (53,0), 25 (0,48), 26 (85,0), 27 (69,0), all 16x24; other 28 (64,160),
29 (16,160), 30 (0,160), 31 (48,160), 32 (32,160), 33 (80,176), 34
(16,176), 35 (64,176), all 16x16. Hit rects: one per enabled tab, the
selected variant's rect after packing, flag 4, built once (:135-143).

### Layout 3: list window (ItemMenu_HandleItemListEvent.c:90)

Origin 0,0.

| element | what | art |
|---|---|---|
| 0x01-0x09 (1-9) | frame 9-slice, outer (3,22)-(253,114): corners (3,22), (243,22) mirror U, (3,104) mirror V, (243,104) both; top/bottom edges x 13, 230 wide; side edges y 32, 72 high; fill (13,33) 230x72 | s_win_sys_2 rects 0 (0,28,10x10), 1 (10,28,4x10), 3 (0,48,10x4), 4 (10,38,4x4) |
| 0x3e (10) | header bar (6,25) 244x10, untextured, colour 39 (0x0c69) | menu_color.bin |
| 0x3b (15) | "ITEM" at (16,23) | rect 42 (88,72,40x16) |
| 0x38 (12) | "PRICE" at (146,23) | rect 1 (40,128,40x16) |
| 0x39 (13) | "EQUIPPED" at (174,23) | rect 2 (72,96,48x16) |
| 0x3a (14) | "HELD" at (216,23) | rect 3 (0,128,40x16) |
| 0x3f (16) | list: cell layout 0x17, 4 rows x 1, list rect (0,37) 247x68, scrollbar colours 46 / 19 (:93) | |

Headers 12-15 are group 0x37 and use palette 4; no code touches them (the
shop.md checks), so they always show. Labels identified from the rendered
texture.

Row cell, layout 0x17 (origin 0,37, cell 247x17; row r adds 17r to y):

| element | what | art |
|---|---|---|
| 0x00 group (0-3) | selected-row highlight (8,39)-(236,55), shown for the cursor row only (ItemMenu_DrawItemRow.c:80-84) | rects 45 (117,0,6x16) ends, 46 (123,0,2x16) fill |
| 0x13 (19) | item name text (29,38) 104x16 | text |
| 0x15 (44) | icon (13,37) 16x16; no texture in the file, code uploads the item icon (:117-123) | |
| 0x16 -> 0x17 (20-21) | limited-stock mark (13,38) (:124-132) | rect 37 (32,176,16x16), palette 6 |
| 0x2d (45) | equipment-row indicator (6,38) (:133-137) | rect 80 (120,96,8x14), palette 6 |
| 0x0a (10-15) | price, 5 digits at x 136-164, y 42 | com_figure rects 24 + d |
| 0x07 (7-9) | equipped count, 2 digits at x 187, 194 | com_figure rects 24 + d |
| 0x04 (4-6) | held count, 2 digits at x 219, 226 | com_figure rects 24 + d |
| 0x18 group (22-42) | another mode's quantity popup; hidden in every row (ItemMenu_DrawItemRow.c:110) | |
| 0x10 group (16-18) | hidden at build (ItemMenu_HandleItemListEvent.c:116-117) | win_misk |

### Layout 5: help box (ItemMenu_HandleHelpPanelEvent.c:47)

Origin 0,99. Frame 9-slice (3,115)-(253,182) from shop_win rects 0-8
(2x2 corners, 1-2 pixel edges, fill 4), elements 1-9. Text: 0x0a (9,133)
line 1, 0x0b (9,146) line 2, 0x0c (6,118) type line, 0x0d (9,159) line 3
(ItemMenu_UpdateItemHelp.c:28-31, ItemMenu_FormatItemHelp.c:42-45).

### Layout 0x19: quantity editor (ItemMenu_HandleQuantitySelectorEvent.c:49)

Origin 122,69.

| element | what | art |
|---|---|---|
| 0x01-0x03 (1-3) | panel (-7,64)-(262,112): left cap, fill 260 wide, right cap mirrored | rects 50 (0,0,4x48), 51 (4,0,1x48), palette 4 |
| 0x25 (8) | row band (1,76) 242x18 | rect 43 (1x1) |
| 0x1e (6) | "ITEM" (13,64) | rect 42, palette 5 |
| 0x1f (7) | "PRICE" (126,64) | rect 1, palette 5 |
| 0x04 (4) | "TOTAL" (208,64) | rect 41 (0,112,40x16), palette 5 |
| 0x05 (5) | "QTY." (273,67), off screen, so skipped by the clip | rect 40 (40,112,40x16) |
| 0x23, 0x24 (9, 10) | dark boxes behind quantity (157,79) 17x12 and total (180,79) 58x12 | rect 4 (1x1), palette 4 |
| 0x06 group (11-13) | "x" (150,82) and "=" (174,81) | rects 7 (58,192,6x8), 8 (52,192,6x8) |
| 0x14 (25-30) | unit price, 5 small digits x 115-143 (:130) | com_figure rects 24 + d |
| 0x09 (14-16) | quantity, 2 large digits x 158, 165 (:131) | com_figure rects 0 + d |
| 0x0c (17-24) | total, 7 large digits x 181-229 (:132) | com_figure rects 0 + d |
| 0x1c, 0x1d (31, 32) | up / down arrows (157,65) and (157,89, mirrored V) | rect 49 (80,144,16x16), palette 0 |
| 0x20 (33) | item name text (20,77) (:54) | text |
| 0x21 -> 0x22 (34-35) | icon (4,76): texture `item_icons`, rect = visible row (:55-58) | |

Hit rects (flag 8, :59-106): 0 = x from element 0x0d to the end of 0x13,
y and height of 0x0d: (181,80)-(237,90); 1 = element 0x1c (157,65)-(173,81);
2 = element 0x1d (157,89)-(173,105). Coordinates are the panel's origin
plus the element offset, i.e. the descriptor values while the panel sits at
its origin.

## Not established

- Layout header byte 1 (written to storage +0x14, no reader found) and bytes
  2-3; element byte 7; list bytes 21-23; flag bit 5 outside lists.
- Whether `UiObj_ConfigureTransitions` or a parent object offsets these
  panels at rest (the positions above assume the object at its origin).
- Layout 2 group 0x04 at y -23 and layout 0x17 group 0x18: what shows them.
- The `com_signal` and `shop_menu` rects in de/fr differ from the US ones;
  their layouts were not compared element by element.

# uielem: shared UI element type

Owner: agent uielem, worktree ffta2-decomp-worktrees.noindex/uielem,
branch agent/uielem. Task: plan Task 5, include/ui_element.h.

Header: include/ui_element.h: UiLayoutHeader (0xc), UiElementDescriptor
(0x10) and kind 1/2/4 descriptor tails (0x14/0x18/0x18), UiElement (0x14
common header), UiCallbackElement (0x20), UiImageElement (0x24),
UiTextElement (0x28), UiChildListElement (0x18), UiElementStorage (0x20
bound), flagsWord masks. Sizes from UiElement_GetDescriptorSize and
GetRuntimeSize (src/main/UiElementRuntime.c:225-255). No element pool:
elements are packed in one heap block per storage (:288-317).

State: phase 2 done, all batches handed off (1 module, 2 src/main,
3 ov003-ov006, 4 ov007, 5 ov004/ov006 rest and ov008-ov013).
334 functions in touched sources MATCH (build/uielem/all-funcs.txt,
all-check.log). viewcensus: UiElement_FindById() 22 files / 39 uses ->
1 / 2; UiElement_GetFollowingElement() 2 / 5 -> 0.

Left untyped on purpose:
- ov008/ItemMenuAbilityPreviewRuntime.c:436-440: `d` holds a display
  row and two elements (one variable, one register); the cast stays.
- ov007/MenuWidget_AdjustListViewport.c: `r` is a resource, then a layout.
- main/UiElement_ApplyStoredImageListAttributes.c: a UiObj view.
- Pass-through callers (void * results, no offsets): nothing to type.

Tools (build/uielem/, gitignored): scan.py and gen_candidates.py
(candidates.txt), conv.py (rewrites), auto.py (simple, layout, child-list
views), remap.py (repoint doc citations by exact line diff; citecheck
misses bare ":N" continuations and --fix mispaired similar lines).

Round 2 (UiObj, include/ui_object.h) landed. Round 3 done, handed off:
(1) local layout-header views -> UiLayoutHeader (21 files); (2) raw UiObj
base offsets -> UiObj fields (117 files of the D lists, build/uielem/
raw_obj.py + fixparam.py); (3) include/obj_window.h: ObjWindow base 0x274
(Obj_InitBaseState fill), frame pieces, titles, list, gObjManager; 37 Obj
files typed. 268 round-3 functions MATCH (build/uielem/r3-all-check.log).
Left: Obj_CreateFramedWindow.c, Obj_CreateListWindow.c (own frame/title
views), 9 Obj views with kind data inside the base range (hitRectStorage
etc.), 4 D files without matching patterns.

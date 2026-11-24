# Map and heap scoped naming pass 01

Read-only proposal against exact coordinator baseline `72a9f374`, after Script09 names. Gate15 passed the original SHA-1; main and naming remain exactly `72a9f374` without an integration delta. Thirty active registered C owners change, with **223 declaration bindings and 1,055 identifier-token edits**. There are zero no-ops. No production edits, Git mutations, compiler code generation or builds occurred. Only build research artifacts and proposed copies were written; Clang syntax/AST/layout inspection was read-only.

## Evidence and exclusion audit

Exoskeleton investigation checked actual constructors, role-specific consumers, region/list models, original ARM instructions, native argument formats and the live registry before choosing names. Complete discovery proof is in `script_extra_09_evidence.md`, `_validation.json`, `_callers.json` and `_disasm.txt`, with exact original source snapshots under `_sources`. `map_locals_01_evidence_hashes.json` records hashes of those references and supporting current definitions. Every selected base file independently equals its hashed original Script09 snapshot after current **registered namespace substitutions only**; no prior scoped change needs to be guessed or replayed for these owners.

All fourteen previous scoped maps were normalized through the current registry: zero overlaps. Each selected path has exactly one complete registered C entry with a checked range; no assembly-selected stale C draft is included. Script11 investigator supplied the final candidate range list and confirmed no Script09 owner overlap. The supplemental validator checks the actual Script11 function output queue, not just the message.

`map_locals_01_rom_proof.json` records independent checks against the same ARM9 SHA256 as Script09: `35c0a8507eb0ec8fc8b0b91796fe5ace0f49fc6a743d8d355060ad0138434330`. Four native format strings, the two real QSort callback pointer words, all four accepted globals' literal-pointer references, all24 signed bob offsets and the complete16-byte sword texture key match raw ROM. BSS values or unknown storage bytes are not inferred from that image. Original disassembly for heap coalescing, filtered list creation and the cursor initializer was read directly, including the hidden mode-setter r0 value.

## Texture/palette allocation and mixed views

Actual GraphicsHeap_Init allocates separate0x14-byte descriptors at shared state words0/1. Their base/size are installed before a free region is appended. Known modes use texture base0x2e000/size0x12000 and palette base0/size0x800. Actual frame/icon loaders allocate from the corresponding heap and pass those offsets to texture/palette upload destinations; teardown returns them through the matching free operations. They are byte addresses/sizes, not CPU heap pointers or invented gameplay categories.

The descriptor begins baseAddress+0,sizeBytes+4,freeRegions+8,allocatedRegions+0xc. A bookkeeping region instead has startAddress+8 and sizeBytes+0xc, with list links before them. **The alloc/free drafts reuse one N type for both views.** In those owners N.f8/fc are deliberately unchanged: renaming either field as a list pointer would mislabel its region address/size uses, and naming it as address/size would mislabel descriptor list accesses. Only R's unambiguous region fields receive startAddress/sizeBytes, while parameters/locals become sizeBytes, heap, freeRegion, allocatedRegion and address. No casts, pointer-shaped address parameters, placeholder extern signatures or declaration types are repaired.

The anonymous shared-state field bindings a/b become textureHeap/paletteHeap where those exact pointer fields occur. This is scoped partial-view naming, not a whole-object/global extent claim. The mixed shared data symbol remains anonymous; its unrelated third word is not classified. In texture alloc's bare-pointer declaration, no new struct or member is introduced.

First-fit allocation calls Heap_FindFreeRegion, whose actual predicate is sizeBytes<=region.size. Exact-fit allocation calls Heap_FindExactFreeRegion, whose predicate is strict equality. Both create an allocated bookkeeping record, consume the free region's prefix, append allocation, advance/reduce free region and free the exhausted node. Return-1 and the original unsigned wrapping stay unchanged. Palette allocation's extra anonymous tracking notification remains intact and unclassified.

Free looks up **exact start-address equality** through actual Heap_FindRegionByAddress(address,head), creates a new free bookkeeping region, inserts/coalesces it and releases the old allocation record. The declared N* address argument and pointer/word view mismatches remain exactly as written. Missing allocation returns0, successful free returns1. FreeAll's N is descriptor-only, so its base/size/free/allocated fields can safely be named there; it releases both bookkeeping lists and rebuilds one full-base/full-size region without clearing VRAM or freeing the descriptor.

Heap_FindExactFreeRegion's N is region-only and L is descriptor-only, permitting size/address/free-list field names. Its first exact-size match is neither best-fit nor an alignment decision. Heap_InsertFreeRegion takes region, freeList and entryPool. It first seeks equality with a predecessor end, extends that neighbor, frees the incoming node and optionally combines the immediately adjacent successor. Otherwise it seeks a successor start equal to the incoming end and extends backward; absent either it appends. The local `neighbor` deliberately covers both predecessor/successor scan roles. Exact unsigned additions, search order, retained node choice and pool side effects match ARM0208632c..458; no generic interval-overlap rewrite or sorting is introduced. The shared pool allocates0x14 bytes, but local16-byte region views keep their unproved residual word and all original layout.

## Filtered unit-list ownership and output semantics

The collector walks actual active actors at battle+0xc358; UnitActor_GetUnit reads each unit key at actor+0xc. `filterMask` names only the controlling bitmask, with all numeric Unit_GetProperty/Unit_TestFlag predicates and constants unchanged. No status, team, visibility, eligibility or category interpretation is assigned to those opaque bits. Unit keys retain their existing void*/s32/u32 representations. A null unitListOut counts using the same predicates; a nonnull output receives accepted keys.

CreateFilteredUnitList decodes the actual `%d` mask, obtains a count with null output, stores VM result+0x208 and context unitCount u16+0x114, allocates/clears count*4 bytes into units+0x124 and populates using the same mask. listBytes names the actual shift-left-two allocation size. Repeated invocation, zero-size behavior and call signatures are preserved. DestroyUnitList frees/clears the pointer without resetting stored count. GetUnitFromList decodes `index`, returns0 when index>=count, otherwise reads units[index]; the missing negative guard is unchanged. These are native protocol results, not a newly validated collection API.

MeanProjectedPosition uses actual UnitActor_GetRenderPositionByUnit, whose halfword output comes from actor projected positions+0x3c/+0x3e/+0x40. It accumulates signed X/Y and divides by count. The outputs meanXOut/meanYOut therefore represent arithmetic means of projected coordinates, not bounds centers or map-view-relative points. The existing sx/sy locals first hold sums and then means; they remain unchanged rather than forcing one lifetime-wide quantity name. rx/ry are unused and remain untouched; Pt[2] remains the original partial output view. There is no count0 guard. The camera native uses this mean, subtracts128/120 and forwards stepCount to the existing three/four-point move for curveMode0/1. Other numeric modes keep their original no-move path.

## Comparator semantics and unchanged mutations

The quadrant helper computes relative dx/dy around the actual sort-center halfwords; these already meaningful delta names remain. It preserves exact boundaries:0 for dy<=0,dx<=0;1 for dy<=0,dx>0;2 for dy>0,dx>0;3 otherwise. CompareUnitsAroundCenter obtains left/right projected positions, compares quadrants and then applies XY ascending order for quadrants0/1 or descending for2/3. Names describe that piecewise lexicographic comparator; no polar-angle, distance or conventional clockwise sort is claimed.

CompareUnitPresence puts zero after nonzero, treating any two nonzero values as equivalent. Both comparator pointer words were independently matched to their real QSort callers in ROM. The anonymous producer's mode1 list replacement, its property-based zeroing and original first-zero `n=i+1` behavior remain unchanged and outside this patch. No sort mutation, truncation or list capacity is corrected or guessed.

The Y center is a proved complete2-byte symbol. The X center at anonymous data_0213163e has only2 proved scalar bytes inside a6-byte configured interval; the other4 remain unclassified. Its canonical drop is respected: the extern and all uses remain anonymous, with no scoped alias or whole-interval name introduced.

## Cursor core and numeric state contracts

The original initializer clears exactly0x1c bytes: mode+0,bobCounter+1,panSpeed+2,suspended+3,enabled+4,wrapEnabled+5,tileX+6,tileY+8,view bounds+0x0a..0x10,map bounds+0x12..0x15,moveCallback+0x18. Current parameter names become cursor only where the actual draw/input/position protocol establishes this role. The two D14 local views keep their original byte signedness, f7,15-byte padding and callback type while proven core-field bindings receive these names. No record is extended and no new field is invented. **The4 bytes after the28-byte core, before the next configured symbol, stay entirely unclassified.**

MapCursor_Init preserves speed8,enabled1,wrap0,callback0 and all original calls. Original ARM loads r0=0 before the no-argument anonymous mode-setter call at0209fbe0; that hidden forwarding remains exact. The canonically dropped setter is not renamed or repaired. Suspension's additional anonymous map-flag side effect and incomplete numeric mode contracts remain unresolved.

InitForMap's packed tileBounds/viewBounds follow actual getter outputs and stored clamp limits; the original traversal starts from its existing axis bounds, uses u8 increments and keeps its original comparison order. Short loop variables x/y remain unchanged. Update's heldKeys/repeatKeys/pressedKeys/touchFlags come directly from their named getters. The routine preserves disabled/suspended/uninitialized guards, numeric mode0/3/4/5 rules, mode1 autoscroll and bob threshold41. No mode enum names are assigned.

PanView clamps held-key motion against existing signed view bounds using stored panSpeed; viewX/Y and nextViewX/Y follow actual getter/setter roles. ScrollViewIntoRange projects the selected tile and uses fixed margins48..208 and56..136. Its nextView variables first hold a desired bound target and then the actual stepped target; the broad name intentionally covers both. deltaX/Y and stepX/Y describe exact differences and signed divide8/minimum-nonzero arithmetic, with no invented time/easing unit.

UpdateTask's argument is the actual task state carrying progress at+8:0 initializes,1 waits for map load and initializes bounds,2 invokes update. No conventional task argument pointer is invented for that progress word and no new state enum/loop is added.

## Cursor tile-input binding detail

repeatKeys and pressedKeys are direct callers' pad inputs; touchFlags may synthesize replacement directions without changing their word types. Logical negativeXKey/positiveXKey/negativeYKey/positiveYKey names come from the exact coordinate decrement/increment branches, independent of the unclassified orientation bit and physical pad direction. `fromTouch` is set only for the existing outside-rectangle touch-direction synthesis; found remains meaningful. cursorScreenX/Y come from the screen getter; touchPosition keeps its original byte ordering [1]X/[0]Y.

scanTileX/Y are the actual candidate coordinates in search/wrap loops. They retain the original anonymous enum types, enum constants, resets, self assignments and control labels. The old `minx` remains unchanged: it begins as lowerX but is reused as upperX-1 and upperY-1. Renaming it minTileX would misstate those lifetimes. minTileY/maxTileX/maxTileY are stable bounds and can be named. scanLimit retains the original maxX-1 computation. moveCallback is the exact callback loaded from+0x18 and used only in the existing wrap-enabled newly pressed branches; return0 rejects the move. No always-called/edge-only contract is invented. Touch suppression, sound6, final tile writes and Map_SetCursorTile synchronization remain exact. The raw terrain flags4/8 and unknown tile predicates are unchanged in supporting code.

## Tile, screen and texture drawing

GetTilePosition's first/third optional outputs are tileXOut/tileYOut; the middle is tileHeightOut from the existing height query. Signed byte reads, nullable order and unknown extra surface flags remain unchanged. GetScreenPosition projects and subtracts viewX/Y. Its original a/b locals change projected-to-screen quantity in place and remain unchanged; projectedZ is the untouched third projection output. No projection/cast/alias rewrite occurs.

Draw projects the selected tile, subtracts bobOffset+40 from Y and passes an original s32[3] drawPosition to the texture drawer. The complete24-byte signed bob table was rechecked in raw ROM, including its trailing three zero values; the existing counter path consumes entries0..20. It is not resized or normalized.

DrawTexture resolves the actual full16-byte `com_swordcursor` key. Actual UiTexture_GetRect and texture-coordinate/vertex writes prove rect textureX/textureY/width/height. Texture header textureFormat, textureWidthCode, textureHeightCode and textureAddress feed the exact G3 image bit-packing parameters. Names follow those physical fields, not an inferred asset category. The centered quad uses width/2, opaque31,white0x7fff and fixed translationZ0x7b94c. The original VecFx32 type name is preserved without claiming every supplied component has that unit. All static geometry helpers and the REG macro body/formal remain byte-identical; no selected reference expands through that macro.

## Validation and reproducibility

- Required review artifacts are `map_locals_01.patch`, `_map.tsv`, `_base_hashes.tsv`, `_manifest.json`, `_token_audit.json`, `_evidence.md` and `_proposed/src/main/*.c`; `_plans.py` records per-binding evidence.
- `_generate.py` uses ARMv5TE Clang declaration IDs and actual DeclRefExpr/MemberExpr links. Complete before/after reference graphs, declaration kind/type/order and exact renamed target positions agree after identifier-offset transformation. Unchanged references, block locals, inline helpers, global anonymous records and anonymous enum types are included. Same-spelled helper parameters remain distinct declaration bindings.
- `_extra_verify.py` compares actual `-fdump-record-layouts-complete` results for all30 base/proposed pairs: offsets,nesting depths,sizeof and alignment. Exact AST field types/order and unchanged bounds,packing and bitfield-width tokens independently preserve partial/shifted views. The single local REG macro and its unselected helper bindings remain unchanged, with zero selected macro-reference occurrences.
- The independent lexer preserves every nonidentifier token, including whitespace,comments,literals,types,operators,pragmas,bounds and control flow. Reversing selected identifier edits reproduces exact base bytes. Declaration bindings are counted separately from token occurrences.
- `_verify.py` independently parses and reconstructs every unified patch hunk, verifies30 immutable base/proposed SHA256 pairs and runs patch --dry-run with no offsets/rejects. `_extra_verify.py` rechecks scoped exclusions, active registrations, snapshot provenance, actual layouts and raw ROM proof. No builds or source writes are needed.

Every selected owner has supported unnamed bindings, so no no-op files were added. Small reset/fallback/mapped-address/file wrappers and remaining simple cursor globals/natives were omitted to stay within thirty owners. Their consumers were consulted as evidence. Unknown filter/category meanings, sort producer modes/mutations, cursor mode setter contract, mixed descriptor/region fields, reused quantities, shifted partial views and unclassified storage tails are preserved.

## Owner inventory

| Owner | Declaration bindings | Identifier tokens |
| --- | ---: | ---: |
| `TextureHeap_Alloc` | 6 | 32 |
| `TextureHeap_AllocExactFit` | 6 | 32 |
| `PaletteHeap_Alloc` | 8 | 37 |
| `PaletteHeap_AllocExactFit` | 8 | 37 |
| `TextureHeap_Free` | 8 | 24 |
| `PaletteHeap_Free` | 8 | 24 |
| `TextureHeap_FreeAll` | 10 | 27 |
| `PaletteHeap_FreeAll` | 10 | 27 |
| `Heap_FindExactFreeRegion` | 6 | 15 |
| `Heap_InsertFreeRegion` | 8 | 82 |
| `BattleScript_CollectFilteredUnits` | 5 | 30 |
| `BattleScript_GetUnitListMeanProjectedPosition` | 5 | 14 |
| `BattleScript_GetUnitSortQuadrant` | 1 | 3 |
| `BattleScript_CompareUnitsAroundCenter` | 6 | 36 |
| `BattleScript_CompareUnitPresence` | 4 | 10 |
| `BattleScriptNative_CreateFilteredUnitList` | 8 | 32 |
| `BattleScriptNative_DestroyUnitList` | 3 | 10 |
| `BattleScriptNative_GetUnitFromList` | 7 | 21 |
| `BattleScriptNative_MoveCameraToUnitList` | 8 | 25 |
| `MapCursor_Init` | 1 | 6 |
| `MapCursor_InitForMap` | 3 | 29 |
| `MapCursor_Update` | 5 | 26 |
| `MapCursor_PanView` | 5 | 43 |
| `MapCursor_ScrollViewIntoRange` | 14 | 81 |
| `MapCursor_HandleTileInput` | 22 | 208 |
| `MapCursor_UpdateTask` | 1 | 4 |
| `MapCursor_Draw` | 5 | 24 |
| `MapCursor_GetTilePosition` | 13 | 27 |
| `MapCursor_GetScreenPosition` | 14 | 25 |
| `MapCursor_DrawTexture` | 15 | 64 |

Patch SHA256: `933d86584f9b198d23f5478edb21193dcf8a80c5e2402c07c95b75289ef535bf`.

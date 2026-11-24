# Render scoped naming pass 02

Read-only identifier proposal against exact coordinator baseline `3dcc304b`, after Script08 globals. Gate14 passed the original SHA-1; main and naming remain exactly `3dcc304b` with no integration delta. Thirty active registered C owners change, zero no-ops: **228 declaration bindings and 928 identifier tokens**. Only research artifacts/proposed copies were written; no production edits, Git mutations, compiler code generation or builds. The coordinator owns application and the next ROM gate.

## Scope, evidence and exclusions

Exoskeleton investigation verified instance layouts, task ownership, resource identities, units and existing scoped coverage before selecting bindings. Actual source bodies, constructors, upload/draw consumers, task/list definitions and original ARM disassembly ground the names. `script_extra_08_evidence.md`, `_validation.json`, `_callers.json`, `_disasm.txt` preserve the discovery evidence and complete frozen source snapshots. `render_locals_02_evidence_hashes.json` hashes those records and direct supporting definitions.

All thirty selected owners independently reproduce current source bytes from their hashed Script08 snapshots by current registry **namespace substitutions only**. All thirteen prior scoped maps normalize through the registry with zero owner overlaps. Every selected source has one active complete C registration, not an assembly-selected stale draft. Script10 investigator supplied its final candidate owner ranges, confirmed no Script08 overlap and stated Script11 will exclude these render owners. The final Script10 function queue is checked directly by the supplemental validator.

`render_locals_02_rom_proof.json` records independent raw-byte rechecks of the current ARM9 image against Script08's hash: `35c0a8507eb0ec8fc8b0b91796fe5ace0f49fc6a743d8d355060ad0138434330`. Eight original resource strings, three selected native format strings, five task callback pointer words and four quarter-turn sin/cos pairs match. These resources are `battle/na_bin_dropitem.bin`, `menu/icon_rom/itemicon00.bhd`/01/02, three uses of `itemicon%02d.pak`, and `itemicon.plt`. The pass does not infer a gameplay reward/status category from their addresses.

## Drop renderer lifecycle, pool and task bindings

Actual init clears0xf0 bytes. Its first0xe0 bytes are four0x38 instance slots; frameRuntime/drawTask/instances/keyCounter are at0xe0/0xe4/0xe8/0xec. Task_Create initializes task argument+8 and wait callback+0xc; renderer init binds the real LoadTask pointer, loader binds DrawTask, and bounce spawn binds RunBounceTask. Those exact five callback words were independently checked in original ROM. The shared battle byte counter remains `b`: its domain is not assigned.

Pool referenceCount at+8 controls Find/Create/Release; key+c is monotonically assigned by this renderer, not a game item ID. Create clears exactly0x38, assigns incremented keyCounter and retains/prepends the slot. Release decrements; at nonpositive count it unlinks, resets count and kills/clears the optional animationTask+0x30. HasInstances tests the active list head. WaitForLoad invokes the supplied wait callback with1 until the original predicate completes.

The load task reads the actual drop resource using File_ReadWithAllocator and Mem_AllocHeap5Tail. SpriteFrame's actual resource/upload definitions establish textureSizeBlocks16 at+2 and paletteSizeBlocks16 at+6: both become bytes by shift4. Runtime init receives runtime/resource/texture/palette; texture and palette submissions are retried and their transfers awaited before source release and draw-task launch. `textureSource` is specifically the source returned by the texture uploader and passed to ContainsTransfer. The original local `x` is deliberately retained: it first holds a texture destination address, then a palette upload source, so a single address/source name would misstate its lifetime. fileSize is the actual sizeOut from File_ReadWithAllocator.

**Original quirks stay exact.** GetRuntimeSize's no-argument declaration/call retains the incoming resource in r0 in original ARM; Mem_AllocHeap5's no-argument call consumes the returned size without a written argument. No signatures/call expressions change. Failed file read writes frameRuntime=-1; IsLoadFinished tests !=0 and therefore counts failure as completion. Destroy retains its impossible conjunction `frameRuntime==-1 && frameRuntime==0`, confirmed by original `cmp -1; cmpeq 0` at0210321c..24. No conventional valid-handle guard, success predicate or retry fix is introduced.

Partial/different draft layouts remain as written. FindFreeInstance's local E has sizeof0x38; CreateInstance's E is0x3c due its longer residual padding, while the explicit clear and actual pool stride remain0x38. These types are not unified or repaired. Every original bound, padding field, cast and volatile access is unchanged.

## Drop positions and bounce units

DrawTask compares current world triplet at+0x10/+0x12/+0x14 with cached world at+0x16/+0x18/+0x1a. It copies the cache, projects into+0x1c/+0x1e/+0x20 and applies the existing anonymous depth adjustment. Actual SpriteFrame_DrawTransformed establishes scaleX/Y at+0x24/+0x28, alpha byte+0x2e and depthOffset halfword+0x2c. Unknown helper behavior, initial zero-cache behavior and fixed draw arguments remain exact.

Bounce's local curveX/baseCurveHeight/curveZ are floats equal to world coordinates divided by100. Its three control points keep X/Z constant and use middle height base+0.64; evaluated point XYZ are multiplied by100 and truncated back into world halfwords. parameter advances by original0.1 until2. The float scaleX/Y pulse formulas are independently rounded to4096-based coefficients; alpha fades by two after the existing wait40. `fadeAlpha` is the actual decrement/clamp state value, not a cosmetic loop-index expansion. No external tick duration or world-meter unit is claimed. The task clears its handle before releasing the owner reference. Tile argument names tileX/tileY follow Unit_GetTilePosition and actual Map_TileToWorldPosition, which maps tileY to worldZ; unresolved terrain flags/slopes stay anonymous.

## Icon renderer ownership and cache

The actual init clears0x118 bytes: eight0x20 cache records, pendingResources+0x100, loadedResources+0x104, instances+0x108, paletteAddress+0x10c, drawTask+0x110 and loadTask+0x114. Instance/cache lists are distinct. Actual List_FindByKey/Prepend/Remove definitions ground list roles and the key at+c. Resource references and renderer-owned heap instances have different cleanup paths.

LoadTask first loads the item-icon palette, allocates/uploads0x60 bytes and releases its CPU slot. It then drains pending resources by low16 iconKey: select bank, load/wait, allocate a0x80-byte CPU texture, copy icon and query packed paletteIndex, allocate texture destination and select paletteAddress=rendererBase+paletteIndex*0x20. Cache fields paletteSpanBytes+0x1c and textureSizeBytes+0x1e follow those explicit arithmetic/transfer sizes; textureFormat+0x18 feeds the draw switch. A request moves from pending to loaded only after texture transfer completion. Counter updates, heap-failure fallback, retry/wait conditions and temporary ownership remain unchanged.

RetainResource increments either existing loaded or pending referenceCount; otherwise it reserves a nonzero-key free cache record, stores original initial values31 in texture/palette-address fields and appends pending. Those placeholder values are not changed or assumed valid. ReleaseResource's asymmetry is retained: pending entries are merely decremented; final loaded references unlink and free textureAddress except-1. Destroy releases loaded references, kills tasks and frees palette except-1; AreLoadsComplete requires palette!=-1 and pending head0. DestroyOwned frees all heap instance allocations, destroys renderer resources and frees the renderer itself; it does not add per-instance resource decrements.

AddInstance/RemoveInstance change only renderer parameter and instances field bindings. **Original hidden r1 forwarding stays exact:** the one-argument C prototypes/calls remain one argument, while ARM02103de8..ec and02103e00..04 replace r0 with list head and preserve incoming instance r1 into List_Prepend/Remove. Actual native callers supply the second argument. No prototype repair or extra statement is introduced.

## Icon instance layout and drawing

Icon instances also occupy0x38 bytes, but their positions differ from drop instances: projectedXYZ at+0x10/+0x12/+0x14, cachedWorldXYZ at+0x16/+0x18/+0x1a, current worldXYZ at+0x1c/+0x1e/+0x20. UpdateProjectedPosition compares current/cache, projects into the distinct projected triplet, applies original depth adjustment, then copies cache. No alias/order rewrite is made.

Actual draw guards and arguments prove screenOffsetX/Y+0x22/+0x24, depthOffset+0x26, alpha+0x28, flags+0x29, rotation word+0x2c and scaleX/Y+0x30/+0x34. The init clears0x38, installs key/reference, scales4096, alpha31 and flags1. Its unused first parameter is named renderer based on concrete callers; it remains unused. Unused stale E typedef fields in that file are untouched.

DrawInstance resolves resource textureAddress/paletteAddress/textureFormat and emits a centered16x16 quad. Actual SpriteFrame_DrawTransformed and the shared output draw descriptor establish alpha, texture format, texture width/height codes and addresses in Ob. Remaining descriptor words, including repeated st2 and generic flags/constants, stay untouched because they lack an independently established role. The local arrays are vertexColors, vertices and texCoords from their exact stores and downstream call; `transform` remains the original u8[0x30] output buffer. No replacement structs or matrix types are introduced. Screen Y's existing+8 and all mirroring/texture-format branches remain exact.

## Scale formats and ordinary rotation units

The drop scale native uses original `%d%d%d` while the icon native uses `%d%f%f`; both actual computations consume two raw F32 words, multiply4096, apply sign-dependent +/-0.5 and convert to s32. Those exact format bytes were independently checked at0211dd34 and0211dd98. ScriptVm_ReadArguments copies raw32-bit words for both d/f. **The raw-F32/%d mismatch is preserved**; there is no string/type/ABI correction. scaleX/Y describe F32 inputs in the natives and stored Fx12 coefficients in instance fields according to their distinct declarations. `roundedScale` remains neutral because the same temporary is reused for each axis.

ItemIconRotation's native format is `%d%d`, and it stores input truncatedu16 into the existing u32 field. Sprite_ApplyDrawTransform optionally reflects rotation via65536-angle, then uses `(adjustedRotation>>4)*2` as sin/cos table-element index. Raw quarter-turn table pairs0/1024/2048/3072 are (0,4096)/(4096,0)/(0,-4096)/(-4096,0). Thus input0x4000 is a quarter turn and the full turn is65536units. No Script07 literal360/radian conversion is imported.

Sprite_ApplyDrawTransform names screenX/Y, scaleX/Y, rotation, adjustedRotation, tableIndex, cosineFx32, clipMatrix and transformOut according to actual register/table/matrix consumers. Its written drawZ argument remains unused; translationZ is literally0 and scaleZ0x80000. Matrix-mode writes, capture/copy, anonymous saved-state helper and no-argument G3_LoadMtx44 forwarding remain unchanged. Optional output behavior is not simplified.

## Validation and artifacts

`render_locals_02.patch`, `_map.tsv`, `_base_hashes.tsv`, `_manifest.json`, `_token_audit.json` and `_proposed/src/main/*.c` are complete review inputs. `_plans.py` records per-binding semantic grounds. `_generate.py` uses ARMv5TE Clang declaration IDs and exact DeclRefExpr/MemberExpr reference targets; the complete before/after graphs, declaration kind/type/order and renamed-target identities match after offset transformation. Unchanged references and helper bindings are included. There are no local macro definitions or selected macro expansions in these owners; actual pre/post parsing checks that fact rather than assuming textual substitution is safe.

An independent lexer verifies all other tokens including whitespace/comments/literals/operators/types/pragmas/bounds are byte-identical. Reversing identifier edits restores every base byte. `_verify.py` independently parses each unified hunk and reconstructs every proposed file, verifies all30 immutable base/proposed SHA256 hashes and runs patch --dry-run with no offsets/rejects. `_extra_verify.py` checks the thirteen earlier maps, registrations, Script10 exclusions, original snapshot namespace transitions and raw ROM proof. It also compares actual complete ARM record layouts for all30 base/proposed pairs: field offsets, nested depths, sizeof and alignment match. AST exact field types/order and unchanged bounds/packing/bitfield tokens independently preserve partial views.

No no-ops are needed: every selected owner has supported anonymous bindings. Additional CPU icon-resource and native wrappers were omitted to stay within thirty owners; their models/callers were read as evidence. Unknown terrain/flags/categories, mixed-role loader x, unproved descriptor/padding fields and all previous scoped owners remain unchanged.

## Owner inventory

| Owner | Declaration bindings | Identifier tokens |
| --- | ---: | ---: |
| `DropItemRenderer_Init` | 2 | 6 |
| `DropItemRenderer_Destroy` | 4 | 12 |
| `DropItemRenderer_IsLoadFinished` | 2 | 4 |
| `DropItemRenderer_WaitForLoad` | 2 | 4 |
| `DropItemRenderer_FindFreeInstance` | 2 | 5 |
| `DropItemRenderer_CreateInstance` | 6 | 23 |
| `DropItemRenderer_ReleaseInstance` | 5 | 20 |
| `DropItemRenderer_LoadTask` | 12 | 52 |
| `DropItemRenderer_DrawTask` | 19 | 66 |
| `DropItemRenderer_HasInstances` | 2 | 4 |
| `DropItemRenderer_RunBounceTask` | 20 | 108 |
| `DropItemRenderer_SpawnBounceAtTile` | 10 | 29 |
| `ItemIconRenderer_LoadTask` | 16 | 83 |
| `ItemIconRenderer_DrawTask` | 8 | 25 |
| `ItemIconRenderer_DrawInstance` | 31 | 186 |
| `ItemIconRenderer_Init` | 5 | 20 |
| `ItemIconRenderer_Destroy` | 6 | 24 |
| `ItemIconRenderer_FindFreeResource` | 2 | 5 |
| `ItemIconRenderer_RetainResource` | 9 | 40 |
| `ItemIconRenderer_ReleaseResource` | 8 | 31 |
| `ItemIconRenderer_AreLoadsComplete` | 3 | 7 |
| `ItemIconInstance_Init` | 7 | 19 |
| `ItemIconRenderer_AddInstance` | 2 | 6 |
| `ItemIconRenderer_RemoveInstance` | 2 | 6 |
| `ItemIconInstance_UpdateProjectedPosition` | 10 | 34 |
| `ItemIconRenderer_DestroyOwned` | 4 | 14 |
| `BattleScriptNative_SetDropItemScale` | 7 | 27 |
| `BattleScriptNative_SetItemIconScale` | 7 | 27 |
| `BattleScriptNative_SetItemIconRotation` | 4 | 10 |
| `Sprite_ApplyDrawTransform` | 11 | 31 |

Patch SHA256: `46ca173f588b388dcb476ce9bff5bc144002e8e5ea94644448a97f1f1ae2e9c3`.

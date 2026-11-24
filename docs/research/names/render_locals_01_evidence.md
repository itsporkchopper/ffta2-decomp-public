# Render scoped identifiers pass01

Prepared against the frozen naming worktree's **old function-ID source files**, before `render_extra_01_out.tsv` global symbols are applied. **25 functions reviewed,25 files changed,230 scoped bindings,759 identifier-token edits. No source files were edited.** Every reviewed file has a supported rename, so there are zero no-op files; the manifest and audit explicitly record zero rather than omitting review results.

Apply this scoped patch after review5 and before the60 render global renames. The unified patch uses `a/src/main/func_ADDR.c` and `b/src/main/func_ADDR.c` paths. The base hashes are the current source snapshot, not an older main checkout.

## Artifacts and verification

- `render_locals_01.patch`: production-file diff only; never applied by this investigator.
- `render_locals_01_map.tsv`: each parameter/local/member declaration binding, scope and producer/consumer evidence.
- `render_locals_01_base_hashes.tsv`: exact source and proposed-byte SHA-256 for all25 files, including any reviewed no-op (none in this selection).
- `render_locals_01_token_audit.json`: exact edited tokens with declaration/reference links and offsets, per-file base/proposed hashes and verification results.
- `render_locals_01_manifest.json`, `render_locals_01_generate.py`, and `render_locals_01_proposed/`: reproducible generation details and proposed-source copies under build only.

`patch --dry-run -p1` succeeded for all25 files with no offsets or rejects. An independent unified-diff parser reconstructed each proposed file from current source, checking every context/deleted line and both hunk counts; all proposed hashes match the manifest. Current source byte hashes still match every base hash.

Clang parsed the original and proposed files for armv5te. AST declaration IDs, DeclRefExpr links and MemberExpr links select the binding, not a whole-file text replacement. Full original/proposed reference graphs match after adjusting token positions; declared types, declarations and declaration order match. A separate complete lexical scan confirms every differing token is a listed identifier and all whitespace/comments/strings/numbers/operators remain byte-identical. Reversing exactly the759 token edits restores each original byte string. Function/data global IDs, typedef/tag names, qualifiers, layout, array dimensions, padding identifiers, label names, arithmetic, casts, declaration order and control flow remain unchanged. No macros require editing in these25 functions; pragma text remains untouched.

No compiler-match, unit-test or ROM build was run: root will apply/review and run the appropriate matching/build gates.

## Owner models and source proofs

The0x3dec SpriteResource cache,0x5fcc SpriteAnim manager,0x154 SpriteAnim animation and0x54 SpriteInstance remain separate.0206f4f4 constructs the cache and manager consecutively;0203da7c initializes the manager's resource-cache pointer, texture/palette pool state and allocator callbacks.0203db90 scans72 animation slots of0x154 bytes.0203cfd8 independently scans100 *resource entries* of0x28 bytes: its parameter is therefore `animationEntries`, not a SpriteAnim or instance pointer.020597e8 embeds the0x54 SpriteInstance at UnitActor+0x1c and initializes it through0203f468.

Runtime frame header evidence is direct:0203c1c8 creates kind/count/texture address/palette address and copies layouts after12 bytes;0203c504 reads the same header.0203c160/0203c210/0203c24c multiply original resource header fields by16 to obtain byte offsets/counts; these bindings explicitly say `Blocks16`. They are not tile counts. Frame layout entries contain frame ID and a relative layout offset. Each layout's texture offset is also shifted4 before adding to byte-addressed texture data.

Dimension and hardware-field proof:0203c504 passes quad dimensions to02047600/020476b4; their outputs become `textureWidthCode`/`textureHeightCode` in the geometry descriptor. Their mapping8→0,16→1,etc is preserved, including the surprising0x201 input case: no binding calls these logarithms or assumes an ordinary power-of-two formula. The original dimensions shifted12 become `textureWidthFx12`/`textureHeightFx12` and are used as UV fixed-point values. They do not become hardware size codes merely by renaming.

The shared sink `src/ov000/func_ov000_01ffb8bc.c` packs those codes at20/23, texture format at26 and byte address shifted3. Its template is initialized by `src/ov000/func_ov000_01ffaf78.c` with packed command bytes0x29/0x2a/0x2b. Independent matching direct-register code `src/main/func_0208dfec.c` writes the identical descriptor packing to texture parameter register0x040004a8 and alpha packing to polygon attribute register0x040004a4. `src/main/func_0208de6c.c` writes `UiTexture_GetPaletteAddress`-derived byte addresses, with the same format-dependent shift, to palette-base register0x040004ac. `src/main/func_020508f0.c` contains matching direct inline register packers. This independently grounds texture/palette addresses, width/height codes and alpha; none is inferred from an offset alone.

Instance alpha at+0x3e reaches the sink's attribute bits16..20; color+0x44 is copied into four equal caller color-array entries; the sink reads entry0 and emits one COLOR command for the quad. Polygon ID+0x48 reaches attribute bits24..29; actor constructor020597e8 assigns slots from0205975c in range5..20, while0203f708 cycles additional-layer polygon IDs. Instance pivot+0x38/+0x39, rotation+0x3c and scale+0x30/+0x34 flow through020400a0/0203f708 into pivot translations, sine/cosine rotation and G3 scale. Projected coordinates+0x20/+0x22/+0x24 are initialized by0203f468, copied by020400a0 and generated by02092058's isometric projection. No unit conversion is changed or asserted for these coordinates. Standalone SpriteFrame draw arguments remain simply drawX/drawY/drawZ because that API directly positions geometry and does not establish the caller's coordinate origin.

Transfer ownership was independently traced from `TransferQueue_Push` through `GraphicsTransferQueue_Submit` to01ff94dc's callback table. Relocations0x0211a18c/0x0211a190 resolve kinds0/1 to01ff92e4/01ff9310. Their wrappers restore GX_SetBankForTex/GX_SetBankForTexPltt respectively. Thus `textureData`/`paletteData`, destination addresses and explicit byte sizes in uploads follow actual dispatch, rather than a guessed resource format.

Resource naming follows0203d0f0 producers and0203d78c releases. SST entry0xf0 becomes a shared palette entry; its bytes are indexed/uploaded by0203e4e0. SST entry0xff becomes shared frame-table data; animation resources point to both. Retain0203cc04 increments all the same references, including graphics IDs in opcode1 commands. Cache+3dd8 and+3ddc are the primary/fallback allocation callbacks in0203d054; cache+3de0 allocates async input buffers in0203d0f0. No allocator types or callback ABI declarations are changed.

## Scope-sensitive review

-0203c1c8: parameter `d` becomes `frameSet`, member `D.d` becomes `paletteAddress`; parameter `a` and member `D.a` similarly stay distinct. Typedef `D` itself stays unchanged.
-0203dbc4: parameter `a` becomes `resourceIdOut`; member `E.a` becomes `resourceId`. The offset/cast representation stays identical.
-0203cc04: `X.f8` and `R.f8` become their own `refCount` fields; command fields and cache fields are bound separately. Conventional loop index `i` is retained.
-020400a0: `Q` contains instance flags/transforms/color, `E` is a layer view and `A` is the animation owner. Each record's old flag field becomes its own `flags`; no cross-owner substitutions occur. Parameter `ret` becomes `polygonId`, nested local `r2` becomes `layerPolygonId`, and member `Q.f48` becomes `polygonId` independently. Unknown parameter `c`, parameter `e`, local `r8`, general temporary `t`, and instance fields+0x3f/+0x40 remain unchanged.
- Existing meaningful names and conventional `i`, `idx`, `w`, `next`, x/y/w/h fields, padding and unknown scratch values remain. No blanket rename touched external prototype parameters.

## Remaining scoped leads

The source-independent leads remain in `render_extra_01_unresolved.tsv`. For the selected files specifically:

-0203c504 `D.f64/f6c/f74/f80/f84/f88/f90` encode further geometry state. Packed bit positions are observed, but this patch does not assign additional policy/flag names. `g` is unused; `t` has temporary reuse; `zz` is a temporary vertex-Z copy; `gx` is an existing raw geometry-register pointer. Preserve them pending tighter binding-level review.
-020400a0 `Q.f3f &1`, parameter `e` and local `r8` control alternative depth scaling/translation. `Q.f40` affects projected Z and the geometry depth offset. These uses are known, but their caller-facing policy name and coordinate units remain unresolved. No visibility/shadow/terrain flag name is guessed.
-0203c9f0 encoded header `Q.b` at+2 is unused here. Keep it until a reader proves its meaning.
-0203c95c's external anonymous view of data_02128f94 contains shared CG/SST index pointers and another field. It is not renamed or restructured as a presumed original SDK/game struct.
-0203cbb4 table stride is exactly the helper return; the table-entry packing remains expressed by its existing byte arithmetic. No invented row struct or inferred dimension is introduced.

## Reviewed inventory

| Old function ID | Verified API | Bindings | Identifier tokens | Result |
| --- | --- | ---: | ---: | --- |
| `func_0203c160` | `SpriteFrame_GetLayoutData` | 2 | 5 | Changed |
| `func_0203c16c` | `SpriteFrame_GetLayoutDataSize` | 7 | 20 | Changed |
| `func_0203c1b8` | `SpriteFrame_GetRuntimeSize` | 1 | 2 | Changed |
| `func_0203c1c8` | `SpriteFrame_InitRuntime` | 11 | 30 | Changed |
| `func_0203c210` | `SpriteFrame_QueueTextureUpload` | 5 | 17 | Changed |
| `func_0203c24c` | `SpriteFrame_QueuePaletteUpload` | 7 | 19 | Changed |
| `func_0203c288` | `SpriteFrame_FreeRuntime` | 1 | 7 | Changed |
| `func_0203c504` | `SpriteFrame_DrawTransformed` | 47 | 208 | Changed |
| `func_0203c95c` | `SpriteResource_InitCache` | 9 | 23 | Changed |
| `func_0203c9ac` | `SpriteResource_StartAnimationTableRead` | 4 | 13 | Changed |
| `func_0203c9f0` | `SpriteResource_DecodeAnimationTable` | 6 | 16 | Changed |
| `func_0203ca24` | `SpriteResource_FinishAnimationTableRead` | 6 | 17 | Changed |
| `func_0203ca78` | `SpriteResource_InitCacheBlocking` | 6 | 16 | Changed |
| `func_0203cbb4` | `SpriteResource_HasAnimationLayer` | 10 | 22 | Changed |
| `func_0203cc04` | `SpriteResource_RetainAnimation` | 16 | 41 | Changed |
| `func_0203cf54` | `SpriteResource_FindFreeGraphicsEntry` | 3 | 8 | Changed |
| `func_0203cfd8` | `SpriteResource_FindFreeAnimationEntry` | 2 | 5 | Changed |
| `func_0203d00c` | `SpriteResource_FindFreePaletteEntry` | 3 | 8 | Changed |
| `func_0203da7c` | `SpriteAnim_InitManager` | 10 | 30 | Changed |
| `func_0203db90` | `SpriteAnim_FindFree` | 2 | 5 | Changed |
| `func_0203dbc4` | `SpriteAnim_GetLayerResourceIds` | 8 | 23 | Changed |
| `func_0203e49c` | `SpriteAnimLayer_QueueTextureUpload` | 5 | 15 | Changed |
| `func_0203edf8` | `SpriteAnim_GetPaletteData` | 11 | 35 | Changed |
| `func_0203f468` | `SpriteInstance_Init` | 9 | 26 | Changed |
| `func_020400a0` | `SpriteAnim_Draw` | 39 | 148 | Changed |

Patch SHA-256: `2520bf4a9f07703afc2e9e93ac361997f4758583a50b84ea16694e085a1d39e7`.

# Rendering / sprite resource naming evidence

Read-only investigation of the matching C and assembly sources in the naming worktree. Proposed table: **60 new functions**, no globals. No source, configuration, tools, docs or git changes. All artifact paths are under `build/research/names/naming-pass1/`.

## Exoskeleton record

SCAN known: HANDOFF reports byte-matching source coverage; the parent supplied alpha/pivot/scale/color and palette-update leads. Assumptions: the animation, resource and render-instance objects could be distinct; header-selected upload kinds might prove texture versus palette destinations. Initial confidence medium. VERIFY confirmed distinct owner models directly from initialization, update, drawing and destruction; upload kind0/1 was independently followed through transfer dispatch relocations. No symbolic name is based on address adjacency, register-count similarity or a speculative flag role. No exact SDK function names are proposed. Completion: both initial assumptions resolved; surprising dimension case0x201 and unclassified opcode8/flags stay in the unresolved file.

## Verified owner model for later scoped naming

- **SpriteResource cache**,0x3dec bytes:0203c95c clears it;0206f4f4 creates it first and then initializes the SpriteAnim manager at+0x3dec. Holds animation cache list+0x3dc0, decoded CG graphics list+0x3dc4, frame/layout table list+0x3dc8, palette list+0x3dcc, pending resource load list+0x3dd0, availability table+0x3dd4, allocation callbacks+0x3dd8/+0x3ddc/+0x3de0, CG and SST archive indexes+0x3de4/+0x3de8. These are independent allocations/references, not one presumed model.
- **SpriteAnim manager**,0x5fcc bytes:0203da7c clears it; first72 slots are0x154 bytes each; resource cache pointer+0x5fa0; active animation list+0x5fa4; flags+0x5fa8; texture/palette pool state+0x5fac/+0x5fb0; position callback+0x5fb4; texture/palette allocation callbacks+0x5fb8/+0x5fbc and releases+0x5fc0/+0x5fc4. No manager flag meanings besides directly observed update pause are proposed.
- **SpriteAnim**,0x154 bytes: list linkage/refcount/key in+0..+0xc; two resource parity banks of four entries+0x10..+0x2f (missing=-1, requested=0); four layer objects at+0x30 with stride0x44; active layer count+0x140; realized/requested direction bytes+0x142/+0x143; flags+0x144; default resource and animation IDs+0x148/+0x14a; optional palette source+0x14c; linked SpriteInstance list+0x150. `SpriteAnim_SetFrame` independently confirms the requested-direction byte and fallback resource bank0. Direction parity selects one of two resources; direction>1 also flips x in020400a0. Avoid flattening these four states into a guessed angle.
- **SpriteAnim layer**,0x44 bytes: animation resource+0; current layout pointer+4;16-byte command pointer+8; outstanding CG request+0xc; texture destination/source/byte-count+0x10/+0x14/+0x18; palette destination/source/byte-count+0x1c/+0x20/+0x24; selected graphics ID+0x28; loaded palette index+0x2a; palette offset+0x2b; resource/animation override IDs+0x2c/+0x2e; next/current command indices+0x30/+0x31; elapsed/duration+0x32/+0x34; flags+0x36; remembered palette selector+0x38; upload callback/context+0x3c/+0x40. Byte-count meanings follow actual transfer calls, not idealized format palette sizes.
- **SpriteInstance**,0x54 bytes:0203f468 initializes it; UnitActor constructor020597e8 embeds it at actor+0x1c. Flags+0x10; world position+0x14; cached world position+0x1a; projected/screen position+0x20; per-piece depth values+0x26; scale+0x30/+0x34; pivot+0x38/+0x39; x/y offsets+0x3a/+0x3b; rotation+0x3c; alpha+0x3e; color+0x44.020400a0 walks these instances and passes them to0203f708. They are render instances of animation objects, not the0x154 animation owner or an inferred3D model object.
- **SpriteFrame runtime**:0203c1c8 creates a12-byte header containing texture kind(u16), frame count(u16), texture destination and palette destination, followed by frame-ID/relative-offset pairs and layout records.0203c504 indexes exactly that layout, builds four vertices and UVs per rectangular piece, and submits textured quads. Header offsets in the original resource identify sections in16-byte units. Resource+0x0/+0x2 select texture offset/size; +0x4/+0x6 select palette offset/size; +0x8 selects layout data; +0xc/+0xe carry count/kind.

## Independent rendering and transfer proof

`src/ov000/func_ov000_01ffb8bc.c` is the shared quad sink for0203c504 and0203f708. Its polygon command packs alpha at bits16..20 and polygon ID at bits24..29. Texture command packs format at26, size codes at20/23, repeat/flip fields at16/18, color-zero mode at29 and texture address shifted3. Palette base is shifted according to texture kind. It writes per-vertex XYZ/UV and emits one COLOR command from color[0] for each quad, then captures the clip matrix. Both callers populate four equal color-array entries; the sink uses only the first. This establishes sprites rendered by textured quadrilaterals; it does not establish a mesh/model owner.

Texture versus palette uploads were traced from `TransferQueue_Push` -> `GraphicsTransferQueue_Submit` -> `src/itcm/func_01ff94dc.c`, which dispatches through `data_0211a18c[id]`. `config/usa/arm9/relocs.txt` entries at0x0211a18c/0x0211a190 resolve respectively to01ff92e4/01ff9310. Kind0 wraps02005fa8/02006004/02006144 and restores `GX_SetBankForTex`; kind1 wraps02006190/020061c4/02006230 plus02087d20 and restores `GX_SetBankForTexPltt`. Direct producers0203c210/0203c24c and animation0203e4e0 use the same respective kinds and allocator pairs. Runtime0203c504 subsequently supplies these destinations as texture/palette addresses to the quad sink.

Resource identity is independently supported by actual calls to named FileEntry helpers and paths already verified in the separate data report: `char/rom/rom_idx/UnitCg.rom_idx`, `char/rom/rom_idx/UnitSst.rom_idx`, and `char/NaUnitAnimTable.bin`.0203d0f0 performs SST/CG reads and LZ decoding, constructs shared palette/frame-table/animation entries and invokes pending frame-graphics callbacks.0203d78c reverses those exact references.

## Per-function evidence

Each link below points to the actual matched source definition; reasons include the independent producer or consumer. Source hashes capture the identifier state investigated and help later scoped edits detect intervening changes.

### `func_0203c134` → `SpriteResource_WaitForFileSlot`

- Definition: `src/main/func_0203c134.c:4`. SHA-256 `e40462d1da0acf7bb62e6c518afe8102782aa09b519c29cb031d04dc2b57fc6f`.
- Proof: Calls FileEntry_HasFreeSlot until nonzero, yielding through the supplied task callback; used before cache animation-table reads.

### `func_0203c160` → `SpriteFrame_GetLayoutData`

- Definition: `src/main/func_0203c160.c:3`. SHA-256 `e86cc833c8068224c355991ea545319e4bfde5b08e017a918cce328c3d390a42`.
- Proof: Returns resource base plus the header halfword at +8 times16; 0203c1c8 copies this frame/layout table into the runtime object.

### `func_0203c16c` → `SpriteFrame_GetLayoutDataSize`

- Definition: `src/main/func_0203c16c.c:5`. SHA-256 `18b15c30f51d570a5613fa5c7ec8ca969497aa60088d936428d3776581e04780`.
- Proof: Starts with four bytes per frame and adds eight bytes per textured quad plus each frame record header; 0203c1c8 copies exactly this layout region.

### `func_0203c1b8` → `SpriteFrame_GetRuntimeSize`

- Definition: `src/main/func_0203c1b8.c:3`. SHA-256 `d6cbe2a3650d6bc78624c95d684637c8b55bf05f6f8e24e403c0dababf4d2cc9`.
- Proof: Adds the12-byte runtime header to 0203c16c layout size; nadircursor and dropitem loaders allocate this before initialization.

### `func_0203c1c8` → `SpriteFrame_InitRuntime`

- Definition: `src/main/func_0203c1c8.c:7`. SHA-256 `d47c662d62168363f68626ba64724ac9ce3b343d9eb40365eb95a620bef34b56`.
- Proof: Copies resource layout data after a12-byte runtime header containing texture kind, frame count, texture address and palette address; 0203c504 consumes that exact header.

### `func_0203c210` → `SpriteFrame_QueueTextureUpload`

- Definition: `src/main/func_0203c210.c:4`. SHA-256 `0d59586dcf4a62b77c92b06aa5594db6c4ff9519a3eb72f0efe980d739be5afc`.
- Proof: Enqueues TransferQueue_Push kind0 from resource header offset+0 with byte size header+2 times16; loaders use allocated texture memory as destination.

### `func_0203c24c` → `SpriteFrame_QueuePaletteUpload`

- Definition: `src/main/func_0203c24c.c:4`. SHA-256 `216f49d7eb0dec34f39fa457281092785faaf1cecb0ed6fccaf8ffe1af50dd23`.
- Proof: Enqueues TransferQueue_Push kind1 from resource header offset+4 with byte size header+6 times16; loaders use allocated palette memory as destination.

### `func_0203c288` → `SpriteFrame_FreeRuntime`

- Definition: `src/main/func_0203c288.c:5`. SHA-256 `5e5b5cd2f6a95751f732e0c8d13b5a9c8a0d936515f2a1b4e55403ad3d3ad2d6`.
- Proof: Frees texture and palette allocations in runtime words1/2 via020a24f8/020a2738, then Mem_Free; paired with0203c1c8 by nadircursor runtime lifetime.

### `func_0203c504` → `SpriteFrame_DrawTransformed`

- Definition: `src/main/func_0203c504.c:24`. SHA-256 `eed9de52a9fa6aa60b49c93ed791dc0e7bc66c2b326969259bc5d86dc16b3fa8`.
- Proof: Finds frame ID in runtime layout table, applies scale/rotation, constructs flipped quad vertices and UVs, and submits each textured quad through ov000_01ffb8bc.

### `func_0203c8b0` → `SpriteResource_LoadArchiveIndexes`

- Definition: `src/main/func_0203c8b0.c:10`. SHA-256 `46112364edc1ec027722804b3197314d8a448680ad59c13396445e869f83c112`.
- Proof: Reads gUnitCgRomIndexPath and gUnitSstRomIndexPath through FileEntry_ReadBlocking into shared index pointers later used by0203d0f0.

### `func_0203c95c` → `SpriteResource_InitCache`

- Definition: `src/main/func_0203c95c.c:8`. SHA-256 `fb663dec81973d14e6c82c34b9f9588f436369aa7a24af692fbe2a4901fcfb01`.
- Proof: Clears the0x3dec cache, installs its three allocation callbacks and shared CG/SST archive indexes;0203d0f0 uses these exact fields.

### `func_0203c9ac` → `SpriteResource_StartAnimationTableRead`

- Definition: `src/main/func_0203c9ac.c:10`. SHA-256 `e6f17a143975782efdcd52b3c482f6415fe6d0c18ce9f5f723898130dcfdb6bd`.
- Proof: FileEntry_Open of gNaUnitAnimTablePath, allocation, and FileEntry_StartRead return a handle/buffer pair for0203ca24.

### `func_0203c9f0` → `SpriteResource_DecodeAnimationTable`

- Definition: `src/main/func_0203c9f0.c:8`. SHA-256 `c2bde19e7ec40548a882cc0563f21b165ee2e11ddcf19c2b7de9bf237c8a9bb5`.
- Proof: Allocates decompressed table from its header size and MI_UncompressLZ8 into cache+0x3dd4;0203cbb4 consults that table for available direction/layer combinations.

### `func_0203ca24` → `SpriteResource_FinishAnimationTableRead`

- Definition: `src/main/func_0203ca24.c:8`. SHA-256 `b67b44a56343cfecd32242439301a8f461a8e27f4ab0aba1d74581d713e09d37`.
- Proof: Waits on FileEntry_IsDone using task callback, closes file, decodes animation table through0203c9f0, frees temporary input buffer.

### `func_0203ca78` → `SpriteResource_InitCacheBlocking`

- Definition: `src/main/func_0203ca78.c:6`. SHA-256 `7f4d576e33e7c70b353bb8cce4cc8c9cfb0b84eb21526a1e5312e99c0448349f`.
- Proof: Runs cache initialization followed by file-slot wait, animation-table read, and blocking completion through0203ca24.

### `func_0203cb3c` → `SpriteResource_FreeCache`

- Definition: `src/main/func_0203cb3c.c:11`. SHA-256 `58d39e5300f7e0cb2f676b8180fa95e5a0ff8a8af3096312f04d29295eb29bf3`.
- Proof: Frees availability table and graphics buffers, releases cached animations through0203d78c, and destroys pending load requests.

### `func_0203cbb4` → `SpriteResource_HasAnimationLayer`

- Definition: `src/main/func_0203cbb4.c:8`. SHA-256 `061c47e0c4e1ff2e1caf14f1edcef12b840da3a9590403161c965cdb05d95c35`.
- Proof: Indexes decompressed animation availability table by resource and animation IDs and tests direction-bank/layer bit;0203dc74 marks missing entries -1.

### `func_0203cc04` → `SpriteResource_RetainAnimation`

- Definition: `src/main/func_0203cc04.c:11`. SHA-256 `79a5b3ba05d51dfafba0ce3ae0bbfd0b5a46834d2cfeb1c8003a4a13549cbe57`.
- Proof: Increments animation reference count, shared palette/frame-table references and each referenced cached graphics buffer; paired with0203d78c.

### `func_0203cc98` → `SpriteResource_PurgeUnusedGraphics`

- Definition: `src/main/func_0203cc98.c:11`. SHA-256 `a18d96fa5083ae1da50b20921dcdfaf3608191528b2670c1b7ebbc5614bf7d73`.
- Proof: Walks graphics cache list+0x3dc4 and frees marked transient graphics entries whose reference count is nonpositive.

### `func_0203cd18` → `SpriteResource_RequestFrameGraphics`

- Definition: `src/main/func_0203cd18.c:12`. SHA-256 `bb0d19cd2c68983b4bab2a1875eb0b5e33d3deaa9987178aabede714fa694a8a`.
- Proof: Finds/references transient cached frame graphics or allocates a pending request;0203d0f0 case2 reads/decompresses CG bytes then calls its completion callback.

### `func_0203ce04` → `SpriteResource_RequestAnimation`

- Definition: `src/main/func_0203ce04.c:16`. SHA-256 `e111a84ab5141b49b3be2182bc88a7314401262c91930897e456c8b367f63b17`.
- Proof: Retains cached per-direction/per-layer animation resources when found, otherwise appends requested animation ID to the pending resource load record.

### `func_0203cf54` → `SpriteResource_FindFreeGraphicsEntry`

- Definition: `src/main/func_0203cf54.c:5`. SHA-256 `066e5e320145eff08adce3c1e495c0ef5d70469dbb3c20913c9237086da03875`.
- Proof: Scans400 graphics-cache slots for null buffer;0203d0f0 fills returned entry with decompressed CG bytes and links it into+0x3dc4.

### `func_0203cfd8` → `SpriteResource_FindFreeAnimationEntry`

- Definition: `src/main/func_0203cfd8.c:4`. SHA-256 `6fa7f33b3519304b4de6cce46d23695d39dc9bc3aff4c976c59aa119eebc9f35`.
- Proof: Scans100 animation slots for null data;0203d0f0 fills returned entry with decoded16-byte animation commands and shared palette/frame-table references.

### `func_0203d00c` → `SpriteResource_FindFreePaletteEntry`

- Definition: `src/main/func_0203d00c.c:5`. SHA-256 `6663181dd3c4dcbc0e987aa5110cf5aa6ff91599e27b84529e4ae84dc457e2c4`.
- Proof: Scans46 palette slots for null data;0203d0f0 decodes SST entry0xf0 there and links it into+0x3dcc, consumed as palette data by0203e4e0.

### `func_0203d054` → `SpriteResource_AllocBuffer`

- Definition: `src/main/func_0203d054.c:7`. SHA-256 `0ebd2c7111cd901a58811b1e0c9e8eecd5a3d0c009529b9e44e639a8447a0a3c`.
- Proof: Attempts primary cache allocation callback and falls back to second callback on null;0203d08c and CG decompression use it for resource buffers.

### `func_0203d08c` → `SpriteResource_DecodeArchiveEntry`

- Definition: `src/main/func_0203d08c.c:7`. SHA-256 `8958530d45f6e90a4e0655925c784b352bb3002411e3786d4ea4c45832c47d0f`.
- Proof: Finds requested entry in supplied packed table through02042800/0204284c, allocates header-sized output and LZ-decompresses its payload.

### `func_0203d0f0` → `SpriteResource_UpdateLoads`

- Definition: `src/main/func_0203d0f0.c:58`. SHA-256 `96597312ce94f3d34b2bc8c53974fbcb0f40c2890c369cacc55469566f82e1b1`.
- Proof: Advances pending SST and CG reads, decodes animation/palette/frame-table entries, retains references and invokes request completion callbacks.

### `func_0203d78c` → `SpriteResource_ReleaseAnimation`

- Definition: `src/main/func_0203d78c.c:20`. SHA-256 `8f5c9ad657aec64f7d473736defd2532513df6dab50d32d7980e34133e2cade8`.
- Proof: Decrements shared palette/frame-table and referenced graphics counts, frees unreferenced buffers, then decrements/frees animation entry itself.

### `func_0203da7c` → `SpriteAnim_InitManager`

- Definition: `src/main/func_0203da7c.c:14`. SHA-256 `b497f8094e6251afb7a440865295e838683cae1882dc46739f51b9f3934bfeaf`.
- Proof: Clears0x5fcc manager including72 animation slots, installs SpriteResource cache pointer, texture/palette allocators and release callbacks.

### `func_0203db14` → `SpriteAnim_FreeManager`

- Definition: `src/main/func_0203db14.c:17`. SHA-256 `d1056b402aca852145e9d4dade132e04dd1b7fc7485354a6e1320c55f7839188`.
- Proof: Releases all animations from manager list, frees its texture/palette allocator state, conditionally resets global texture/palette allocators, returns resource cache.

### `func_0203db90` → `SpriteAnim_FindFree`

- Definition: `src/main/func_0203db90.c:10`. SHA-256 `76517f75db82699a48edf6423b289c4f7786c77327bc7167a4a29b57f61002dd`.
- Proof: Scans72 slots of0x154 bytes for an unset allocation flag0x8000;0203dc74 initializes returned slot and sets this flag.

### `func_0203dbc4` → `SpriteAnim_GetLayerResourceIds`

- Definition: `src/main/func_0203dbc4.c:5`. SHA-256 `406bfbd3268062580427e92c02c9315f88f9d20ea8a033baaf6e13d58c741ded`.
- Proof: Returns layer override resource/animation IDs at+0x5c/+0x5e or the animation default IDs+0x148/+0x14a when override is0xffff.

### `func_0203dc74` → `SpriteAnim_Create`

- Definition: `src/main/func_0203dc74.c:26`. SHA-256 `fba41551ec38cbcf8d411242ad23e971861d3e5ef8cc594ebabed4537aad2b7b`.
- Proof: Allocates/clears0x154 slot, sets allocated/visible flags and resource IDs, builds availability map, initializes four layers and requests animation resources.

### `func_0203e100` → `SpriteAnim_ReleaseLayer`

- Definition: `src/main/func_0203e100.c:51`. SHA-256 `ae0d9141ada54ca4c6624128ac93dc2b0254c6caa946237126f911c5ff6b4f86`.
- Proof: Releases both direction-bank resource references for a layer and its texture/palette allocations, including pending request ownership.

### `func_0203e398` → `SpriteAnim_Release`

- Definition: `src/main/func_0203e398.c:17`. SHA-256 `cce3be6d2d5040728b8949bb6d5fd1b1952586ff06137fed0ffe1712b559c1d1`.
- Proof: Decrements animation reference count; when zero removes from manager list, releases four layers, and clears0x154-byte slot.

### `func_0203e404` → `SpriteAnim_OnFrameGraphicsLoaded`

- Definition: `src/main/func_0203e404.c:21`. SHA-256 `cedafd78e66dd4634f7e861514f9a7daa53e450f162325077888110431c971a2`.
- Proof: Completion callback assigned by0203e4e0 and invoked by0203d0f0; clears matching outstanding graphics-request pointers across manager animation layers.

### `func_0203e460` → `SpriteAnim_GetPaletteSize`

- Definition: `src/main/func_0203e460.c:3`. SHA-256 `3961fac89e354d2a58cf5c2d1a3b33bcd6a1cea06d4cf7e5fa5d71abdc66cc34`.
- Proof: Maps animation texture kind0/1/2 to palette byte sizes0x40/0x10/0x100;0203e4e0 uses result for palette allocation and upload byte count.

### `func_0203e49c` → `SpriteAnimLayer_QueueTextureUpload`

- Definition: `src/main/func_0203e49c.c:14`. SHA-256 `80f60ff88af18502732f9a0a15f96121c249b8038cff8db42eee10112733573c`.
- Proof: Submits texture destination/source/size through0208364c kind0 when source exists; failed queueing sets layer waiting bit0x10.

### `func_0203e4e0` → `SpriteAnimLayer_Update`

- Definition: `src/main/func_0203e4e0.c:92`. SHA-256 `8e90214d558835b9c7a244253d26c3028667869eb1b4253b3fe941c718df4acc`.
- Proof: Advances16-byte animation commands and durations, resolves frame graphics, allocates/uploads texture and palette bytes, returns changed/end/loop result bits.

### `func_0203eb80` → `SpriteAnim_QueueTextureUploads`

- Definition: `src/main/func_0203eb80.c:10`. SHA-256 `6c428e15c4aaef1c7607e809c29e1b48b2add87ca125511ef61013972f47e28f`.
- Proof: Calls0203e49c for each active0x44-byte layer and aggregates result; manager-level0203ebc8 traverses animation list.

### `func_0203ebc8` → `SpriteAnim_QueueAllTextureUploads`

- Definition: `src/main/func_0203ebc8.c:14`. SHA-256 `f984130d262e1dda3bb364726a1fe48aadad974ba0939fe479a7b9e302a3a5da`.
- Proof: Traverses manager list+0x5fa4 calling0203eb80 on every animation.

### `func_0203ebf4` → `SpriteAnim_IsLooping`

- Definition: `src/main/func_0203ebf4.c:8`. SHA-256 `bd02a987cc0215b34171cfbf86b9b77d23c95aef73a94f0560c1ed6debd7bfc9`.
- Proof: Reads animation flag0x400, which0203e4e0 uses to wrap command index to zero at animation end.

### `func_0203ec08` → `SpriteAnim_IsPaused`

- Definition: `src/main/func_0203ec08.c:8`. SHA-256 `cd5814a64980811f6099279daf0e535f0e204f11b026517c31db3b8d963d9c72`.
- Proof: Reads animation flag0x200, which0203e4e0 tests before incrementing frame duration counters.

### `func_0203ec1c` → `SpriteAnim_IsFinished`

- Definition: `src/main/func_0203ec1c.c:8`. SHA-256 `4e713e13e5790e13d47c1b781319c72a3e97be939bd969bb1afb27a647f60a3d`.
- Proof: Reads animation flag0x80 set by0203eef4 only when every active layer returns end result2 from0203e4e0.

### `func_0203edb4` → `SpriteAnim_ArePaletteUpdatesEnabled`

- Definition: `src/main/func_0203edb4.c:3`. SHA-256 `edb73065a24db483d05b3a3f44ef3138bef4afcc046e26615c310237e684e76f`.
- Proof: Returns inverse of animation flag0x20000;0203e4e0 uses that flag to suppress changed-palette upload.

### `func_0203edc8` → `SpriteAnim_SetPaletteUpdatesEnabled`

- Definition: `src/main/func_0203edc8.c:5`. SHA-256 `c94d48c85e6afe701b6719ce8d6c7985a096c7ca523c06f00f72b1d27bb35249`.
- Proof: Returns previous palette-update state through0203edb4 and sets/clears inverse flag0x20000 used by0203e4e0.

### `func_0203edf0` → `SpriteAnim_GetPaletteAddress`

- Definition: `src/main/func_0203edf0.c:3`. SHA-256 `94f5306d9cb03f6b0fdb6a1476c766e9d98ce922252e6ef5c7a6d961b66e4102`.
- Proof: Returns first-layer palette destination+0x4c;020400a0 forwards same field to textured-quad palette-address packing in ov000_01ffb8bc.

### `func_0203edf8` → `SpriteAnim_GetPaletteData`

- Definition: `src/main/func_0203edf8.c:27`. SHA-256 `7478dd142ba9e8357a40b0894dda6d9485541d8e333032f3d52bb5409613060b`.
- Proof: Returns current palette byte size and writes pointer from shared palette buffer plus command-selected palette and layer palette-offset.

### `func_0203eef4` → `SpriteAnim_Update`

- Definition: `src/main/func_0203eef4.c:38`. SHA-256 `bde6f764efb694fed09fe718b9eeb5620cf216af072eea70873adc361e43f5f9`.
- Proof: Resolves direction-bank layer resources, updates each active layer through0203e4e0, records direction/frame change and aggregate finished flags.

### `func_0203f180` → `SpriteAnim_UpdateAll`

- Definition: `src/main/func_0203f180.c:17`. SHA-256 `e7e237432cf7147f314934686037c6e9178752c69fba4ee11b6ed925cc68797a`.
- Proof: Updates every animation in manager list unless manager pause flag1 is set, then rotates list head to tail.

### `func_0203f1f0` → `SpriteAnim_SetDirection`

- Definition: `src/main/func_0203f1f0.c:23`. SHA-256 `fe39bf01ffba741d2fc245351505f0ee7104c1665934b8705471bb58a3345e3e`.
- Proof: Selects direction parity resource bank, reinitializes active layer counters/palette state, sets requested direction+0x143 and clears change/end flags.

### `func_0203f2c0` → `SpriteAnim_SetLayerPaused`

- Definition: `src/main/func_0203f2c0.c:5`. SHA-256 `9ff01ab15fbab9abb80d347e1b9d745c29836bdd8e0e821258532b7dccba06fd`.
- Proof: Sets layer flag1;0203e4e0 tests it alongside animation pause flag0x200 before advancing layer frame counters.

### `func_0203f318` → `SpriteAnim_SetLayerPaletteOffset`

- Definition: `src/main/func_0203f318.c:3`. SHA-256 `e99673931e1a3fe9014826575eecc25e8d0fd10c2d5adca248a44733d3cc81cb`.
- Proof: Writes layer+0x2b palette offset and invalidates loaded-palette index+0x2a;0203e4e0 adds it to command palette index and data offset.

### `func_0203f330` → `SpriteAnim_SetPaused`

- Definition: `src/main/func_0203f330.c:5`. SHA-256 `3a668c37b614c3d2ad2eda0330360119b2bb9dc0ba8e5082ca78d2e725da611e`.
- Proof: Sets/clears animation flag0x200, directly consumed by0203e4e0 to prevent duration advancement.

### `func_0203f350` → `SpriteAnim_TrySetFrame`

- Definition: `src/main/func_0203f350.c:15`. SHA-256 `109f2b732cc1e4725d61fd1c172f76d809aa3ec6bbf9315631dfdff97280c9bb`.
- Proof: Sets command index/pointer and duration counters for requested frame/direction; SpriteAnim_SetFrame retries direction0 when this returns false.

### `func_0203f468` → `SpriteInstance_Init`

- Definition: `src/main/func_0203f468.c:10`. SHA-256 `aaab741d39d9f8dd701f23a3c9ff143e894a4bc9efb216cbf632dd67ea0d8a90`.
- Proof: Clears0x54-byte linked render instance, enables rendering, sets unit scale, alpha31, color0x7fff and invalid screen position; UnitActor constructor embeds it at+0x1c.

### `func_0203f708` → `SpriteAnimLayer_Draw`

- Definition: `src/main/func_0203f708.c:28`. SHA-256 `d1b5c45a9b6268230d56a26ebe6434ba0d4ca23c102d506e21064bde305b6b54`.
- Proof: Draws one animation layer as textured quads using instance alpha, color, pivot, scale, rotation, per-layer flip and palette address.

### `func_02040054` → `SpriteAnim_IsDrawable`

- Definition: `src/main/func_02040054.c:3`. SHA-256 `8d12909a379165d75e0142ad22671526eba24151bef84200ecb513bff74296f1`.
- Proof: Requires linked render-instance list+0x150 and visible animation flag1;020400a0 returns without drawing when false.

### `func_020400a0` → `SpriteAnim_Draw`

- Definition: `src/main/func_020400a0.c:25`. SHA-256 `63a447ce4ec2885fee592939be9ffdd862c2612940cf501d50511b682aec4264`.
- Proof: Traverses linked SpriteInstance records and active animation layers, applies instance transform/alpha/color and submits each through0203f708.

### `func_02040434` → `SpriteAnim_DrawAll`

- Definition: `src/main/func_02040434.c:16`. SHA-256 `c89d920c70fe952678ded7c2d79a2764a11009a834b09e6957c554ad5031446a`.
- Proof: Traverses manager animations directly or sorts their instance-derived draw order, then calls020400a0 for each.

## Verification and exclusions

- `python3 tools/rename.py check build/research/names/naming-pass1/render_extra_01_out.tsv` returned **60 valid,0 refused**.
- All60 old IDs were checked against `tools/renames.txt` and first-column symbols in completed/queued `*_out.tsv`, extras and verified tables. They are new proposals; mentions of a function in another row's prose evidence do not represent an existing rename.
- `render_extra_01_unresolved.tsv` preserves unclassified flags, callbacks, opcode8, matrix ownership, wrapper distinctions and additional verified setters excluded by the60-row cap. No source code or build was changed or run.


# VM/EventScript discovery pass02

60 new supported symbols: 57 functions and three globals, all five-column `fix` proposals in `vm_extra_02_out.tsv`. This pass does not repeat VM60 pass01 or the scoped patch. Only build research artifacts were written; no source/configuration/tools/docs edits, git mutations or builds. Current source names were resolved against the naming worktree configuration while reading the actual matched C. Old IDs in this report preserve their stable ROM addresses.

## Evidence and exclusions

Every proposed function body was read. Actual callees, queue consumers, event scheduler, typed VM setup, sound-player lifecycle, stream volume update, and original ROM callback tables establish the roles. The two bytecode systems remain separate. Several matched C extern declarations omit parameters or return types used by the original ABI; for those cases direct ARM ROM disassembly resolved argument/result propagation rather than accepting the C declaration as a complete contract. Relevant sequences are saved in `vm_extra_02_disasm.txt`.

The proposals were checked against current naming-worktree symbols, shared types and 31 completed/queued verification tables found recursively under build/research/names and docs/research/names, including SDK, renderer, resource-data, landing and VM pass01 outputs. No missing original, duplicate target, current-name collision or completed/queued accepted-original overlap was found. Inputs, dropped rows and unresolved leads are not treated as already accepted names. `vm_extra_02_validation.json` records the table list and proposal digest.

## Saved queue, task completion and battle RNG

`020991a8` reads task+8 context, follows context+0 optional parent, marks parent+0xc completion byte, frees context and clears task+8. All its concrete derived-task callers check for a null context before progressing. `02099128` (now EventScript_CreateTask) is the inverse ownership setup: it installs context+0 parent and +4 task, clears parent+0xc and stores the child task at parent+8. This supports EventScript_FinalizeTaskContext, without claiming that this helper itself kills its scheduler task: some callers explicitly Task_Kill afterward, while parent wait-state19 kills completed children.

The saved event state begins at SaveData_GetMainBlock()+0x2674 (`020d3a48`). It includes the count at+7 and six s16 script indices at+8. Existing EventScript_Enqueue appends there. `02091074` actually passes the front index from `020d3aec` to EventScript_Start, waits for the manager primary task to disappear, calls `020d3aa4` to shift/pop and uses count `020d3afc` to choose further queue processing. `020d3b0c` clears count and all twelve queue bytes. The leading saved u16 is a different, still-unproved progression value; SaveData_GetEventState claims the event-state subblock, not a campaign or roster meaning for that field.

Battle RNG `0206f264` advances state at battle+0xc944 with its stored multiplier/addend and returns state>>16 as u16. Battle initializer `0206f4f4` allocates0xc950 bytes, seeds+0xc944 from0x027ffc3c and installs multiplier0x5d588b65 at+0xc948 and addend0x269ec3 at+0xc94c. Its literal battle/actor resources and gBattleControl ownership independently establish the battle context. BattleCalc_DispatchNative is a concrete caller. Without a battle, it returns shared Rand_NextU32(0), truncated to u16 by the function's return type. No uniform distribution claim is made.

## Event resource lifecycle

`02093570` loads five actual archive indices: event/rom/ev_all_rom.idx; localized event/rom/ev_msg%d_rom.idx; event/rom/btscr_all_rom.idx; sound/event/event_midi_rom.idx; sound/event/event_se_rom.idx. Their current named path symbols were independently checked against NUL-terminated ROM bytes for the key paths. Generic helper020a3f8c mode1 returns FileEntry_OpenAndRead; the FileEntry body allocates its buffer at entry+0x10 and starts reading. `02093624` therefore finishes index loads by replacing each stored FileEntry with its buffer and closing the entry, not by freeing the buffer. `02093694` frees/reloads the localized message index synchronously. These operations establish gEventArchiveIndices and the MIDI/SE index getters.

`02093964` releases previous resources, reads an ev_all.pak entry into owned memory, optionally reads btscr_all.pak into separate memory, then invokes `02093738`. That helper resolves offsets inside the loaded event block, loads language-specific ev_msg%d.pak, and creates a typed ScriptVm for an available btscr program with0x200 runtime stack words and callback02100e34. `020938d0` frees event/message/program allocations, destroys the optional VM and resets the pointer slots. `020936f8` initializes the resource state and its unloaded sentinels; notably the original initializer does not assign every word the same sentinel, and no logic was normalized.

This establishes gEventResources and EventScript_GetVm. `02093bec` returns the event section subsequently used as a relative script-offset table by EventScript_Start and the queue-restoration command. The other derived sections were not all given semantic accessor names merely because their order is visible.

Useful field views for a later scoped pass:

| Object | Field | Supported meaning |
| --- | --- | --- |
| gEventArchiveIndices | five words0..4 | event, localized message, btscr, MIDI and SE index entries; pending handles first, buffers after finish |
| gEventResources | +0 | owned event-pack payload |
| gEventResources | +4 | owned localized message payload |
| gEventResources | +8 | owned optional btscr typed-VM program |
| gEventResources | +0xc | derived event section from header word2; meaning unresolved |
| gEventResources | +0x10 | script offset table from event header word3 |
| gEventResources | +0x14 | localized message data used by02085078 |
| gEventResources | +0x18 | section derived from event header word1; meaning unresolved, corresponding02085078 parameter is unused |
| gEventResources | +0x1c | typed ScriptVm pointer, -1 sentinel |
| gEventResources | +0x20 | selected event resource ID, broader gameplay meaning unresolved |

Do not merge these resource records with per-task packed event contexts or typed VM structs.

## Event typed-VM callback and call command

`02100e34` is installed only through the event resource VM binder examined here. It handles native0x4000 by reading two typed arguments and native0x4001 by reading five typed arguments, writing the VM integer result register, then delegates other native IDs to020cceb0. Its module is EventScript_DispatchVmNative. The operation of its unknown gameplay service callees is not invented from the two native IDs.

Packed command `0209e468` first checks EventScript_GetVm against -1, resolves two optional unit selectors, decodes three signed16 arguments, pushes the argument list and calls the selected typed VM function with preservation. ROM instructions0209e528 and0209e52c call ScriptVm_CallFunction and020918a4 back to back with r0 untouched. The command saves the actual result, despite its draft C declaring the former call void and the setter without an explicit argument. This is a call adapter between two distinct interpreters, not the battle-calculation owner callback.

## Event audio ownership and commands

`0209178c/0209179c` write/read indexed sound-player pointers in the shared event state. Actual callers establish slot0 MIDI, slot1 event SE, slot2 the auxiliary cloned SE player. The event scheduler wait-state37 polls the player load through02042268; after an SE load it creates the auxiliary player via020425c8. That clone helper copies the loaded0x94-byte player data to another sound-player slot and installs its own handle. These pointers are not ScriptVm values or event thread tasks.

`02098ea4` loads a MIDI archive entry from literal sound/event/event_midi.pak using index02093c4c. Its matched C says void, but the ROM passes the returned pointer from0204222c straight back to its caller, and packed handler0209d02c tests/saves r0 as the event MIDI player. `02098edc` releases the selected player through020423a0 and clears the event slot; releasing SE slot1 additionally releases clone slot2 through02042630. `02098f2c` stops an existing selected player via02042588 and reports existence. ROM02042588 explicitly supplies r1=0 to the handle-stop call, zeroes player volume and fade fields, and tail-calls0201b458. Its handle stop reaches0201b894/0201ba20. This establishes stop, separate from unloading the player's allocation.

`02098db0` formats literal strm/bgm%02d.bin and invokes stream start02020b68, then immediate volume wrapper02020edc. Directly read02020b68 opens the stream file, configures two streamed sound channels and starts their timer, setting active byte021277e7. Stop helper02020928 stops timer/channels, clears that byte and closes the stream file. `02020f74` is AudioStream_IsActive; `02091b04` is the event-audio forwarding wrapper.

Stream percentage fading is separate from SndPlayer fading. `02020ef0` scales the requested percent by1270000/100, clamps to0..1270000 and either installs it immediately or stores remaining/total duration, initial and target volume. `02020d9c` interpolates on active updates and applies changed volume to channels via02009c30 using divisor10000. Immediate setter02020edc passes duration0. Existing AudioStream_GetVolumePercent reads the same current volume. Proposed AudioStream names claim this concrete stream implementation, not an SDK identity.

Supported stream fields for later local naming:

- data_021277e7: active flag.
- data_021277ac: remaining fade duration; a0: total fade duration; a8: starting volume; a4: target volume.
- data_021277b4: current scaled stream volume; b0: last applied scaled volume.
- data_021277e6: separate refill/transition countdown remains unrenamed; its intended pause/stop API contract requires the refill and scheduler protocol.

Every accepted audio Op wrapper was read and its ROM table entry checked. PlayStream decodes stream/default selection plus volume; FadeStreamVolume decodes u16 duration/u8 target and scheduler state39 waits for the observed percent. MIDI load/unload/start/fade use event slot0. StartMidi sets full volume then starts sequence0. SE load uses event_se.pak and state37; unload frees slot1 plus clone2; PlaySoundEffect selects a sequence on slot1; fading applies duration/percent to slot1 and enters frame-wait18. PlayMenuEffect directly invokes the independently established menu archive wrapper. No MIDI instrument/channel roles or soundtrack names were guessed.

## Value query table, return accumulator and branches

ROM data0211b8e0 contains36 callback pointers, exactly the bound0..0x23 used by `02113414`. Three packed handlers are its actual direct callers: `0209e36c` supplies selector plus one u16 argument, `0209cd60` plus two u16 arguments and `0209d230` plus three. Unused arguments are explicitly zero. Unary/Binary/Ternary in the names describe the actual encoded argument count, not opcode numbers. Each ROM call to02113414 is followed by020918a4 without r0 being changed, proving the returned value is saved even where matched C declarations omit the propagation.

`020918a4` stores r0 at shared event state0212eed0+0x10; `02091894` reads that word. It is EventScript_SetResult/GetResult. It is distinct from typed VM+0x208 integer and+0x20c float result registers and distinct from a packed event task's instruction offset at that task context+0x10. Three different objects share offsets; their fields must not be conflated.

The table's callback0 at02113720 is a register-preserving ROM tail branch to SaveData_GetByteVariable; callback13 at0211392c saves its input, calls Text_SetPrimaryArgument with that input and returns the saved value. Callback20 at02113a58 obtains a saved byte, sets the text argument from it and returns it. These accepted adapter names describe all side effects. The remaining table slots were not assigned guessed stat/status/gameplay names.

`0211344c` is a signed integer comparison helper called by packed branch0209e3a0, not the typed arithmetic VM. Its control flags decode as follows (no flag-number API names are proposed): both direction bits set rejects; greater direction plus inclusive bit means >=, greater alone means >; less direction plus inclusive means <=, less alone means <; no direction plus equality means ==, otherwise !=. `0209e3a0` reads EventScript_GetResult, compares a decoded32-bit constant and adds a signed16 relative displacement on match. Dispatcher then adds the normal command length.

`0209dfb0` compares a SaveData flag with the boolean polarity encoded in the high bit of its u16 selector and conditionally adds a signed16 displacement. This directly supports OpBranchOnSaveFlag without inferring the meaning of any saved flag index.

## Unit actor command adapters

`0209f8f0` resolves the unit selector into packed event context+8 and returns scheduler state28. The scheduler polls UnitActor_IsQueueEmptyByUnit for a nonzero unit, or all unit actor queues for zero. It therefore waits for the actor command queue, not just an animation frame or a unit action flag.

`0209ed88` passes a resolved unit and normalized boolean to UnitActor_SetVisibleByUnit. That wrapper finds the actor and calls UnitActor_SetVisible, which sets/clears actor+0x2c bit0. Independent renderer020400a0 tests render instance+0x10 bit0 before drawing; actor render instance begins at+0x1c. This is the established visibility bit. It is separate from the unrelated palette-upload flag discussed in earlier B evidence.

## Remaining leads and verification limits

`vm_extra_02_unresolved.tsv` preserves both supported next-pass targets excluded by the60 cap and specific semantic gaps for anonymous builtins, packed commands, event resource sections and unit/state flags. No numeric-opcode placeholders or magic-offset symbol names were added to increase count. Name-entry wrappers are concrete next-pass leads; their overlay ownership still needs the complete caller/flag audit before proposing the shared flag.

The proposal table contains only verified names. Some evidence describes narrower roles than a full future public struct definition; do not generalize a local view across adjacent records. The integrator owns application, matching checks and the original-ROM SHA1 gate. Completion here means only this60-symbol discovery group is ready for semantic review; the all-names campaign remains ongoing.


# Additional SDK names: bounded pass 03

60 additional functions: 60 keep, 0 fix, 0 drop. `python3 tools/rename.py check build/research/names/naming-pass1/sdk_extra_03_out.tsv` reports `60 valid, 0 refused`. Both original/final names were checked against tools/renames.txt and all completed/in-progress out/verified TSVs, including render and VM batches: no overlap. No new global names are proposed. Source/config/docs files, git state and build state were not modified.

## Implementation and ABI evidence

Every current matched C/preserved assembly body was read and compared to its exact SDK implementation. Direct call sites or callback-table installation verify argument order. Two easily confused functions are established precisely: func_02004fa8 copies 32 bytes to 0x04000360 and is G3X_SetFogTable; func_0200513c writes BG0 horizontal offset and is G3X_SetHOffset.

- [gxdma.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxdma.h) defines the exact inline DMA choices: 16-bit copy uses DMA only above 28 bytes; 32-bit copy uses DMA only above 48 bytes; asynchronous copy uses DMA whenever enabled and otherwise CPU copy; wait ignores the disabled DMA ID. All matching transfer wrappers reproduce these conditions.
- [gxasm.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxasm.h) defines GX_SendFifo36B as MI_Copy36B, establishing the helper used by G3_MultTransMtx33. GXi_NopClearFifo128_ performs 32 four-word stores at a fixed FIFO address: 128 words, not 128 bytes.
- [GX_State/GX_VRAMCnt_](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxstate.h) establishes the four extended-palette member indices 7, 8, 11 and 12. The public GX_SetBankFor* wrappers inline GxSetBankFor* and register-control helpers in the production SDK build; matched C has the same old-bank-to-LCDC bookkeeping and palette enable/control writes.
- Texture loading preserves the SDK split-bank behavior: first segment uses synchronous copy, final segment asynchronous copy; begin/end save and restore selected banks. Clear-image depth uses the chosen base plus 0x20000, including the special depth-only base bias.

## Actual indirect transfer caller

Several loaders have no direct symbolic C caller because an ITCM dispatcher calls them through data_0211a18c. `src/itcm/func_01ff94dc.c` declares `typedef void (*Fn)(u32, u32, u32);`, selects `data_0211a18c[s->idx]`, flushes the source range and invokes `fn(s->a, s->b, s->c)`. Relocations identify each SDK target pointer, and existing build/arm9.bin confirms the table entries. This establishes the source/offset/size call ABI rather than inferring names from address order.

| Index among first 32 entries | ROM function pointer | Matched target |
| ---: | --- | --- |
| 4 | 0x20058e0 | GX_LoadBG0Char |
| 5 | 0x20059a0 | GX_LoadBG1Char |
| 6 | 0x2005a60 | GX_LoadBG2Char |
| 7 | 0x2005b20 | GX_LoadBG3Char |
| 8 | 0x20055e0 | GX_LoadBG0Scr |
| 9 | 0x20056a0 | GX_LoadBG1Scr |
| 10 | 0x2005760 | GX_LoadBG2Scr |
| 11 | 0x2005820 | GX_LoadBG3Scr |
| 14 | 0x20053d4 | GX_LoadOBJPltt |
| 15 | 0x2005328 | GX_LoadBGPltt |
| 18 | 0x2005484 | GX_LoadOAM |
| 19 | 0x2005530 | GX_LoadOBJ |
| 21 | 0x2005a00 | GXS_LoadBG1Char |
| 23 | 0x2005b80 | GXS_LoadBG3Char |
| 25 | 0x2005700 | GXS_LoadBG1Scr |
| 31 | 0x200537c | GXS_LoadBGPltt |

## Per-function evidence

### func_02004a18 → G2_GetBG3CharPtr

No-argument BG3 character getter checks tiled/bitmap mode and computes the main character-memory offset exactly as SDK gx_bgcnt.c.

- Local body: `src/main/func_02004a18.c`.
- SDK implementation: [G2_GetBG3CharPtr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_bgcnt.c#L233).
- Caller: `src/main/func_02005b20.c:8`: `u32 base = func_02004a18();`.

### func_02004ab8 → G2x_SetBGyAffine_

Register-address/matrix/centerX/centerY/x/y parameters pack affine coefficients and transformed offsets exactly as SDK g2.c.

- Local body: `src/main/func_02004ab8.c`.
- SDK implementation: [G2x_SetBGyAffine_](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g2.c#L6).
- Caller: `src/itcm/func_01ff95cc.c:99`: `func_02004ab8(0x4000030, g->buf, g->s24, g->s26, g->s28, g->s2a);`.

### func_02004c1c → G3_MultTransMtx33

Matrix/translation pointers emit MULT_4x3 opcode, nine matrix words and three translation components in SDK order.

- Local body: `src/main/func_02004c1c.c`.
- SDK implementation: [G3_MultTransMtx33](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3imm.c#L53).
- Caller: `src/ov000/func_ov000_01ffbfac.c:123`: `func_02004c1c(a1, q);`.
- Caller: `src/ov000/func_ov000_01ffbbf8.c:116`: `func_02004c1c(a1, q);`.

### func_02004c58 → G3X_Init

No-argument geometry initializer clears FIFO/status/display registers, initializes matrix stacks and tables, and installs default polygon/texture state.

- Local body: `src/main/func_02004c58.c`.
- SDK implementation: [G3X_Init](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3x.c#L16).
- Caller: `src/main/func_0201d794.c:14`: `func_02004c58();`.

### func_02004d64 → G3X_Reset

No-argument geometry reset waits for idle, clears overflow flags, resets stacks and installs default polygon/texture state.

- Local body: `src/main/func_02004d64.c`.
- SDK implementation: [G3X_Reset](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3x.c#L63).
- Caller: `src/main/main.c:40`: `func_02004d64();`.

### func_02004dd0 → G3X_ClearFifo

No-argument wrapper writes 128 no-op words through the SDK FIFO helper and waits for geometry idle.

- Local body: `src/main/func_02004dd0.c`.
- SDK implementation: [G3X_ClearFifo](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3x.c#L96).
- Caller: `src/main/func_02004c58.c:9`: `func_02004dd0();`.

### func_02004df8 → G3X_InitMtxStack

No-argument routine waits for stack levels, resets texture/projection/position-vector matrices and pops saved stack depths.

- Local body: `src/main/func_02004df8.c`.
- SDK implementation: [G3X_InitMtxStack](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3x.c#L104).
- Caller: `src/main/func_02004c58.c:23`: `func_02004df8();`.

### func_02004e90 → G3X_ResetMtxStack

No-argument routine resets matrix stacks while preserving the current projection matrix, exactly matching SDK g3x.c.

- Local body: `src/main/func_02004e90.c`.
- SDK implementation: [G3X_ResetMtxStack](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3x.c#L137).
- Caller: `src/main/func_02004d64.c:12`: `func_02004e90();`.

### func_02004f20 → G3X_SetFog

Enable/mode/slope/offset arguments program fog offset and display-control fog bits or disable fog.

- Local body: `src/main/func_02004f20.c`.
- SDK implementation: [G3X_SetFog](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3x.c#L169).
- Caller: `src/main/func_0201d794.c:19`: `func_02004f20(1, 0, 10, 0x7fff);`.

### func_02004fa8 → G3X_SetFogTable

One table pointer copies exactly 32 bytes to fog table address 0x04000360, matching SDK g3x.c.

- Local body: `src/main/func_02004fa8.c`.
- SDK implementation: [G3X_SetFogTable](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3x.c#L222).
- Caller: `src/main/Fog_UpdateParameters.c:70`: `func_02004fa8(data_021315f0);`.
- Caller: `src/main/func_020d6f44.c:23`: `func_02004fa8(data_02131610);`.

### func_02004fbc → G3X_SetToonTable

One table pointer copies 64 bytes of halfword colors into toon table address 0x04000380.

- Local body: `src/main/func_02004fbc.c`.
- SDK implementation: [G3X_SetToonTable](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3x.c#L228).
- Caller: `src/ov000/func_ov000_01ffb390.c:24`: `func_02004fbc(data_027e1134);`.

### func_02004ffc → G3X_InitTable

No-argument routine clears edge/fog/toon memory using SDK DMA fallback and writes 32 zero shininess words.

- Local body: `src/main/func_02004ffc.c`.
- SDK implementation: [G3X_InitTable](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3x.c#L251).
- Caller: `src/main/func_02004c58.c:30`: `func_02004ffc();`.

### func_0200509c → G3X_GetMtxStackLevelPV

One output pointer receives the position/vector stack level from GXSTAT, returning -1 while stack status is busy.

- Local body: `src/main/func_0200509c.c`.
- SDK implementation: [G3X_GetMtxStackLevelPV](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3x.c#L268).
- Caller: `src/main/func_02004df8.c:11`: `while (func_0200509c(&b) != 0) {`.
- Caller: `src/main/func_02004e90.c:12`: `while (func_0200509c(&b) != 0) {`.

### func_020050cc → G3X_GetMtxStackLevelPJ

One output pointer receives the projection stack level from GXSTAT, returning -1 while stack status is busy.

- Local body: `src/main/func_020050cc.c`.
- SDK implementation: [G3X_GetMtxStackLevelPJ](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3x.c#L280).
- Caller: `src/main/func_02004df8.c:13`: `while (func_020050cc(&a) != 0) {`.
- Caller: `src/main/func_02004e90.c:14`: `while (func_020050cc(&a) != 0) {`.

### func_0200513c → G3X_SetHOffset

One horizontal offset argument writes the full BG0 offset register at 0x04000010, matching SDK g3x.c.

- Local body: `src/main/func_0200513c.c`.
- SDK implementation: [G3X_SetHOffset](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3x.c#L340).
- Caller: `src/main/func_0204a418.c:26`: `if (*(u32 *)(p + 0x80) != 0) func_0200513c(r);`.
- Caller: `src/main/func_0204a83c.c:11`: `func_0200513c(0);`.

### func_0200514c → GXi_NopClearFifo128_

One destination argument receives 32 non-incrementing four-zero-word stores, exactly matching SDK FIFO-clearing assembly.

- Local body: `src/main/func_0200514c.s`.
- SDK implementation: [GXi_NopClearFifo128_](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3x.c#L352).
- Caller: `src/main/func_02004dd0.c:7`: `func_0200514c(0x4000400);`.

### func_020051e0 → G3i_PerspectiveW_

Eight arguments build a perspective matrix using an optional local output buffer and optionally load it in projection mode.

- Local body: `src/main/func_020051e0.c`.
- SDK implementation: [G3i_PerspectiveW_](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3_util.c#L28).
- Caller: `src/main/func_0201d794.c:23`: `func_020051e0(0x800, 0xddb, 0x1555, 0x1000, 0x190000, 0x1000, 1, func_0203c118());`.

### func_020052ec → G3_RotZ

Sine/cosine arguments stream the SDK Z-axis 3x3 rotation matrix to the geometry multiply register.

- Local body: `src/main/func_020052ec.c`.
- SDK implementation: [G3_RotZ](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/g3_util.c#L112).
- Caller: `src/main/func_0203f708.c:116`: `func_020052ec(data_02114774[i], data_02114774[i + 1]);`.
- Caller: `src/main/func_0203c3dc.c:29`: `func_020052ec(data_02114774[i], j, 0);`.

### func_02005328 → GX_LoadBGPltt

Source/offset/size copy targets main BG palette 0x05000000 with the SDK 16-bit DMA threshold/fallback.

- Local body: `src/main/func_02005328.c`.
- SDK implementation: [GX_LoadBGPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L10).
- Actual indirect caller: `src/itcm/func_01ff94dc.c` through data_0211a18c index 15, with three source/offset/size arguments.

### func_0200537c → GXS_LoadBGPltt

Source/offset/size copy targets sub BG palette 0x05000400 with the SDK 16-bit DMA threshold/fallback.

- Local body: `src/main/func_0200537c.c`.
- SDK implementation: [GXS_LoadBGPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L20).
- Caller: `src/main/func_02101df8.c:13`: `func_0200537c(o->f14, o->f18, o->f10);`.

### func_020053d4 → GX_LoadOBJPltt

Source/offset/size copy targets main OBJ palette 0x05000200 with the SDK 16-bit DMA threshold/fallback.

- Local body: `src/main/func_020053d4.c`.
- SDK implementation: [GX_LoadOBJPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L30).
- Actual indirect caller: `src/itcm/func_01ff94dc.c` through data_0211a18c index 14, with three source/offset/size arguments.

### func_02005484 → GX_LoadOAM

Source/offset/size copy targets main OAM 0x07000000 with the SDK 32-bit DMA threshold/fallback.

- Local body: `src/main/func_02005484.c`.
- SDK implementation: [GX_LoadOAM](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L50).
- Actual indirect caller: `src/itcm/func_01ff94dc.c` through data_0211a18c index 18, with three source/offset/size arguments.

### func_02005530 → GX_LoadOBJ

Source/offset/size copy targets main OBJ character VRAM 0x06400000 with the SDK 32-bit DMA threshold/fallback.

- Local body: `src/main/func_02005530.c`.
- SDK implementation: [GX_LoadOBJ](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L70).
- Actual indirect caller: `src/itcm/func_01ff94dc.c` through data_0211a18c index 19, with three source/offset/size arguments.

### func_020055e0 → GX_LoadBG0Scr

Source/offset/size copy uses the verified main BG0 screen pointer and the SDK halfword DMA fallback.

- Local body: `src/main/func_020055e0.c`.
- SDK implementation: [GX_LoadBG0Scr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L98).
- Actual indirect caller: `src/itcm/func_01ff94dc.c` through data_0211a18c index 8, with three source/offset/size arguments.

### func_020056a0 → GX_LoadBG1Scr

Source/offset/size copy uses the verified main BG1 screen pointer and the SDK halfword DMA fallback.

- Local body: `src/main/func_020056a0.c`.
- SDK implementation: [GX_LoadBG1Scr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L126).
- Actual indirect caller: `src/itcm/func_01ff94dc.c` through data_0211a18c index 9, with three source/offset/size arguments.

### func_02005700 → GXS_LoadBG1Scr

Source/offset/size copy uses the verified sub BG1 screen pointer and the SDK halfword DMA fallback.

- Local body: `src/main/func_02005700.c`.
- SDK implementation: [GXS_LoadBG1Scr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L140).
- Caller: `src/main/func_0210241c.c:23`: `func_02005700(o->f18, o->f1c, o->f14);`.

### func_02005760 → GX_LoadBG2Scr

Source/offset/size copy uses the verified main BG2 screen pointer and the SDK halfword DMA fallback.

- Local body: `src/main/func_02005760.c`.
- SDK implementation: [GX_LoadBG2Scr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L154).
- Caller: `src/main/func_020833bc.c:5`: `return func_02005760();`.

### func_02005820 → GX_LoadBG3Scr

Source/offset/size copy uses the verified main BG3 screen pointer and the SDK halfword DMA fallback.

- Local body: `src/main/func_02005820.c`.
- SDK implementation: [GX_LoadBG3Scr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L182).
- Caller: `src/itcm/func_01ff9394.c:17`: `func_02005820(a, b, c);`.
- Caller: `src/main/func_020e8508.c:23`: `func_02005820(h, 0, o->f1c);`.

### func_020058e0 → GX_LoadBG0Char

Source/offset/size copy uses the verified main BG0 character pointer and the SDK word DMA fallback.

- Local body: `src/main/func_020058e0.c`.
- SDK implementation: [GX_LoadBG0Char](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L210).
- Actual indirect caller: `src/itcm/func_01ff94dc.c` through data_0211a18c index 4, with three source/offset/size arguments.

### func_020059a0 → GX_LoadBG1Char

Source/offset/size copy uses the verified main BG1 character pointer and the SDK word DMA fallback.

- Local body: `src/main/func_020059a0.c`.
- SDK implementation: [GX_LoadBG1Char](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L238).
- Actual indirect caller: `src/itcm/func_01ff94dc.c` through data_0211a18c index 5, with three source/offset/size arguments.

### func_02005a00 → GXS_LoadBG1Char

Source/offset/size copy uses the verified sub BG1 character pointer and the SDK word DMA fallback.

- Local body: `src/main/func_02005a00.c`.
- SDK implementation: [GXS_LoadBG1Char](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L252).
- Caller: `src/main/func_020a9cec.c:54`: `func_02005a00(data_02130e10.f18 + 0x2000, data_02130e10.f1c << 5, 0x280);`.
- Caller: `src/main/func_021020b0.c:24`: `func_02005a00(o->f18, o->f1c, o->f14);`.

### func_02005a60 → GX_LoadBG2Char

Source/offset/size copy uses the verified main BG2 character pointer and the SDK word DMA fallback.

- Local body: `src/main/func_02005a60.c`.
- SDK implementation: [GX_LoadBG2Char](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L266).
- Actual indirect caller: `src/itcm/func_01ff94dc.c` through data_0211a18c index 6, with three source/offset/size arguments.

### func_02005b20 → GX_LoadBG3Char

Source/offset/size copy uses the verified main BG3 character pointer and the SDK word DMA fallback.

- Local body: `src/main/func_02005b20.c`.
- SDK implementation: [GX_LoadBG3Char](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L294).
- Actual indirect caller: `src/itcm/func_01ff94dc.c` through data_0211a18c index 7, with three source/offset/size arguments.

### func_02005b80 → GXS_LoadBG3Char

Source/offset/size copy uses the verified sub BG3 character pointer and the SDK word DMA fallback.

- Local body: `src/main/func_02005b80.c`.
- SDK implementation: [GXS_LoadBG3Char](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L308).
- Caller: `src/main/func_021020b0.c:30`: `func_02005b80(o->f18, o->f1c, o->f14);`.

### func_02005be0 → GX_BeginLoadBGExtPltt

No-argument setup resets main BG extended-palette bank, saves it and chooses LCDC block/slot bias for E/F/G.

- Local body: `src/main/func_02005be0.c`.
- SDK implementation: [GX_BeginLoadBGExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L326).
- Caller: `src/itcm/func_01ff942c.c:7`: `func_02005be0();`.

### func_02005c80 → GX_LoadBGExtPltt

Source/slot-address/size copy uses the saved main BG palette LCDC block minus slot bias with asynchronous DMA fallback.

- Local body: `src/main/func_02005c80.c`.
- SDK implementation: [GX_LoadBGExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L354).
- Caller: `src/itcm/func_01ff942c.c:8`: `func_02005c80(a, b, c);`.

### func_02005cf0 → GX_EndLoadBGExtPltt

No-argument completion waits for DMA, restores the main BG extended-palette bank and clears saved mapping state.

- Local body: `src/main/func_02005cf0.c`.
- SDK implementation: [GX_EndLoadBGExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L396).
- Caller: `src/itcm/func_01ff942c.c:9`: `func_02005cf0();`.

### func_02005d38 → GX_BeginLoadOBJExtPltt

No-argument setup resets main OBJ extended-palette bank and saves the F/G LCDC destination block.

- Local body: `src/main/func_02005d38.c`.
- SDK implementation: [GX_BeginLoadOBJExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L409).
- Caller: `src/itcm/func_01ff9400.c:7`: `func_02005d38();`.

### func_02005d80 → GX_LoadOBJExtPltt

Source/slot-address/size copy targets the saved main OBJ palette LCDC block with asynchronous DMA fallback.

- Local body: `src/main/func_02005d80.c`.
- SDK implementation: [GX_LoadOBJExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L430).
- Caller: `src/itcm/func_01ff9400.c:8`: `func_02005d80(a, b, c);`.

### func_02005dec → GX_EndLoadOBJExtPltt

No-argument completion waits for DMA, restores the main OBJ extended-palette bank and clears saved state.

- Local body: `src/main/func_02005dec.c`.
- SDK implementation: [GX_EndLoadOBJExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L444).
- Caller: `src/itcm/func_01ff9400.c:9`: `func_02005dec();`.

### func_02005e30 → GXS_BeginLoadBGExtPltt

No-argument setup saves the bank returned by sub BG extended-palette reset.

- Local body: `src/main/func_02005e30.c`.
- SDK implementation: [GXS_BeginLoadBGExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L455).
- Caller: `src/itcm/func_01ff9484.c:7`: `func_02005e30();`.

### func_02005e48 → GXS_LoadBGExtPltt

Source/slot-address/size copy targets LCDC VRAM H at 0x06898000 with asynchronous DMA fallback.

- Local body: `src/main/func_02005e48.c`.
- SDK implementation: [GXS_LoadBGExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L462).
- Caller: `src/itcm/func_01ff9484.c:8`: `func_02005e48(a, b, c);`.

### func_02005eac → GXS_EndLoadBGExtPltt

No-argument completion waits for DMA and restores the saved sub BG extended-palette bank.

- Local body: `src/main/func_02005eac.c`.
- SDK implementation: [GXS_EndLoadBGExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L478).
- Caller: `src/itcm/func_01ff9484.c:9`: `func_02005eac();`.

### func_02005eec → GXS_BeginLoadOBJExtPltt

No-argument setup saves the bank returned by sub OBJ extended-palette reset.

- Local body: `src/main/func_02005eec.c`.
- SDK implementation: [GXS_BeginLoadOBJExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L488).
- Caller: `src/itcm/func_01ff9458.c:7`: `func_02005eec();`.

### func_02005f04 → GXS_LoadOBJExtPltt

Source/slot-address/size copy targets LCDC VRAM I at 0x068a0000 with asynchronous DMA fallback.

- Local body: `src/main/func_02005f04.c`.
- SDK implementation: [GXS_LoadOBJExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L495).
- Caller: `src/itcm/func_01ff9458.c:8`: `func_02005f04(a, b, c);`.

### func_02005f68 → GXS_EndLoadOBJExtPltt

No-argument completion waits for DMA and restores the saved sub OBJ extended-palette bank.

- Local body: `src/main/func_02005f68.c`.
- SDK implementation: [GXS_EndLoadOBJExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c#L511).
- Caller: `src/itcm/func_01ff9458.c:9`: `func_02005f68();`.

### func_02005fa8 → GX_BeginLoadTex

No-argument setup resets texture banks and reads the SDK bank-to-LCDC table for two blocks and split size.

- Local body: `src/main/func_02005fa8.c`.
- SDK implementation: [GX_BeginLoadTex](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load3d.c#L114).
- Caller: `src/itcm/func_01ff92e4.c:8`: `func_02005fa8();`.

### func_02006004 → GX_LoadTex

Source/slot-address/size transfer handles contiguous or split texture banks, copying the first segment synchronously before the final async segment.

- Local body: `src/main/func_02006004.c`.
- SDK implementation: [GX_LoadTex](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load3d.c#L127).
- Caller: `src/itcm/func_01ff92e4.c:9`: `func_02006004(a, b, c);`.

### func_02006144 → GX_EndLoadTex

No-argument completion waits for DMA, restores texture bank selection and clears both LCDC blocks/split size.

- Local body: `src/main/func_02006144.c`.
- SDK implementation: [GX_EndLoadTex](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load3d.c#L161).
- Caller: `src/itcm/func_01ff92e4.c:10`: `func_02006144();`.

### func_02006190 → GX_BeginLoadTexPltt

No-argument setup resets texture palette bank and resolves its LCDC base through the SDK bank table.

- Local body: `src/main/func_02006190.c`.
- SDK implementation: [GX_BeginLoadTexPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load3d.c#L203).
- Caller: `src/itcm/func_01ff94b0.c:7`: `func_02006190();`.
- Caller: `src/itcm/func_01ff9310.c:9`: `func_02006190();`.
- Caller: `src/main/func_02087d20.c:56`: `func_02006190();`.

### func_020061c4 → GX_LoadTexPltt

Source/slot-address/size transfer copies into the saved texture palette LCDC block with asynchronous DMA fallback.

- Local body: `src/main/func_020061c4.c`.
- SDK implementation: [GX_LoadTexPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load3d.c#L213).
- Caller: `src/itcm/func_01ff9310.c:10`: `func_020061c4(a, b, c);`.
- Caller: `src/main/func_02087d20.c:57`: `func_020061c4(data_0212ead0, dst, n);`.

### func_02006230 → GX_EndLoadTexPltt

No-argument completion waits for DMA, restores texture palette bank selection and clears saved base/bank state.

- Local body: `src/main/func_02006230.c`.
- SDK implementation: [GX_EndLoadTexPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load3d.c#L226).
- Caller: `src/itcm/func_01ff94b0.c:9`: `func_02006230();`.
- Caller: `src/itcm/func_01ff9310.c:11`: `func_02006230();`.
- Caller: `src/main/func_02087d20.c:58`: `func_02006230();`.

### func_02006274 → GX_BeginLoadClearImage

No-argument setup resets clear-image banks and selects the SDK color/depth LCDC base including depth-only bank bias.

- Local body: `src/main/func_02006274.c`.
- SDK implementation: [GX_BeginLoadClearImage](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load3d.c#L238).
- Caller: `src/itcm/func_01ff9370.c:7`: `func_02006274();`.
- Caller: `src/itcm/func_01ff934c.c:7`: `func_02006274();`.

### func_02006304 → GX_LoadClearImageColor

Source/size transfer copies into the saved clear-image color base with asynchronous DMA fallback.

- Local body: `src/main/func_02006304.c`.
- SDK implementation: [GX_LoadClearImageColor](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load3d.c#L267).
- Caller: `src/itcm/func_01ff934c.c:8`: `func_02006304(a, c);`.

### func_0200636c → GX_LoadClearImageDepth

Source/size transfer copies into the saved clear-image base plus 0x20000 with asynchronous DMA fallback.

- Local body: `src/main/func_0200636c.c`.
- SDK implementation: [GX_LoadClearImageDepth](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load3d.c#L279).
- Caller: `src/itcm/func_01ff9370.c:8`: `func_0200636c(a, c);`.

### func_020063d8 → GX_EndLoadClearImage

No-argument completion waits for DMA, restores clear-image bank selection and clears saved bank/base state.

- Local body: `src/main/func_020063d8.c`.
- SDK implementation: [GX_EndLoadClearImage](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load3d.c#L294).
- Caller: `src/itcm/func_01ff9370.c:9`: `func_020063d8();`.
- Caller: `src/itcm/func_01ff934c.c:9`: `func_020063d8();`.

### func_02003b28 → GX_SetBankForBGExtPltt

Bank-mask argument updates actual GX state member 7, enables/maps main BG extended palettes in E/F/G and returns released banks to LCDC.

- Local body: `src/main/func_02003b28.c`.
- SDK implementation: [GX_SetBankForBGExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L787).
- Caller: `src/main/func_02005cf0.c:12`: `func_02003b28(data_0211e900.f14);`.

### func_02003c28 → GX_SetBankForOBJExtPltt

Bank-mask argument updates actual GX state member 8, enables/maps main OBJ extended palettes in F/G and returns released banks to LCDC.

- Local body: `src/main/func_02003c28.c`.
- SDK implementation: [GX_SetBankForOBJExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L818).
- Caller: `src/main/func_02005dec.c:12`: `func_02003c28(data_0211e900.f8);`.

### func_02004200 → GX_SetBankForSubBGExtPltt

Bank-mask argument updates actual GX state member 11 and maps/enables sub BG extended palette bank H, returning released banks to LCDC.

- Local body: `src/main/func_02004200.c`.
- SDK implementation: [GX_SetBankForSubBGExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1064).
- Caller: `src/main/func_02005eac.c:11`: `func_02004200(data_0211e900);`.

### func_02004280 → GX_SetBankForSubOBJExtPltt

Bank-mask argument updates actual GX state member 12 and maps/enables sub OBJ extended palette bank I, returning released banks to LCDC.

- Local body: `src/main/func_02004280.c`.
- SDK implementation: [GX_SetBankForSubOBJExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1095).
- Caller: `src/main/func_02005f68.c:12`: `func_02004280(data_0211e900.f18);`.

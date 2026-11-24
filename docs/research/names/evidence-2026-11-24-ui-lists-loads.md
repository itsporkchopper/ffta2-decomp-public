# UI list and resource naming evidence

This checkpoint records 40 function names, one complete 48-byte BSS pool, and 310 primary scoped bindings with 22 separately proved linked record tags. The original reports remain verbatim; the mandatory correction governs the processed-cell counter. The historical Unit02 table is preserved in full, while the new closure concerns its separately investigated UI row.

## ui_extra_01_evidence.md

# UI list, resource-batch and load operations

This is a read-only descriptive naming proposal:40 registered main C functions and one complete48-byte BSS pool. These are game UI/resource operations, not asserted external SDK APIs. No source, type, ABI, expression, control flow or policy is repaired.

The immutable initial capture records the actual d87+43 scoped owners/287 bindings+55 aliases stage; later committed461ea2d and gate27 changed no captured production bytes. Root successful briefs cover all40 selected functions with draft score0. The failed initial cache race remains archived and excluded from successful coverage.

## Primary graph and original ROM

All21 original module images, 241 complete registered source models,225 incoming/252 outgoing reference records,424 unique module-qualified relocations. Original SHA1 7ec7646c527be6af87e3c7ab0ed454f952842001. Each model pins full registered body/container and original text envelope. The pool has only two qualified original literal references, both to its base. All9945 symbols, including named neighbors and all kinds, determine its exact bounds.

## Whole pool

{
  "old": "data_02130f98",
  "proposed": "gUiResourceBatchPool",
  "module": "main",
  "start": 34803608,
  "end": 34803656,
  "bytes": 48,
  "all_kind_next": {
    "name": "data_02130fc8",
    "module": "main",
    "kind": "bss",
    "start": 34803656,
    "end": null,
    "raw": "data_02130fc8 kind:bss addr:0x02130fc8"
  },
  "configured_same_address_aliases": [
    {
      "name": "data_02130f98",
      "module": "main",
      "kind": "bss",
      "start": 34803608,
      "end": null,
      "raw": "data_02130f98 kind:bss addr:0x02130f98"
    }
  ],
  "configured_interior_symbols": [],
  "explicit_config_parent_containment": [],
  "all_qualified_original_references": [
    {
      "source_module": "main",
      "source_address": 34295044,
      "source_owner": "func_020b4cec",
      "target_module": "main",
      "target_config_module": "main",
      "target_address": 34803608,
      "target_owner": "data_02130f98",
      "kind": "load",
      "word": "0x2130f98",
      "raw_config_row": "from:0x020b4d04 kind:load to:0x02130f98 module:main"
    },
    {
      "source_module": "main",
      "source_address": 34295180,
      "source_owner": "func_020b4d38",
      "target_module": "main",
      "target_config_module": "main",
      "target_address": 34803608,
      "target_owner": "data_02130f98",
      "kind": "load",
      "word": "0x2130f98",
      "raw_config_row": "from:0x020b4d8c kind:load to:0x02130f98 module:main"
    }
  ],
  "interior_literal_references": [],
  "initialized_bytes": 48,
  "record_count": 4,
  "C_record_stride": 12,
  "whole_global_proof_pending_semantic_finalization": false,
  "whole_object_semantics": "four static resource-batch records; all48 bytes zeroed;12-byte stride includes unchanged opaque byte11; reservation/callback/request/completion consumers share this exact record layout"
}

## Per-function contracts

### func_020b4c24 → UiList_InitHitRects

Initializes the attached HitRects set and stores the one-bit option; only full input b==0 builds grid and scrollbar rectangles. Full-value branch and bitfield truncation remain distinct.

Primary complete source `src/main/func_020b4c24.c` SHA256 `7f08e6c0b39ecdefa0c581da5c98bde16554c49293704eb093bbbb7033edefab`; original main `0x20b4c24..0x20b4c84`, 96 bytes SHA256 `4c0ad0f641d878e95f30c2af09c73ba88f3b8af17d658f3ce0d3aac2638a67a3`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b4c84 → UiList_RebuildHitRects

Reinitializes attached rectangles and restores prior registration membership. Initialization resets enabled byte to1; this does not preserve its old enabled value.

Primary complete source `src/main/func_020b4c84.c` SHA256 `1cab9f0cf3375d32aca7a319cc076e8fb913e222738163dfa064e65bb2bcd11d`; original main `0x20b4c84..0x20b4cec`, 104 bytes SHA256 `08aaa528d9bcfbf77f8458e3b1d0418c41246157e1a737fa261728df42da2e6d`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b4cec → UiResourceBatch_InitPool

Zeroes the entire four-record,48-byte static resource-batch pool through MI_CpuFill8.

Primary complete source `src/main/func_020b4cec.c` SHA256 `d2997308f000a33810218618855c5ad2c19d1ba6b167595de09b391efc9b669f`; original main `0x20b4cec..0x20b4d08`, 28 bytes SHA256 `7c5ce3703e96d2687cb8bfaafebb74b697ea89abab23b5f2fb4b7a6240ac18cd`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b4d08 → UiResourceBatch_NotifyComplete

When submission-ended byte is set, sends owner message7 then clears record-used byte. This callback does not decrement pending count or cancel requests.

Primary complete source `src/main/func_020b4d08.c` SHA256 `f8482b5e340de4087f0f8ef8e4da58e9c4fec4104661c82a3f9697978b2b5dbf`; original main `0x20b4d08..0x20b4d38`, 48 bytes SHA256 `18e3dfed2d6c669c93890d0c22b4325c817bc33058886f5e97bb30d0c9280a8a`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b4d38 → UiResourceBatch_Reserve

Reserves the first unused one of four static12-byte records, initializes owner/callback/used/ended/pending fields, returns NULL if full; no heap allocation.

Primary complete source `src/main/func_020b4d38.c` SHA256 `1ace9eaaa2f571e16c20b3ba26ad3faec1de041c3c20fe7822b866ab098b6eb0`; original main `0x20b4d38..0x20b4d90`, 88 bytes SHA256 `adc9286b92e564ce9b2da17323502db1889f87e86fa95b4d20d02bfeedbd7274`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b4d90 → UiResourceBatch_EndSubmission

Marks submission ended and releases the record immediately if pending count is zero. The idle path sends no completion message.

Primary complete source `src/main/func_020b4d90.c` SHA256 `a7c30b326a38c2e117c7710e1eb06252a3b8cafef9d83019e8a6d5d3e2ab03cf`; original main `0x20b4d90..0x20b4db4`, 36 bytes SHA256 `eb6c1aa00ccb40b2321bf7bdd05b78542491c5aecc9c20d03bb7abba642eb732`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b4db4 → UiResourceBatch_RequestTexture

Installs the batch completion callback, increments u8 pending count and requests a texture. Cached/failure paths are not balanced here and the original pointer return declaration is retained.

Primary complete source `src/main/func_020b4db4.c` SHA256 `2fb5171848d3baa8aebd5824425fe853cbe0d652c87698c5cc7252bcb183ed6b`; original main `0x20b4db4..0x20b4de8`, 52 bytes SHA256 `2e705d44c3321af5ec7f0aeebc92af0d0a52ca62fa0ce1a03418a49327da6b3d`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b4de8 → UiResourceBatch_RequestDsl

Installs completion callback, increments u8 pending count and forwards to the DSL request adapter. The actual void callee and physical r0 forwarding are preserved.

Primary complete source `src/main/func_020b4de8.c` SHA256 `5069acff47ac1415fcc14718f5ff0a0e1d6f7c306774196fd0769e988435ff58`; original main `0x20b4de8..0x20b4e18`, 48 bytes SHA256 `91153d8c748845a0bd51594a9402dc44ba7abf5889cc5c53fadc315e8ec369ff`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020ca97c → HitRects_IsRegistered

Returns whether a non-NULL HitRects pointer occupies any of eight registration slots; NULL returns false.

Primary complete source `src/main/func_020ca97c.c` SHA256 `9a4626da189dd9a92dda5ce45c90d40915b80c099fccdfe799a233f21c318026`; original main `0x20ca97c..0x20ca9bc`, 64 bytes SHA256 `1877c24b745f733eecd40e2b6a5215388849c26553a35e33620273f7f017706f`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b49e8 → UiList_AddScrollbarHitRects

Adds track and two cap hit rectangles with flag2 when scrollbar flags permit; navigation and renderer consume the same scroll row/track geometry.

Primary complete source `src/main/func_020b49e8.c` SHA256 `afa1138b3e216d9970ab3e88ea0776de733a3bf1ee7b72fffa9abc320fa0080a`; original main `0x20b49e8..0x20b4ad4`, 236 bytes SHA256 `38835853434c280b2f9f9c968fa5f50b82fe903b482b32f6a403bcea3bd51100`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b4ad4 → UiList_AddGridHitRects

Builds cell hit rectangles using visible row/column limits and item count, controller/child position, optional element bounds and original flags.

Primary complete source `src/main/func_020b4ad4.c` SHA256 `36008bf7aa76db460e391af0bb8d19eb5f727caa0e64597920679c856eccceae`; original main `0x20b4ad4..0x20b4c24`, 336 bytes SHA256 `358dc3554767c039db2644eac8c8d800305530d204ae6c3bfecf28126561498b`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b37c4 → UiList_ConfigureGrid

Stores grid column/item/row counts and child dimensions. Nonzero third argument returns before visible-row, scrollbar, hit-rectangle and invalidation updates.

Primary complete source `src/main/func_020b37c4.c` SHA256 `167100e1feca6aac91c0564eafde045ed205b1551bae0e999fc5951b6ffa53ec`; original main `0x20b37c4..0x20b38ec`, 296 bytes SHA256 `f57045548b7fea79e5ebb18dda946f6817077c18c265e06a95223c307ef71df5`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b281c → UiObj_SendReadyMessage

Sends the three-word owner message {7,b,c}; observed resource-load completion and menu receivers establish ready-message usage without an all-resources-success guarantee.

Primary complete source `src/main/func_020b281c.c` SHA256 `4da750e0123f118cde82ba0c9786a3dd9a737242d9c40f44e9935389f9ec564a`; original main `0x20b281c..0x20b2844`, 40 bytes SHA256 `1d2ca031b1290316e49f0c8da9beb284486675cde3ba272fb2f5dae52494d2d9`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020a4818 → UiDsl_RequestLoad

Builds a12-byte DSL load descriptor and submits it; actual C void return forwards physical r0 from the submitter, as expected by pointer-declared callers.

Primary complete source `src/main/func_020a4818.c` SHA256 `c19b072a9c5ce495311408c64fad29721eafa0db123333489e06ce04bb58610e`; original main `0x20a4818..0x20a4850`, 56 bytes SHA256 `3196b1d6e1a3349dde81104c244c3fe4c72cb46c2acd4e368cc98776fdfe1bae`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020a4768 → UiDsl_InitLoadDescriptor

Zeroes the complete12-byte DSL load descriptor.

Primary complete source `src/main/func_020a4768.c` SHA256 `d33873b13612f8d7640a864a7b2b1dbb473e9553e54eb00fb480e985666653d9`; original main `0x20a4768..0x20a477c`, 20 bytes SHA256 `94c5c68b126cd198a81f3e57ab30d75c579dab3116187533e4f65d0262cefaa9`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020a477c → UiDsl_SubmitLoadDescriptor

Formats menu/dsl_bin/%s/%s_dsl.bin, starts a file request, assigns request kind/context/opaque parameter bytes and returns its file-buffer address; redundant context stores remain exact.

Primary complete source `src/main/func_020a477c.c` SHA256 `a99573f365b49dd847fb7bf81220a20106571c7ca62947235091d2dfb4019215`; original main `0x20a477c..0x20a4818`, 156 bytes SHA256 `3d88a2a09f73318c4ca437948893292e9fd03e14d617ca8c18685b67920edcf6`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020a3ce8 → UiResource_BeginFileLoadRequest

Starts mode1 file loading, takes a free request record, stores file-record/buffer pointers and marks active. C void definition and caller pointer expectation remain unrepaired.

Primary complete source `src/main/func_020a3ce8.c` SHA256 `a3c14c3e4e93a7f50be9df323a9a417284b5f89cc204dff23e7949a31718863b`; original main `0x20a3ce8..0x20a3d14`, 44 bytes SHA256 `1156cc3caac30b792689370eccae6116d617fe725cbbf485b7258133394c408b`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020a2c7c → UiTexture_ReserveCacheEntry

Reserves the first free entry in the24-entry texture cache, sets used flag, copies its name and increments count; duplicate search only covers entries before that first free slot.

Primary complete source `src/main/func_020a2c7c.c` SHA256 `4baa04b545ff1c7d777a5752c4248672ac42b2815e75d7daace679a2aaa98d3e`; original main `0x20a2c7c..0x20a2d04`, 136 bytes SHA256 `8122d16b9a7b8844ba98438d558f3ab53ce0ff2ab66c3b26556ccbea653cf526`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020a3f2c → UiTexture_IsLoadRequestInactive

Tests whether a texture saved request pointer is absent, untracked or inactive among20 request slots; does not prove successful loading or stale-pointer ownership.

Primary complete source `src/main/func_020a3f2c.c` SHA256 `976a992aa6774a553d455644c1f01d0cf3a52c8349efc96f1f35c8e4e1be6ee6`; original main `0x20a3f2c..0x20a3f8c`, 96 bytes SHA256 `f4b6280eb4de2eb860dbbcd157fc657c6d16128b575c2251884d0c9e327817df`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020e3a78 → ResourceLoad_Poll

Polls resource-group entry states, advances actual completion predicates and notifies its receiver when all terminal; terminal state4 is accepted, so no all-success guarantee.

Primary complete source `src/main/func_020e3a78.c` SHA256 `c88330051a1f375e06c0ac4b33ee33e72cb4b04e167a252444ee876d2105fd67`; original main `0x20e3a78..0x20e3eec`, 1140 bytes SHA256 `d7299d4a5232049079e88526da7ddf72486c8c3429cb77b841304d8e6a8365e4`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020e3eec → ResourceLoad_Cleanup

Performs guarded resource-group cleanup, releases only entries in state3 through type-specific operations, clears entry handles and sets cleanup flag; does not cancel all pending work.

Primary complete source `src/main/func_020e3eec.c` SHA256 `dc57aa3120e11003ba058aaecc2a8eb1980efe4e3b1d2d400050a85ca4adff45`; original main `0x20e3eec..0x20e40bc`, 464 bytes SHA256 `781582832fca1362b750abf71c26db1904bb3e7a63671dd6ec117ce81d3008ea`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020e40bc → ResourceLoad_HandleMessage

Handles resource-group initialization, message7 completion, message8 polling and message2 cleanup using the complete descriptor dispatch; unknown numeric categories stay opaque.

Primary complete source `src/main/func_020e40bc.c` SHA256 `05ef868cff6c83556af3d6b6078f6ef6a58bcdf1aea553fe9078bef2137aa6e1`; original main `0x20e40bc..0x20e4b98`, 2780 bytes SHA256 `ccd93fe8eafe85e5e6e5c06189df54d7c78302a91a7e3c38639c6b951801df14`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020e502c → ResourceLoad_StartReferencedTextures

Copies referenced texture-name pointers from resource data, builds texture descriptors and starts a child resource group with the original data pointer as payload.

Primary complete source `src/main/func_020e502c.c` SHA256 `eeb898502f2e7d1ea63091c0c843ec789c41c1e3a82aa0faf0f76d0f767e46f1`; original main `0x20e502c..0x20e50b8`, 140 bytes SHA256 `636742ec3017749e1b9601ba96014c40c3206d4afac6d73f1c7f2a553c936696`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b379c → UiList_GetRowsForHeight

For non-NULL list controller returns (height+cellHeight-1)/cellHeight using original signed arithmetic; NULL returns zero, with no new zero-divisor/negative-input guarantee.

Primary complete source `src/main/func_020b379c.c` SHA256 `42a1e59f890fa320d6951713526ef6430a89e8da237975f8d6d67e6b0ef06501`; original main `0x20b379c..0x20b37c4`, 40 bytes SHA256 `94cf48a6a8b066dcaf376da1200155ae4884218d6dedf0caee4d23c25f6da997`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b38ec → UiList_SetVisibleRowCount

Updates the visible-row byte, controller height and child invalidation after applying the original minimum-row bound; original early child dereferences remain.

Primary complete source `src/main/func_020b38ec.c` SHA256 `2274467bf5b27887378334eac1ec173d32651b2b8fd02660aff6276a43f1b07a`; original main `0x20b38ec..0x20b3968`, 124 bytes SHA256 `b9b855bd2f37fe4a45e2aeb45526c8a4500d6c053059061cf2837707b21ea527`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b397c → UiList_GetVisibleColumnCount

Returns child byte at+0x35 as visible-column count; resource-definition producer020b0e4c writes it from the column definition and navigation consumes it as a visible limit.

Primary complete source `src/main/func_020b397c.c` SHA256 `fc2f9080ab4196cf826af7165f0ec7a719783dadab3c2755ceef1c8ffb2e4678`; original main `0x20b397c..0x20b3990`, 20 bytes SHA256 `d0393d8784c2f383e7448eca4ba0b5f826d6746ce1d0aa8eb83aebfdd156a341`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b3684 → UiList_Create

Creates a list controller and child renderer, sets context/callbacks/cell counts and configures its grid; UiObj_Create may use its fixed pool or heap fallback.

Primary complete source `src/main/func_020b3684.c` SHA256 `3d445ed3fc99d043b92ef280564e194b9b876458fac9987abffe7bcdc106854f`; original main `0x20b3684..0x20b3790`, 268 bytes SHA256 `7d8d2c4f139dfa6765d2aa5cf9fd22dd657d8d6f2b635166ed4dfd21e35f2a9d`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b472c → UiList_HandleInput

Handles list input through navigation, offset updates and original confirm/cancel messages/states; unknown masks and selection policies are preserved.

Primary complete source `src/main/func_020b472c.c` SHA256 `06ab1ebe8d9123878663e278635e26bf98e1d6ea6abcaa7711b81c9681408d7a`; original main `0x20b472c..0x20b48d4`, 424 bytes SHA256 `568003883b0c3192cb7cb9f88d7540a45fab9972e0bb1f8b73c4981a11fa8b1a`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b3cf8 → UiList_UpdateNavigation

Updates list selection and scrolling from touch/pad input, including scrollbar track/caps and changed-state output; asymmetric arithmetic and unknown policies remain unchanged.

Primary complete source `src/main/func_020b3cf8.c` SHA256 `e915087f2de8acd6b3d0d465f1f65438eb50172fdcfc8e531cc8bd7da4cea20b`; original main `0x20b3cf8..0x20b472c`, 2612 bytes SHA256 `0c4417a97c3a0a6b25bed2ae63ed7877e5e6f4d91412c9c1c719df2f1b91fda2`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020a3cb8 → UiResource_ReleaseAllLoadRequests

Calls the request-release primitive on all20 load-request records; no claim of freeing every buffer, balancing batch counters or cancelling every transfer.

Primary complete source `src/main/func_020a3cb8.c` SHA256 `9713a3313151b4c8144a48b3b9a4a2b210f9017ec5ab6e6d83d40986809106fa`; original main `0x20a3cb8..0x20a3ce8`, 48 bytes SHA256 `2ec721f9722e2d1bf77910e7ae4af224e21a8d8a255ea5f57cc177d48808562c`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020a3f8c → UiResource_LoadFileByMode

Mode1 returns the FileEntry_OpenAndRead state record; other modes open/read/close into a heap buffer only for positive size. Mixed return roles and original allocation operands remain exact.

Primary complete source `src/main/func_020a3f8c.c` SHA256 `6a975189ce95a2ccecee009ac91249b928c1c79229a1b95b6abc18559a68269a`; original main `0x20a3f8c..0x20a4004`, 120 bytes SHA256 `08ca4a526cd6027b49927a8cad0cf52e6a607cba8c0b4788f4a184cceb6ddabd`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020a3924 → UiResource_FreeLoadedData

Frees loaded resource data; only header byte2==0x80 scans referenced textures and releases those with flag0x80 before freeing the data. Original20-pointer capacity behavior remains.

Primary complete source `src/main/func_020a3924.c` SHA256 `c8f6ce1807e092854427f5ae7d2173b3668c9ada3429edfc75e05859b0cb20eb`; original main `0x20a3924..0x20a39c0`, 156 bytes SHA256 `e9f8e672de565c3ac76ddb88657127f33dc80a1d261db2f20f6fe4192376837d`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020e19a0 → UiResource_CopyTextureNamePointers

Copies shallow pointers to texture entry bytes+1, writes at most caller maximum but returns full metadata count. It does not copy strings or clamp returned count.

Primary complete source `src/main/func_020e19a0.c` SHA256 `e726338d829d2dae130760a0a3b0eaaa13d743953b0a6b818a0ce02f1862b659`; original main `0x20e19a0..0x20e1a00`, 96 bytes SHA256 `b11e0a918001f8f9edefa882813a485608da77197cc46d4de17307458aae8cd6`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020e4b98 → ResourceLoad_StartWithPayload

Starts a resource-load group with receiver payload, or notifies synchronously and returns zero if already ready/empty. Preserves u8 expanded count and hidden-r0 inactivity queries.

Primary complete source `src/main/func_020e4b98.c` SHA256 `f52d6acbcd4bed2d0ef0e4329e32cd075f162c1db542923cea2ab6015a0de813`; original main `0x20e4b98..0x20e4dd8`, 576 bytes SHA256 `49ac20a09c7362383aebe21dabe5fb7f2344245499a4270b6343af65947de771`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020a3b14 → UiResource_GetTextureNameCount

Reads the texture-name table count using the header-offset table; absent table returns zero.

Primary complete source `src/main/func_020a3b14.c` SHA256 `1ded066141c20a78eecadce12227057e2c533fca9614449dc4bcb340d0f2fec5`; original main `0x20a3b14..0x20a3b34`, 32 bytes SHA256 `08927d60d0b6f30af0d9b3ef4398df2223a00d34309311c129c95ebfa8bfb92e`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020a3b34 → UiResource_GetTextureNameEntry

Locates a length-prefixed texture-name entry by walking byte lengths; only index==15 is rejected, and original u8 iteration behavior remains.

Primary complete source `src/main/func_020a3b34.c` SHA256 `20649f4b7277733319157927fc263446823e9d55f2a49391dafa8b281b44655d`; original main `0x20a3b34..0x20a3b8c`, 88 bytes SHA256 `217cc8ddac4a1f19d1b6a0049255d96616c12e9a8e92d0b4d7ab902b61177dcc`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b39dc → UiList_UpdateScrollOffset

Updates child x/y to negative scroll-column/row multiplied by cell width/height and returns whether either changed; actual one-formal definition remains despite surplus caller operands.

Primary complete source `src/main/func_020b39dc.c` SHA256 `59601bb9d55c35b00ef172e6bd110602bb40368dbfb370fd8e7b56c0f77e8909`; original main `0x20b39dc..0x20b3a44`, 104 bytes SHA256 `dd99afc193e6b9819c686b8493df89a46e055527ce6697e8366b13414c06dce7`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020a34f8 → UiTexture_PollTransfers

Polls texture transfer handles, clears completed fields and marks ready only after all checks; earlier fields may be cleared before a later pending check returns false.

Primary complete source `src/main/func_020a34f8.c` SHA256 `dba4bb54fc49ec1ddb79bef34b17104907de798377efadc25f58fb774104c547`; original main `0x20a34f8..0x20a35a0`, 168 bytes SHA256 `9d5eff15f32d40b0bf2147fd441772a93ae1deeb748dba1fc40be8400bc46a52`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b3490 → UiList_RenderHandler

List child message handler renders items and scrollbar on message11, ignores message1 and delegates other messages to Stub_ReturnZero.

Primary complete source `src/main/func_020b3490.c` SHA256 `7442c2ef1648ef59960619b3916cf5ceced417fe3b9653133256a791a382fff7`; original main `0x20b3490..0x20b35bc`, 300 bytes SHA256 `736df01c69a5f99d6910ba40fa16c0105a7716fa24e6e126a7b23da9b6c27c43`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

### func_020b3208 → UiList_DrawItems

Draws intersecting list item cells through the actual draw callback, maintains drawn-cell byte at+0x36 and original matrix/context bookkeeping; byte at+0x35 is not written here.

Primary complete source `src/main/func_020b3208.c` SHA256 `e50980f40dbb2d732f1dbc3f40ae53dbe44035919531a2eae832b77f10d45884`; original main `0x20b3208..0x20b3490`, 648 bytes SHA256 `9ba9bf42ac980f08455d7c62aa1c48ffb31081f0bf3d026a3c4b628048f23ea5`. Incoming and outgoing qualified records are in ui_extra_01_models.json; actual complete caller/callee source models are preserved in ui_extra_01_original.

## Async boundaries and preserved quirks

Reserve marks a static record used; request wrappers increment a u8 pending counter before calls, including cached/failure paths. EndSubmission arms notification but idle release sends no message. UiResource_UpdateLoadRequests decrements only its normal completion paths and invokes callback at zero; state3 cancellation closes/frees/releases without decrement/notification. No balancing/cancellation/lifetime guarantee is implied.

FileEntry_OpenAndRead returns a state record and stores allocated buffer at+0x10. UiResource_BeginFileLoadRequest is C void though callers expect the request pointer left in r0. UiDsl_RequestLoad is also C void with physical result forwarding. ResourceLoad_StartWithPayload invokes the one-argument inactivity predicate without declared actual operands after FindByName: original r0 carries its texture. UiTexture_PollTransfers and UiList_UpdateScrollOffset retain surplus call operands. No prototypes or returns are changed.

GetTextureNameEntry walks length-prefixed entries; CopyTextureNamePointers adds one byte, copies pointers and returns full count despite its write bound. Existing20-element stack arrays and u8 expanded-resource counts remain exact. Cleanup only releases state3 entries; poll accepts terminal failure state4.

## Producer correction and literal evidence

An initial provisional correspondence pointed to020b3208 for child byte at+0x35. Its actual complete body writes drawn-cell byte at+0x36. Fresh briefed020b0e4c is the actual byte at+0x35 producer from resource-definition column byte at+0x12; navigation consumes it as visible-column limit. The resource-definition brief receipt preserves this correction before any accepted output freeze. DSL role is literal `menu/dsl_bin/%s/%s_dsl.bin`, not a `.dsl` extension; DST texture formats are `menu/dst_bin/%s/%s_dst.bin` and `menu/dst_bin/%s_dst.bin`.

## Prior boundary and held leads

The exact old UnitExtra02 noncanonical UI hold and its file/row hashes are preserved in initial_capture.json. The stronger closure is complete hitrect creation/registration/navigation plus four-slot reservation/request/end/completion/cancellation analysis, full original envelopes and all incoming/outgoing references. This is not a canonical drop resolution. All current held leads remain separate in unresolved.tsv; no shared hierarchy, unknown texture/header category or selection-policy role is silently accepted.


## Final mechanical and provenance receipts

`ui_extra_01_primary_proofs.json` connects each accepted function to its complete body, incoming contexts, outgoing contracts and AST proof. `ui_extra_01_abi_proofs.json` checks77 exact original ARM words. The complete pool scan across all21 images finds only main020b4d04 and020b4d8c, both literal02130f98; no interior pool pointers. ARM record layout is12 bytes, fields at0/4/8/9/10/11. All48 bytes are initialized; byte11 stays opaque. Current configured nonfunction forms are1558 data(any),755 bss,6 labels, so no explicit sized parent is omitted.

The standalone hypothetical namespace pass proves238 C AST/type/layout/reference/call/order pairs,15,923 reference edges,2,709 calls,397 macro references,458 identifier substitutions across149 changed C files; all other bytes and macro definitions remain exact. Three actual registered assembly sources are preserved, two unchanged and one ov008 caller with two selected identifier substitutions; no assembly is decompiled. Six noncall incoming literals are qualified and linked to full source/ROM envelopes. Forty future source moves and all existing header/source/object/directory casefold namespaces pass.

Fresh final replay proves the actual7711-path production cohort equals the initial post55 bytes, registry2907, canonical2716 including87 historical drops,33 durable maps/4983 declaration bindings. Current global queues and mutable scoped maps are separately snapshotted; the coordinator provisional aggregate repeats identical pairs intentionally and is not a competing proposal. The old UnitExtra02 UI row is verbatim/hash-pinned;its closure is a new investigation,not canonical drop resolution.

Every tool was invoked through /usr/bin/python3; dynamic sys.executable/version/resolved binary hash are in validation/metadata. Actual observed runtime is CLT Python3.9.6. Clang is analysis only,armv5te-none-eabi GNU89; Root native briefs/preflight and later compiler/fullROM checks remain distinct integrator proofs. Author validation is not independent approval. No production/Git/config/docs/tool/build mutations occurred.

## ui_extra_01_report.md

# UIExtra01 author delivery

40 registered main functions and one complete48-byte BSS pool are supported;10 neighboring roles remain held. All names describe game UI/resource operations. No exact external library API identity is asserted.

The fixed partition covers hit-rectangle/list setup, rendering and navigation; four-record asynchronous resource batches; texture/file/DSL request adapters; and resource-group init/completion/poll/cleanup. The full pool is4×12 bytes, not a pointer-only or partial-record label. Every named/anonymous bound and original literal reference is checked.

Complete241-model graph,21 module images and424 unique qualified relocations support the primary contracts. Hypothetical aliases preserve all types/layout/control/calls/bindings/macros/tokens across238 C models;77 original ARM words pin critical void/hidden-register/surplus-operand paths and record geometry. The incoming ov008 assembly caller is retained as assembly.

Preserved quirks include full-value versus one-bit HitRects options; enabled reset during rebuild; no guaranteed batch counter balancing/cancellation; idle submission release without notification; mixed FileEntry/raw-buffer returns; void-result and omitted-operand physical forwarding; partial transfer field clearing; pointer-copy/full-count mismatch;u8 counts; terminal failure states and state3-only cleanup. No gameplay/category/flag/unit/unknown-tail semantics are invented.

Initial actual post55 source snapshots remain immutable. Current committed/gated461ea2d is byte-identical across all7711 production paths. Checkpoint28 Unit packages were not applied at this seal; later composition needs an additive exact receipt. Full canonical2716/registry2907 and142 current global observations,33 durable and34 research scoped-map observations are screened separately. Root briefs cover73 distinct functions including all40 selected at score0.

Author validation is complete; independent review and Root native/global/fullROM application remain required. Core paths and every author artifact are pinned by final_metadata.json/inventory.tsv.

## ui_extra_01_independent_report.md

# Independent UIExtra01 review

PASS: approve40 complete main function names and the complete48-byte BSS pool name. All41 first-four-column tuples remain unchanged; use `ui_extra_01_independent_reviewed.tsv` and carry the mandatory reason/evidence clarification in `ui_extra_01_independent_errata.md`. No name fixes, drops or source corrections.

Independent review read all241 complete models:40 selected bodies and definitions,109 receiving C caller bodies and92 remaining support models, including all3 registered assembly models. Actual file/request/cache producers, renderer consumers, descriptor dispatch and every batch callback/cancellation path establish the operation names. Numeric UI policies, descriptor categories, unproved flags, byte11 and other tails remain opaque. The10 author leads remain held.

The only wording correction is child byte+0x36: it counts processed intersecting cells, including callbacks returning0, rather than successful drawing. `UiList_DrawItems` remains supported by its complete callback/render operation. Definition+0x12→child+0x35→visible-column getter/navigation is independently separate. Frozen author table/evidence/report and provisional producer observations are preserved.

Fresh independent checks rehashed all10,050 author artifacts and8,003 raw files, verified all14 metadata core pins, extracted original NDS/FAT/SDK autoload21 images, checked9,945 all-kind symbol bounds,241 actual registered envelopes and424 unique qualified physical references. The pool’s full48-byte clear and four12-byte scan agree with the next boundary; there is no interior/enclosing sized alias. Every aligned word in all21 original images was screened: only the2 base-pointer literals reference this pool.

Fresh Clang ARM analysis of238 complete C base/hypothetical pairs preserves all declaration identities/references/types, record layouts, control/order/calls, literal values, macro captures/expansions and lexical inverse. This covers15,923 references,2,709 calls and397 macro references. Identifier edit accounting is458 C edits plus2 registered ASM spelling edits=460 total; author458 is the C-only metric. All3 actual assembly inverses pass.

Original ROM ABI checks independently decoded77 critical words plus10 counter-clarification words. Preserve DSL void/physical-r0 forwarding, record-versus-buffer results, underdeclared/surplus operands, shallow name pointers/full returned counts, u8 wrapping and partial mutation. Rebuild restores registration but reads enabled byte after initialization resets it; cancellation state3 closes/frees/releases without pending decrement/notification; idle EndSubmission releases without notification; loader terminal state4 is not proof of success. No prototype or behavior repair is authorized.

Initial semantic inputs are immutable actual7,711 paths at gated461ea2d, captured twice before root changed production. A separate exact current addendum reconstructs all7,711 paths as461ea2d→strict Unit26/200/817 patch65118d7f→approved27 aliases/moves22f8e5ac; every241 UI model remains byte-identical. Current registry2934/history2743/maps34 are measured separately, not inferred from HEAD. UI41 remains unapplied.

Independent namespace checks parse all canonical decisions including drops, registry aliases, frozen historical queues, fresh current decision queues,34 durable binding maps and pending declaration observations. Exact UI self-copies are reservations/observations, not prior approval. Native current check is41 valid,0 refused; C identifier and portable path/object casefold checks pass. The UnitExtra02 old UI hold is preserved verbatim with original file/row hashes and separately stronger closure; it was not a formal canonical drop.

Root’s40 selected score-zero briefs and original-ROM gate27 provide the existing compiler evidence. This lane performed no production writes, Git operations, production compilation or full build, and imported/executed no author validator. Python3.9.6, Clang and objdump executable provenance and all script/input hashes are pinned in the independent proofs. The frozen author failed cache-race receipt remains historical and is not counted among the73 successful distinct briefed functions.

## ui_locals_01_evidence.md

# UI scoped identifier proposal

This packet proposes310 new declaration identities across39 productive registered C owners,with one unchanged initializer. The changes are60 parameters(including3 inline-helper parameters),72 locals,45 private typedefs and133 fields,expressed as1633 identifier-token edits. No production file was edited. Public UI41 function/pool names remain a separate reviewed namespace application.

## Actual source stage and reuse

The initial8,025-file capture records actual461ea2d+exact Unit200 patch65118d7f+approved Unit27 aliases22f8e5ac. A strict hunk/context reconstruction followed by simultaneous aliases proves all7,711 current source/include/config/registry/override paths against immutable UI01 originals. Later4349ad8f is a coordinator commit-only notice,not a clean-HEAD source inference. Initial copies are never relabelled. Registry2934,canonical2743,34 durable maps/5183 existing bindings are measured.

All241 UI primary models remain byte-identical to the prior UI01 capture;all73 successful brief sources and required compiler inputs are unchanged. No fresh brief is required. All238 C sources include only self-contained types.h,whose bytes match both captures;Clang binary/version/flags match. The39 productive owners receive fresh scoped AST pairs;199 unchanged C model receipts are reused by exact source/include/compiler hashes,with their original raw compiler outputs copied and provenance retained. Three actual registered assembly models remain assembly and receive no scoped edits. No reused output is described as a new compiler run.

## Mechanical and original-ROM proof

Declaration-specific AST identities derive every edit. Complete reference targets/types/qualifiers/calls/control/order remain equal after restoring only selected names. Exact lexical reversal preserves all other tokens,comments,whitespace,macros and expressions. Independent strict patch-hunk replay reconstructs all39 proposed files without fuzz. Selected pairs cover2,567 references/237 calls/182 typedef declaration/use tokens;no selected macro-reference or macro-argument edit occurs. Full238-model union covers15,923 references/2,709 calls/397 macro references. All241 original text envelopes,21 module images,424 qualified relocations and77 previously established critical ARM words replay. The133 selected fields have exact ARM record-position/size/alignment receipts,with all bitfields,padding,tails and order preserved. Root native proposed-owner matching and full ROM checks remain separate integrator checks.

## Precise candidate correction history

The first unsealed310-identity draft used drawnCellCount for field S.f36 and local cnt in020b3208;that exact draft did undergo the original39 scope AST runs. After the callback==0 path was independently called out,the complete1,229-artifact draft/proof snapshot was preserved under ui_locals_01_drafts/01_drawn_cell_wording. Exactly these two proposals became processedCellCount. Only020b3208 proposed bytes and its AST pair were regenerated;the other38 exact pairs remain unchanged. The counter increments for intersecting/processed cells even when the callback returns zero and skips rendering;no successful-draw guarantee is claimed. Original u8 width/wrap and all control flow remain exact. The history receipt pins every earlier artifact and the map comparison proves the same310 old declaration identities/owner set.

The frozen UI01 whole-name author packet is untouched. Its mandatory independent reason/evidence errata and reviewed41-row table are separately copied/hash-pinned. All41 first-four-column tuples are identical,so the hypothetical alias projection is unchanged;the historical original reason copied into that identifier-only projection is explicitly superseded by the peer erratum for semantic reading.

## Binding novelty and namespace

All34 durable maps and current/pending/archived declarations are normalized through actual registry plus reserved UI41 names. The fresh screen observes5,416 TSV paths/317 unique contents and1,276 scoped-map observations,with zero prior accepted declaration overlap/refinement/recount. A single other packet copied this investigator's earlier unapplied310 draft: ui_extra_01_independent_namespace_inputs/research_maps/ui_locals_01_map.tsv. Its exact self tuples and two old drawn→processed variants are retained as self-observations,never prior accepted bindings. Global keep/fix/drop rows are screened separately from declaration maps. Current/future source/header/object/directory casefold and future40 source moves pass. No global decision or file move is made by this scoped patch.

## Semantic limits

The mixed object-address/index formal o in020a3f2c stays opaque. Generic S typedefs remain in the two resource-batch request wrappers because their original return types describe different texture/buffer results. File modes retain mixed FileEntry/raw-buffer returns and hidden physical heap argument r1. Void-result forwarding,omitted/surplus operands,one-bit/full-value branches,partial transfer clearing,cached/cancelled batch counter paths,u8 counts,20-pointer capacities,state4 terminal acceptance and state3-only cleanup all remain exact. Unknown selector/mode/category/flag policy,units,unproved record words and backing tails retain original identifiers. Foreign prototype argument placeholders,useful indices/counts and x/y/w/h components stay unchanged.

The constructor cached parent reference at controller+0x80 is independently proved by its sole caller:020b0e4c writes constructor-info+0 from arg,then later attaches the same returned list to arg through020b20d0. This differs from the base-node parent field+4 and carries no ownership/allocation/lifetime guarantee. No parent label is inferred merely from coordinate addition.

## Per-owner evidence

### func_020a2c7c — Texture cache entry

Name compared against cache entries and copied into reserved first-free entry. No unique-name/no-hole guarantee;index i and raw flags remain unchanged.

Base `src/main/func_020a2c7c.c` SHA256 `4baa04b545ff1c7d777a5752c4248672ac42b2815e75d7daace679a2aaa98d3e`; proposed `dce888290ae61bb09ddbf9f3ef60718c8c5c32e6457e5a34094386649335cb26`. Full original main `0x20a2c7c..0x20a2d04` SHA256 `8122d16b9a7b8844ba98438d558f3ab53ce0ff2ab66c3b26556ccbea653cf526`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020a2c7c | s | name |
| local:func_020a2c7c | p | cacheEntry |
| typedef:T | T | UiTextureCacheEntryView |

### func_020a34f8 — Transfer polling view

Texture+0x18 is linked request cleared on readiness;transfers/transfer are existing eight pair records consumed by GraphicsTransferQueue_ContainsTransfer. Pair a/b meanings,raw flags and bookkeeping words stay opaque. Partial clearing before later false return remains.

Base `src/main/func_020a34f8.c` SHA256 `dba4bb54fc49ec1ddb79bef34b17104907de798377efadc25f58fb774104c547`; proposed `d6b83be7ce8c40789c88f7cb3efcc14be6640e304cc59410de0a524e99891179`. Full original main `0x20a34f8..0x20a35a0` SHA256 `9d5eff15f32d40b0bf2147fd441772a93ae1deeb748dba1fc40be8400bc46a52`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020a34f8 | o | texture |
| local:func_020a34f8 | t | transfers |
| local:func_020a34f8 | q | transfer |
| typedef:O | O | UiTextureTransferView |
| typedef:E | E | UiTransferPair |
| field:O | f18 | loadRequest |

### func_020a3924 — Loaded data free path

Resource data and shallow texture-name array are passed to actual count/entry/name lookup;texture is the returned cache entry. Raw flag+0xc and metadata header bytes remain opaque. No capacity/lifetime repair.

Base `src/main/func_020a3924.c` SHA256 `c8f6ce1807e092854427f5ae7d2173b3668c9ada3429edfc75e05859b0cb20eb`; proposed `cfeec566bc3fba706330fd8b42bea089f4ffc7615c8fc8973c1da6ef030e590e`. Full original main `0x20a3924..0x20a39c0` SHA256 `e9f8e672de565c3ac76ddb88657127f33dc80a1d261db2f20f6fe4192376837d`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020a3924 | o | resourceData |
| local:func_020a3924 | buf | textureNames |
| local:func_020a3924 | t | texture |
| typedef:T | T | UiTextureFlagsView |

### func_020a3b14 — Resource metadata count

Resource data is the byte-addressed header/table input;useful idx/off retained. Unknown format/header policies not named.

Base `src/main/func_020a3b14.c` SHA256 `1ded066141c20a78eecadce12227057e2c533fca9614449dc4bcb340d0f2fec5`; proposed `b64773c307dbbd177393db12ec56ff4c826528d742b0ef50b85557a50c749552`. Full original main `0x20a3b14..0x20a3b34` SHA256 `08927d60d0b6f30af0d9b3ef4398df2223a00d34309311c129c95ebfa8bfb92e`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020a3b14 | o | resourceData |

### func_020a3b34 — Resource metadata entry

Same resource-data base;useful k/idx/off/i/n retained. Exact k==15 check/u8 loop wrap unchanged.

Base `src/main/func_020a3b34.c` SHA256 `20649f4b7277733319157927fc263446823e9d55f2a49391dafa8b281b44655d`; proposed `12cad5b1d162bed616c5bc6d298fd8bfde3ede2292dae0a9b698767f116509db`. Full original main `0x20a3b34..0x20a3b8c` SHA256 `217cc8ddac4a1f19d1b6a0049255d96616c12e9a8e92d0b4d7ab902b61177dcc`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020a3b34 | o | resourceData |

### func_020a3cb8 — Request slot traversal

Request traverses exactly20×24-byte slots passed to existing release helper. UiLoadRequestStorage names the existing opaque24-byte declaration;no padding identifier/type/size expansion.

Base `src/main/func_020a3cb8.c` SHA256 `9713a3313151b4c8144a48b3b9a4a2b210f9017ec5ab6e6d83d40986809106fa`; proposed `e7ae3031b2f278b951cdf575adbd5509b35d5929d102d9e701b4ed35ff77c4b0`. Full original main `0x20a3cb8..0x20a3ce8` SHA256 `2ec721f9722e2d1bf77910e7ae4af224e21a8d8a255ea5f57cc177d48808562c`.

| Scope | Old | New |
|---|---|---|
| local:func_020a3cb8 | e | request |
| typedef:E | E | UiLoadRequestStorage |

### func_020a3ce8 — File/request records

Mode1 file load returns a FileEntry state record;its buffer is read from+0x10 and stored in request+4. Request+0 stores file entry,+8 state1. Scalars remain scalars;C void body still leaves request in r0.

Base `src/main/func_020a3ce8.c` SHA256 `a3c14c3e4e93a7f50be9df323a9a417284b5f89cc204dff23e7949a31718863b`; proposed `085c11a08a53755f84c9e68b7c3ea188b860a874a6c580dfb2b3619cd0eed811`. Full original main `0x20a3ce8..0x20a3d14` SHA256 `1156cc3caac30b792689370eccae6116d617fe725cbbf485b7258133394c408b`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020a3ce8 | a | path |
| parameter:func_020a3ce8 | b | heapId |
| local:func_020a3ce8 | s | fileEntry |
| local:func_020a3ce8 | e | request |
| typedef:S | S | UiFileEntryBufferView |
| typedef:E | E | UiLoadRequestView |
| field:S | f10 | buffer |
| field:E | f0 | fileEntry |
| field:E | f4 | buffer |
| field:E | f8 | state |

### func_020a3f2c — Request linkage query

Saved request comes from texture+0x18 and is compared against20 request slots whose state byte is+8. Deliberately retain parameter o:it begins as texture address and is then reused as loop index. No stale ownership/success interpretation.

Base `src/main/func_020a3f2c.c` SHA256 `976a992aa6774a553d455644c1f01d0cf3a52c8349efc96f1f35c8e4e1be6ee6`; proposed `c4e93da3955482cc35d2e2a57e398ac8322bed720c7b11017bd54b2e7236702a`. Full original main `0x20a3f2c..0x20a3f8c` SHA256 `f4b6280eb4de2eb860dbbcd157fc657c6d16128b575c2251884d0c9e327817df`.

| Scope | Old | New |
|---|---|---|
| local:func_020a3f2c | e | request |
| local:func_020a3f2c | t | savedRequest |
| typedef:E | E | UiLoadRequestView |
| typedef:O | O | UiTextureRequestView |
| field:O | f18 | loadRequest |
| field:E | f0 | fileEntry |
| field:E | f4 | buffer |
| field:E | f8 | state |

### func_020a3f8c — File modes and mixed returns

Path/heapId and fileEntry/fileSize/buffer/readSize track actual FileEntry and allocation/read operands. Mode1 still calls one-formal FileEntry_OpenAndRead while physical r1 carries original second heap argument. Raw mode m and direction flag f remain. Negative/zero logic and mixed record/buffer return preserved.

Base `src/main/func_020a3f8c.c` SHA256 `6a975189ce95a2ccecee009ac91249b928c1c79229a1b95b6abc18559a68269a`; proposed `0a33c7ef039eb25b124ea666dcf6f3836207402c19c0b5b9ef6b87b617dbc48e`. Full original main `0x20a3f8c..0x20a4004` SHA256 `08ca4a526cd6027b49927a8cad0cf52e6a607cba8c0b4788f4a184cceb6ddabd`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020a3f8c | a | path |
| parameter:func_020a3f8c | b | heapId |
| local:func_020a3f8c | r4 | fileEntry |
| local:func_020a3f8c | r5 | buffer |
| local:func_020a3f8c | r6 | fileSize |
| local:func_020a3f8c | mm | readSize |

### func_020a4768 — Descriptor zeroing

Pointer is exactly the12-byte object zeroed before DSL submission. No new record fields/layout inferred.

Base `src/main/func_020a4768.c` SHA256 `d33873b13612f8d7640a864a7b2b1dbb473e9553e54eb00fb480e985666653d9`; proposed `e5841ad5e7f7ca4c4035693770b6f9698a1fdbebfb26b0b054ed84fc913edc01`. Full original main `0x20a4768..0x20a477c` SHA256 `94c5c68b126cd198a81f3e57ab30d75c579dab3116187533e4f65d0262cefaa9`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020a4768 | p | descriptor |

### func_020a477c — DSL request setup

Descriptor context+0/name+4 and request fileEntry+0/buffer+4/state+8 established by actual initializer/completion models. Path is menu/dsl_bin/%s/%s_dsl.bin. Unknown mode/extra bytes and request+0x10 overwritten-mode/context remain raw,including both stores.

Base `src/main/func_020a477c.c` SHA256 `a99573f365b49dd847fb7bf81220a20106571c7ca62947235091d2dfb4019215`; proposed `69d2c2c5bc8a745694dbac5e936e67c7912652f00354843745cc88b22a2bf1d0`. Full original main `0x20a477c..0x20a4818` SHA256 `3d88a2a09f73318c4ca437948893292e9fd03e14d617ca8c18685b67920edcf6`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020a477c | o | descriptor |
| local:func_020a477c | buf | path |
| local:func_020a477c | e | request |
| typedef:O | O | UiDslLoadDescriptorView |
| typedef:E | E | UiLoadRequestView |
| field:O | f0 | context |
| field:O | f4 | resourceName |
| field:E | f0 | fileEntry |
| field:E | f4 | buffer |
| field:E | f8 | state |

### func_020a4818 — DSL request descriptor

Context and resource-name operands copied to descriptor+0/+4 before initializer/submitter. Twelve-byte declared record including mode byte and implicit padding remains exact;unknown c and descriptor.c retained. Actual C void return still forwards physical r0.

Base `src/main/func_020a4818.c` SHA256 `c19b072a9c5ce495311408c64fad29721eafa0db123333489e06ce04bb58610e`; proposed `9a414daf5393dff1d8ed8a088afb3b2cb49848fb5e4f7e2a5fda7357f21d8d1a`. Full original main `0x20a4818..0x20a4850` SHA256 `3196b1d6e1a3349dde81104c244c3fe4c72cb46c2acd4e368cc98776fdfe1bae`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020a4818 | a | context |
| parameter:func_020a4818 | b | resourceName |
| local:func_020a4818 | t | descriptor |
| typedef:T | T | UiDslLoadDescriptor |
| field:T | a | context |
| field:T | b | resourceName |

### func_020b281c — Ready message words

Three-word local message has first word7,then unknown b/c. Receiver passed to actual UiObj_CallHandler;only first message field is named messageId. Unknown payload words stay b/c.

Base `src/main/func_020b281c.c` SHA256 `4da750e0123f118cde82ba0c9786a3dd9a737242d9c40f44e9935389f9ec564a`; proposed `6630cd66012ce2ed0af0dc523f86458949674886e58aaea59c674e6631571d8c`. Full original main `0x20b281c..0x20b2844` SHA256 `1d2ca031b1290316e49f0c8da9beb284486675cde3ba272fb2f5dae52494d2d9`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b281c | o | receiver |
| local:func_020b281c | v | message |
| typedef:V3 | V3 | UiReadyMessage |
| field:V3 | a | messageId |

### func_020b3208 — List drawing callback and geometry

List controller bounds become viewportRect;each cellRect includes child offsets/cell dimensions. Existing callback+0xc8 receives drawContext+0x84,elements+0x24,cellContext and index. processedCellCount pointer targets child+0x36;both cb==0 and rendering paths increment it,so this counts processed/intersecting cells rather than successful drawings. Field and local are distinct namespaces. Known controller coordinates/dimensions/counts renamed with all original signed/u16 types intact. Render-context extrema/depth words remain raw;Cb foreign argument placeholders and R components remain unchanged.

Base `src/main/func_020b3208.c` SHA256 `e50980f40dbb2d732f1dbc3f40ae53dbe44035919531a2eae832b77f10d45884`; proposed `479db206cf1e3087df99a512c1e74860a9fc00c81f42bc25b45493fde12a136f`. Full original main `0x20b3208..0x20b3490` SHA256 `9ba9bf42ac980f08455d7c62aa1c48ffb31081f0bf3d026a3c4b628048f23ea5`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b3208 | o | list |
| parameter:func_020b3208 | p | renderContext |
| local:func_020b3208 | c | cellContext |
| local:func_020b3208 | cnt | processedCellCount |
| local:func_020b3208 | q | elements |
| local:func_020b3208 | a | viewportRect |
| local:func_020b3208 | b | cellRect |
| typedef:C | C | UiRenderContextView |
| typedef:S | S | UiListRenderObjectView |
| typedef:T | T | UiListDrawView |
| typedef:Cb | Cb | UiListDrawCallback |
| field:S | f36 | processedCellCount |
| field:T | f1c | x |
| field:T | f1e | y |
| field:T | f20 | width |
| field:T | f22 | height |
| field:T | f84 | drawContext |
| field:T | f94 | cellWidth |
| field:T | f96 | cellHeight |
| field:T | f9c | rowCount |
| field:T | f9e | columnCount |
| field:T | fa0 | itemCount |
| field:T | fc8 | drawCallback |

### func_020b3490 — Render callback model

RenderObject child parent+4 points to list;renderContext+0x44 passed into DrawItems. List row/column/cell-height fields feed actual scrollbar descriptor. scrollbar is local render-only descriptor,not a resource-owner label. Unknown numeric descriptor fields and masks stay raw.

Base `src/main/func_020b3490.c` SHA256 `7442c2ef1648ef59960619b3916cf5ceced417fe3b9653133256a791a382fff7`; proposed `16a10797e0482c9fec44a5e4eb4fe92892949205b747888f7586f311b9747640`. Full original main `0x20b3490..0x20b35bc` SHA256 `736df01c69a5f99d6910ba40fa16c0105a7716fa24e6e126a7b23da9b6c27c43`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b3490 | s | renderObject |
| local:func_020b3490 | w | scrollbar |
| local:func_020b3490 | t | list |
| local:func_020b3490 | m | messageId |
| typedef:S | S | UiListRenderObjectView |
| typedef:T | T | UiListScrollbarView |
| typedef:W | W | UiScrollbarDrawInfo |
| field:S | f4 | list |
| field:S | f1c | x |
| field:S | f1e | y |
| field:S | f44 | renderContext |
| field:T | f96 | cellHeight |
| field:T | f9c | rowCount |
| field:T | f9e | columnCount |

### func_020b3684 — List constructor records

Info offsets:parent+0,drawContext+4,columnCount+0xc,rowCount+0xe,cellWidth+0x10,cellHeight+0x12,drawCallback+0x18. Controller stores child+0x7c,parent alias+0x80,drawContext+0x84,cell sizes+0x94/+0x96,row/column/item counts+0x9c/+0x9e/+0xa0,callback+0xc8. Sole original caller020b0e4c sets info+0 from arg,then later attaches this exact list to arg through020b20d0;parent here is a cached parent reference,not base-node parent field+4 or an ownership/lifetime promise. DrawItems consumes callback and drawContext;unused/raw input+8 and policy bits retained.

Base `src/main/func_020b3684.c` SHA256 `3d445ed3fc99d043b92ef280564e194b9b876458fac9987abffe7bcdc106854f`; proposed `96aa0c6d1688c5a13a3fd55af888323188565885cc351426677464b7cc0134a7`. Full original main `0x20b3684..0x20b3790` SHA256 `7d8d2c4f139dfa6765d2aa5cf9fd22dd657d8d6f2b635166ed4dfd21e35f2a9d`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b3684 | i | info |
| local:func_020b3684 | o | list |
| local:func_020b3684 | c | child |
| local:func_020b3684 | fe | rowCount |
| typedef:O | O | UiListControllerView |
| typedef:I | I | UiListCreateInfo |
| field:I | f0 | parent |
| field:I | f4 | drawContext |
| field:I | fc | columnCount |
| field:I | fe | rowCount |
| field:I | f10 | cellWidth |
| field:I | f12 | cellHeight |
| field:I | f18 | drawCallback |
| field:O | f7c | child |
| field:O | f80 | parent |
| field:O | f84 | drawContext |
| field:O | f94 | cellWidth |
| field:O | f96 | cellHeight |
| field:O | f9c | rowCount |
| field:O | f9e | columnCount |
| field:O | fa0 | itemCount |
| field:O | fc8 | drawCallback |

### func_020b379c — Height/row conversion

List+0x96 is signed cellHeight;input height is divided with original(n+d-1)/d. No zero-divisor/negative guarantee added.

Base `src/main/func_020b379c.c` SHA256 `42a1e59f890fa320d6951713526ef6430a89e8da237975f8d6d67e6b0ef06501`; proposed `8a9a909be4c18d1d3e64f61c55afcc76eab2fb7d28724665a829025241e7d405`. Full original main `0x20b379c..0x20b37c4` SHA256 `94cf48a6a8b066dcaf376da1200155ae4884218d6dedf0caee4d23c25f6da997`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b379c | o | list |
| parameter:func_020b379c | n | height |
| local:func_020b379c | d | cellHeight |

### func_020b37c4 — Grid counts and dimensions

Column/item inputs stored at+0x9e/+0xa0;computed signed row count at+0x9c;cell sizes+0x94/+0x96. Child+0x7c is resized by UiObj_SetRect,whose height field is+0x22. Existing/new visible counts are compared. Raw c may return before remaining updates;raw flag/height-cap/tail fields remain.

Base `src/main/func_020b37c4.c` SHA256 `167100e1feca6aac91c0564eafde045ed205b1551bae0e999fc5951b6ffa53ec`; proposed `e1a921f3cfadd2d22400ce46e35f447d62ce0ff0adece4816a9272c439533b91`. Full original main `0x20b37c4..0x20b38ec` SHA256 `f57045548b7fea79e5ebb18dda946f6817077c18c265e06a95223c307ef71df5`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b37c4 | o | list |
| parameter:func_020b37c4 | a | columnCount |
| parameter:func_020b37c4 | b | itemCount |
| local:func_020b37c4 | t | child |
| local:func_020b37c4 | v | previousVisibleRows |
| local:func_020b37c4 | u | newVisibleRows |
| typedef:O | O | UiListGridView |
| typedef:T | T | UiHeightView |
| field:O | f7c | child |
| field:O | f8c | hitRects |
| field:O | h94 | cellWidth |
| field:O | h96 | cellHeight |
| field:O | h9c | rowCount |
| field:O | h9e | columnCount |
| field:O | ha0 | itemCount |
| field:T | h22 | height |

### func_020b38ec — Visible row count

Previous getter count,minRows+0x98,requested rowCount and child+0x7c determine resize and child+0x34 byte store. Original early dereferences/truncation remain.

Base `src/main/func_020b38ec.c` SHA256 `2274467bf5b27887378334eac1ec173d32651b2b8fd02660aff6276a43f1b07a`; proposed `ac857f01f1007c34538cf6cb60d87e9fd1c7b82a380389cd89d778d5bf7a538b`. Full original main `0x20b38ec..0x20b3968` SHA256 `b9b855bd2f37fe4a45e2aeb45526c8a4500d6c053059061cf2837707b21ea527`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b38ec | o | list |
| parameter:func_020b38ec | n | rowCount |
| local:func_020b38ec | v | previousRows |
| local:func_020b38ec | k | minimumRows |
| local:func_020b38ec | p | child |

### func_020b397c — Visible column getter

List child+0x7c,byte+0x35;actual020b0e4c writes definition+0x12 there. DrawItems writes+0x36 instead. No field-layout edits.

Base `src/main/func_020b397c.c` SHA256 `fc2f9080ab4196cf826af7165f0ec7a719783dadab3c2755ceef1c8ffb2e4678`; proposed `0b5fb3ff6df666459e643c80eea29d5698fdaf7e88e1dceb93226baabe29cb2d`. Full original main `0x20b397c..0x20b3990` SHA256 `d0393d8784c2f383e7448eca4ba0b5f826d6746ce1d0aa8eb83aebfdd156a341`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b397c | o | list |

### func_020b39dc — Scroll offset synchronization

List scrollRow+0xa6/scrollColumn+0xa8 multiplied by cell dimensions+0x94/+0x96 to child x/y+0x1c/+0x1e. changed is boolean result. Short signed a/b/x/y retained;actual single formal and surplus callers unchanged.

Base `src/main/func_020b39dc.c` SHA256 `59601bb9d55c35b00ef172e6bd110602bb40368dbfb370fd8e7b56c0f77e8909`; proposed `4c26beb59301fcf85b5626954519e80978b14584ba941617dd7b3fbfbce32019`. Full original main `0x20b39dc..0x20b3a44` SHA256 `dd99afc193e6b9819c686b8493df89a46e055527ce6697e8366b13414c06dce7`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b39dc | o | list |
| local:func_020b39dc | r | changed |
| typedef:O | O | UiListScrollView |
| typedef:P | P | UiPositionView |
| field:O | f7c | child |
| field:O | f94 | cellWidth |
| field:O | f96 | cellHeight |
| field:O | fa6 | scrollRow |
| field:O | fa8 | scrollColumn |
| field:P | f1c | x |
| field:P | f1e | y |

### func_020b3cf8 — Navigation and visibility

List/keyMask plus Touch_GetPos output buffer and clamped visible row/column counts;changed is returned after observed old/current state comparisons. Three inline helpers have their own list parameter identities. Actual row/column/item/cell-height/hitrect fields only;all state bits,selector flags,masks,short arithmetic locals and unknown selection fields remain.

Base `src/main/func_020b3cf8.c` SHA256 `e915087f2de8acd6b3d0d465f1f65438eb50172fdcfc8e531cc8bd7da4cea20b`; proposed `1e2791ffe99becb6d2c6436c3e90ac433434acb02c509435d165be30a77ca026`. Full original main `0x20b3cf8..0x20b472c` SHA256 `0c4417a97c3a0a6b25bed2ae63ed7877e5e6f4d91412c9c1c719df2f1b91fda2`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b3cf8 | o | list |
| parameter:func_020b3cf8 | p9 | keyMask |
| local:func_020b3cf8 | pr | touchPosition |
| local:func_020b3cf8 | v4 | visibleColumns |
| local:func_020b3cf8 | v7 | visibleRows |
| local:func_020b3cf8 | r5 | changed |
| typedef:O | O | UiListNavigationView |
| field:O | f8c | hitRects |
| field:O | f96 | cellHeight |
| field:O | f9c | rowCount |
| field:O | f9e | columnCount |
| field:O | fa0 | itemCount |
| parameter:posf | o | list |
| parameter:limf | o | list |
| parameter:posB | o | list |

### func_020b472c — List input handling

List/keyMask flow through navigation;offsetChanged is actual one-formal scroll updater result,child comes from+0x7c. Only known column/item fields renamed;unknown key policies and a/b/x remain.

Base `src/main/func_020b472c.c` SHA256 `06ab1ebe8d9123878663e278635e26bf98e1d6ea6abcaa7711b81c9681408d7a`; proposed `843a842d49a2907a734068397dc2b65abc51788bc013bb36a7afa352c6468b2a`. Full original main `0x20b472c..0x20b48d4` SHA256 `568003883b0c3192cb7cb9f88d7540a45fab9972e0bb1f8b73c4981a11fa8b1a`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b472c | w | list |
| parameter:func_020b472c | k | keyMask |
| local:func_020b472c | p | child |
| local:func_020b472c | r | offsetChanged |
| typedef:W | W | UiListInputView |
| field:W | f7c | child |
| field:W | f9e | columnCount |
| field:W | fa0 | itemCount |

### func_020b49e8 — Scrollbar rectangles

List/controller argument and local rect feed actual HitRects_Add. Rc a/b/c/d are x0/y0/x1/y1,proved by HitRects_Add clamping and these coordinate assignments. Short x/y/y2 and unknown scrollbar flags/offsets remain.

Base `src/main/func_020b49e8.c` SHA256 `afa1138b3e216d9970ab3e88ea0776de733a3bf1ee7b72fffa9abc320fa0080a`; proposed `97513b66e2efeaefc7eceac2ec7b84c2a9de55a7b1604344bc55280e08f77670`. Full original main `0x20b49e8..0x20b4ad4` SHA256 `38835853434c280b2f9f9c968fa5f50b82fe903b482b32f6a403bcea3bd51100`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b49e8 | w | list |
| local:func_020b49e8 | r | rect |
| field:Rc | a | x0 |
| field:Rc | b | y0 |
| field:Rc | c | x1 |
| field:Rc | d | y1 |

### func_020b4ad4 — Grid cell rectangles

Element pointer comes from UiElement_FindById;rectangle endpoints come from base position and cell/element width/height. Rc physical coordinates share exact HitRects_Add model. Useful row/col/id/flags/cw/ch remain.

Base `src/main/func_020b4ad4.c` SHA256 `36008bf7aa76db460e391af0bb8d19eb5f727caa0e64597920679c856eccceae`; proposed `7f37088b580789d20ac63fc67d37f900e31efe5ba4fb748e6480eabd4817fcf3`. Full original main `0x20b4ad4..0x20b4c24` SHA256 `358dc3554767c039db2644eac8c8d800305530d204ae6c3bfecf28126561498b`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b4ad4 | w | list |
| local:func_020b4ad4 | r | rect |
| local:func_020b4ad4 | p | element |
| field:Rc | a | x0 |
| field:Rc | b | y0 |
| field:Rc | c | x1 |
| field:Rc | d | y1 |

### func_020b4c24 — List hit-rectangle initialization

The first argument is the list controller,second attached rectangle set,third element ID forwarded to the grid builder. Controller+0x8c stores that rectangle set. The full raw fourth argument branch and one-bit store remain distinct; flag/rest/padding stay unnamed.

Base `src/main/func_020b4c24.c` SHA256 `7f08e6c0b39ecdefa0c581da5c98bde16554c49293704eb093bbbb7033edefab`; proposed `99b45829cbc89c949ae5b6ea17ccab12dd6a327b0483ab8901cc02f4545e5156`. Full original main `0x20b4c24..0x20b4c84` SHA256 `4c0ad0f641d878e95f30c2af09c73ba88f3b8af17d658f3ce0d3aac2638a67a3`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b4c24 | w | list |
| parameter:func_020b4c24 | p | hitRects |
| parameter:func_020b4c24 | a | elementId |
| typedef:W | W | UiListHitRectView |
| field:W | f8c | hitRects |

### func_020b4c84 — Attached rectangle rebuild

Registration lookup result is wasRegistered;the same list,rectangle-set and element ID flow into initializer and optional unregister/register. Enabled byte is reset by initialization,not preserved.

Base `src/main/func_020b4c84.c` SHA256 `1cab9f0cf3375d32aca7a319cc076e8fb913e222738163dfa064e65bb2bcd11d`; proposed `caa45ce8986c10a7d8ed1dc8ff7877f0997d03ea7b872893badbc531f35134e0`. Full original main `0x20b4c84..0x20b4cec` SHA256 `08aaa528d9bcfbf77f8458e3b1d0418c41246157e1a737fa261728df42da2e6d`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b4c84 | w | list |
| parameter:func_020b4c84 | p | hitRects |
| parameter:func_020b4c84 | a | elementId |
| local:func_020b4c84 | t | wasRegistered |

### func_020b4d08 — Batch completion notification

The actual12-byte record has receiver+0,completionCallback+4,inUse+8,submissionEnded+9,pendingCount+0xa. This function checks ended,sends receiver message7,then clears inUse; no decrement here.

Base `src/main/func_020b4d08.c` SHA256 `f8482b5e340de4087f0f8ef8e4da58e9c4fec4104661c82a3f9697978b2b5dbf`; proposed `ae82d5ba947a6b001f756ba2b4e083eb20c2f32d605649998e13c0f425d04168`. Full original main `0x20b4d08..0x20b4d38` SHA256 `18e3dfed2d6c669c93890d0c22b4325c817bc33058886f5e97bb30d0c9280a8a`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b4d08 | s | batch |
| typedef:S | S | UiResourceBatchView |
| field:S | f0 | receiver |
| field:S | f4 | completionCallback |
| field:S | f8 | inUse |
| field:S | f9 | submissionEnded |
| field:S | fa | pendingCount |

### func_020b4d38 — Static batch reservation

Same12-byte model is traversed four times;first inUse==0 record receives the supplied message receiver,zero callback and pending/ended bytes. It reserves static storage,does not heap-allocate.

Base `src/main/func_020b4d38.c` SHA256 `1ace9eaaa2f571e16c20b3ba26ad3faec1de041c3c20fe7822b866ab098b6eb0`; proposed `460a2b062fd52adb445a53ad2d65b80170a2be8de27a7d6365542b0ad6ad1b51`. Full original main `0x20b4d38..0x20b4d90` SHA256 `adc9286b92e564ce9b2da17323502db1889f87e86fa95b4d20d02bfeedbd7274`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b4d38 | p | receiver |
| local:func_020b4d38 | s | batch |
| typedef:S | S | UiResourceBatchView |
| field:S | f0 | receiver |
| field:S | f4 | completionCallback |
| field:S | f8 | inUse |
| field:S | f9 | submissionEnded |
| field:S | fa | pendingCount |

### func_020b4d90 — Submission ending

Same actual batch layout. Marks ended and clears inUse if u8 pending count is zero;no idle-path notification.

Base `src/main/func_020b4d90.c` SHA256 `a7c30b326a38c2e117c7710e1eb06252a3b8cafef9d83019e8a6d5d3e2ab03cf`; proposed `86ac7ccd091c8dbd263836b8a32d710ebd42766a3b0c49561c2c16ccf611263d`. Full original main `0x20b4d90..0x20b4db4` SHA256 `eb6c1aa00ccb40b2321bf7bdd05b78542491c5aecc9c20d03bb7abba642eb732`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b4d90 | s | batch |
| typedef:S | S | UiResourceBatchView |
| field:S | f0 | receiver |
| field:S | f4 | completionCallback |
| field:S | f8 | inUse |
| field:S | f9 | submissionEnded |
| field:S | fa | pendingCount |

### func_020b4db4 — Texture batch request

Actual batch argument receives completion callback and u8 count increment before texture-name forwarding. Its S typedef is retained because S* is also an inaccurate original texture return type. Unknown third flags stay b.

Base `src/main/func_020b4db4.c` SHA256 `2fb5171848d3baa8aebd5824425fe853cbe0d652c87698c5cc7252bcb183ed6b`; proposed `4ca83ac9570532a02e3b71488121218d0dfc783f3b58272fe54c00fe8abf1218`. Full original main `0x20b4db4..0x20b4de8` SHA256 `2e705d44c3321af5ec7f0aeebc92af0d0a52ca62fa0ce1a03418a49327da6b3d`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b4db4 | s | batch |
| parameter:func_020b4db4 | a | textureName |
| field:S | f0 | receiver |
| field:S | f4 | completionCallback |
| field:S | f8 | inUse |
| field:S | f9 | submissionEnded |
| field:S | fa | pendingCount |

### func_020b4de8 — DSL batch request

Same record prefix is changed only by names. Resource name flows into the DSL path formatter. Generic S remains because original S* also describes the mismatched buffer return. Raw mode b stays unnamed.

Base `src/main/func_020b4de8.c` SHA256 `5069acff47ac1415fcc14718f5ff0a0e1d6f7c306774196fd0769e988435ff58`; proposed `0fb241734ef23209d77adc47dc38f12dc74788506b9fa0b1a46de1d769cac09e`. Full original main `0x20b4de8..0x20b4e18` SHA256 `91153d8c748845a0bd51594a9402dc44ba7abf5889cc5c53fadc315e8ec369ff`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020b4de8 | s | batch |
| parameter:func_020b4de8 | a | resourceName |
| field:S | f0 | receiver |
| field:S | f4 | completionCallback |
| field:S | f8 | inUse |
| field:S | f9 | submissionEnded |
| field:S | fa | pendingCount |

### func_020ca97c — Hit-rectangle registration search

Pointer compared to eight HitRects registration slots;NULL false. Conventional index i remains unchanged.

Base `src/main/func_020ca97c.c` SHA256 `9a4626da189dd9a92dda5ce45c90d40915b80c099fccdfe799a233f21c318026`; proposed `af8c963212acd73aadb69836b87913ac958624334025e5ff87313e55684e2694`. Full original main `0x20ca97c..0x20ca9bc` SHA256 `1877c24b745f733eecd40e2b6a5215388849c26553a35e33620273f7f017706f`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020ca97c | p | hitRects |

### func_020e19a0 — Shallow name pointer extraction

Resource data only renamed;out/max and useful i/n remain. Returns full count while writing at most max,entry+1 pointer arithmetic unchanged.

Base `src/main/func_020e19a0.c` SHA256 `e726338d829d2dae130760a0a3b0eaaa13d743953b0a6b818a0ce02f1862b659`; proposed `0eadfab1a968dabb062081653bc55c613fe358a35d586e643c559c82167eb567`. Full original main `0x20e19a0..0x20e1a00` SHA256 `b11e0a918001f8f9edefa882813a485608da77197cc46d4de17307458aae8cd6`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020e19a0 | a | resourceData |

### func_020e3a78 — Resource-load group polling

Group receiver+0x7c,payload+0x88,completed+0x84,entryCount+0x85 and dynamic-tail entries+0x94 are produced by actual message1 initializer. Entry/scanEntries variables traverse existing16-byte records;terminal states0/3/4 retained. Three-word ready message copies literal and writes payload;no all-success promise.

Base `src/main/func_020e3a78.c` SHA256 `c88330051a1f375e06c0ac4b33ee33e72cb4b04e167a252444ee876d2105fd67`; proposed `c34d99eb2464a0d6aa72a6e17d1c398fee6c58e0199eb2d3cfa58dd016b439f4`. Full original main `0x20e3a78..0x20e3eec` SHA256 `d7299d4a5232049079e88526da7ddf72486c8c3429cb77b841304d8e6a8365e4`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020e3a78 | o | group |
| local:func_020e3a78 | loc | message |
| local:func_020e3a78 | r5 | entries |
| local:func_020e3a78 | e | entry |
| local:func_020e3a78 | q | scanEntries |
| typedef:O | O | ResourceLoadGroupView |
| typedef:E | E | ResourceLoadEntry |
| typedef:L | L | UiReadyMessage |
| field:O | f7c | receiver |
| field:O | b84 | completed |
| field:O | b85 | entryCount |
| field:O | f88 | payload |
| field:O | e | entries |
| field:L | a | messageId |
| field:L | b | payload |

### func_020e3eec — Resource-load group cleanup

Same group completed/count/entry-array positions;entry traversal releases only state3 types. Unknown flags,resource identities and polymorphic entry words remain raw. Array[1] dynamic tail and padding stay exact.

Base `src/main/func_020e3eec.c` SHA256 `dc57aa3120e11003ba058aaecc2a8eb1980efe4e3b1d2d400050a85ca4adff45`; proposed `7b6ed8f689e7059105f7cc531050f13d55db1696a0c9b254abc56ca3929ae8b0`. Full original main `0x20e3eec..0x20e40bc` SHA256 `781582832fca1362b750abf71c26db1904bb3e7a63671dd6ec117ce81d3008ea`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020e3eec | o | group |
| local:func_020e3eec | e | entry |
| typedef:O | O | ResourceLoadCleanupView |
| typedef:E | E | ResourceLoadEntry |
| field:O | b84 | completed |
| field:O | b85 | entryCount |
| field:O | e | entries |

### func_020e40bc — Resource-load message dispatch

Group/message parameters and local aliases preserve separate identities. StartInfo is message[1] only in init case;its descriptor array/count/receiver/payload match StartWithPayload. needsBatch controls actual batch reservation/end;descriptor and shallow texture-name array feed observed requests. Group receiver/completed/count/payload/entries positions match poll/cleanup. Mixed locals a,n,x8/x9 and per-case duplicate q/s/nm remain unchanged.

Base `src/main/func_020e40bc.c` SHA256 `05ef868cff6c83556af3d6b6078f6ef6a58bcdf1aea553fe9078bef2137aa6e1`; proposed `0722d74730f3700ab8696adf211b84307f6e3193d4c547d68a13d8e5362c991e`. Full original main `0x20e40bc..0x20e4b98` SHA256 `ccd93fe8eafe85e5e6e5c06189df54d7c78302a91a7e3c38639c6b951801df14`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020e40bc | op | groupObject |
| parameter:func_020e40bc | mp | messageWords |
| local:func_020e40bc | o | group |
| local:func_020e40bc | m | message |
| local:func_020e40bc | p | startInfo |
| local:func_020e40bc | b | needsBatch |
| local:func_020e40bc | pool | batch |
| local:func_020e40bc | r6 | descriptor |
| local:func_020e40bc | bufd8 | textureNames |
| local:func_020e40bc | base | entries |
| local:func_020e40bc | b2 | textureEntries |
| typedef:O | O | ResourceLoadGroupView |
| typedef:E | E | ResourceLoadEntry |
| typedef:Blk | Blk | ResourceLoadStartInfo |
| typedef:Ent | Ent | ResourceLoadDescriptor |
| field:O | f7c | receiver |
| field:O | b84 | completed |
| field:O | b85 | entryCount |
| field:O | f88 | payload |
| field:O | e | entries |
| field:Blk | ents | descriptors |
| field:Blk | f8 | receiver |
| field:Blk | fc | payload |

### func_020e4b98 — Group startup message and descriptors

Descriptors/receiver/payload flow to completion/init messages and ResourceLoadStartInfo. needsLoading is set when readiness fails;expandedCount u8 counts expanded descriptors;textureCount is embedded-name count;groupLoadState only MsgGroup return;objectSize is original0x94 local. StartInfo fields descriptorCount/descriptors/receiver/payload at0/4/8/12. Message first word ID;dual-role remaining message words and general descriptor payload remain raw. Hidden-r0 zero-actual inactivity calls retained.

Base `src/main/func_020e4b98.c` SHA256 `f52d6acbcd4bed2d0ef0e4329e32cd075f162c1db542923cea2ab6015a0de813`; proposed `f92745a8fa0dbd5490168d2f4351379c68f9b190726fdf83a58ad3671cbc4508`. Full original main `0x20e4b98..0x20e4dd8` SHA256 `49ac20a09c7362383aebe21dabe5fb7f2344245499a4270b6343af65947de771`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020e4b98 | a | descriptors |
| parameter:func_020e4b98 | cb | receiver |
| parameter:func_020e4b98 | d | payload |
| local:func_020e4b98 | buf | textureNames |
| local:func_020e4b98 | s | startInfo |
| local:func_020e4b98 | loc | message |
| local:func_020e4b98 | ok | needsLoading |
| local:func_020e4b98 | cnt | expandedCount |
| local:func_020e4b98 | m | textureCount |
| local:func_020e4b98 | r | groupLoadState |
| local:func_020e4b98 | sz | objectSize |
| typedef:En | En | ResourceLoadDescriptor |
| typedef:L | L | UiLoadMessage |
| typedef:S | S | ResourceLoadStartInfo |
| field:S | n | descriptorCount |
| field:S | a | descriptors |
| field:S | cb | receiver |
| field:S | d | payload |
| field:L | w0 | messageId |

### func_020e502c — Referenced texture descriptors

Resource data supplies shallow name pointers,receiver is UI message receiver. TextureLoadDescriptor is the local8-byte type2 model,with u32 textureName+4;unused generic Q stays unchanged. Original20 arrays/full-count behavior retained.

Base `src/main/func_020e502c.c` SHA256 `eeb898502f2e7d1ea63091c0c843ec789c41c1e3a82aa0faf0f76d0f767e46f1`; proposed `6aea7cdd98a7aba03d85f161f5ee63a48b22355c4df1cf72c6ba1c97e14f588a`. Full original main `0x20e502c..0x20e50b8` SHA256 `636742ec3017749e1b9601ba96014c40c3206d4afac6d73f1c7f2a553c936696`.

| Scope | Old | New |
|---|---|---|
| parameter:func_020e502c | a | resourceData |
| parameter:func_020e502c | b | receiver |
| local:func_020e502c | ents | descriptors |
| local:func_020e502c | ids | textureNames |
| typedef:P | P | TextureLoadDescriptor |
| field:P | v | textureName |

## Unchanged owner

func_020b4cec has no parameters,locals,private typedefs or fields to improve. Its global pool alias is reserved separately;no scoped identity is fabricated.

## Exoskeleton verification and completion

Initial confidence was medium. Binding-role assumptions are confirmed by complete per-owner producer/receiver models and semantics.json. Physical-position assumptions are confirmed by133 exact field/layout receipts and original complete ARM envelopes. Novelty is confirmed by all34 durable maps plus5,416 archived/current TSV observations. The drawn-count interpretation was refuted and changed two proposals;the cached-parent/base-parent distinction was closed by the actual sole constructor caller and attachment body. All selected assumptions are resolved;unknown policies/tails are omitted rather than accepted risk. Confidence in this author packet is high,pending independent review and Root native/full-ROM verification. No production/Git/config/docs/tools/records mutation or build occurred.

## ui_locals_01_report.md

# UI locals01 author delivery

310 genuinely new scoped identities across39 productive owners;one initializer unchanged. Categories:60 parameters(3 inline helpers),72 locals,45 private typedefs,133 fields. Exact patch contains1633 identifier edits and no source/type/layout/expression/ABI repairs.

Frozen stage is actual461ea2d+Unit200+Unit27,not old461 bytes. Initial8,025 raw files and strict7,711-path reconstruction are preserved. All241 prior models/73 briefs are reusable by exact bytes.39 fresh scoped AST pairs plus199 unchanged input-pinned C receipts and3 unchanged assembly models cover the full graph. All133 field positions,424 qualified relocations/21 images/77 critical words,strict patch reversal,macros and futureUI41 namespace pass.

Earlier drawnCellCount proposals were corrected to processedCellCount for exactly field S.f36/local cnt in020b3208;the complete1,229-file prior draft/AST snapshot remains exact. Only that proposed owner was regenerated. Cached parent+0x80 is proved by the constructor's sole caller and later attachment,distinct from base parent+4. Mixed roles/returns,hidden and surplus arguments,unknown flags/modes/tails and all numerical quirks stay unchanged.

All34 durable maps/5,183 prior bindings and5,416 current/archive TSV observations screen without accepted identity overlap. One exact earlier self-copy is preserved with two documented precision variants;it is not counted as prior accepted work. UI41 whole-name reviewed table/mandatoryerrata are separate pinned inputs;no UI aliases applied in this packet.

Author validation passed;final independent scope approval and integrator39-owner matching/full ROM checks remain required. Core patch/map/manifest/components were frozen before the enclosing inventory;all exact inputs and actual dynamic Python3.9 provenance are pinned by final_metadata.json. No production/Git/build/config/docs/tool/record changes.

## ui_locals_01_independent_report.md

# Independent UI locals01 review

PASS: approve the exact frozen39-file patch080fe853ff982c43907b9b0d8c83dfb260ce7454ae7cd8df52f926a559932a64 and310 primary map rows88105d049fe95112a3aed5f6095a8efc57a701bac745b3a381493258e307081d. Zero fixes,drops or blockers. The unchanged initializer remains omitted. Apply the scoped patch before the separately approved UI41 whole-name aliases.

Semantic review read every310 proposed identity in its complete actual base/proposed body,definitions and receiving models. The previously independently reviewed241 model bodies/callers and original-ROM envelopes were reused only after exact source/header equality;all39 productive bodies were freshly reread and analyzed. Labels come from real file/cache/request/batch producers,descriptor/message consumers,grid geometry and callback rendering—not the proposed function names. All133 field positions,size/alignment and original types are freshly checked from actual ARM layouts. Cached parent+0x80 is proved through sole constructor caller020b0e4c and later actual attachment020b20d0;it is distinct from base-node parent+4. No field name covers an unproved backing tail. Original entries[1] and all opaque members remain unchanged.

Fresh independent Clang ARM analysis proves the exact declaration/member/reference/type/control/order/call/macro/capture graph for39 pairs:2,567 references,237 calls,4,434 typedef-reference edges,17,572 expanded tokens and1,633 selected identifier changes. Strict patch replay reconstructs all39 proposed bytes without fuzz;lexical inverse restores every original byte,including whitespace/comments/strings/directives. All unselected declarations remain spelled exactly,apart from22 explicitly linked RecordDecl tags belonging to selected private typedef cohorts. Actual ownedTagDecl/RecordType graph targets prove those22 relationships;they are separately counted,not new primary map rows. There are zero selected macro references/argument edits. All39 ARM record layouts and133 selected member positions are exact.

All8 held limits remain. In particular020a3f2c o retains its mixed address/index role;the two batch request wrappers retain S and their mismatched S* return prototypes. FileRecord-versus-buffer results,void/r0 forwarding,surplus arguments,one-bit/full-value branching,partial transfer clearing,u8 counts,unchecked20-element storage,terminal4 acceptance and state3-only cleanup/cancellation semantics are unchanged. Numeric category/policy/flag labels and unknown tails are not expanded.

Independent enclosing checks rehash all11,585 frozen author artifacts and8,025 original raw files. All34 durable maps/5,183 prior rows are disjoint after actual registry alias normalization. The5,416 frozen current/archive TSV paths/317 unique contents and1,276 scoped maps were independently parsed,including129 legacy old_identifier/new_identifier headers. One observed old UI310 map is an unpublished self-proposal,not prior accepted work. The early49,435-byte observation,archived163,257-byte firstAST map and final166,140-byte map are separately pinned;only two proposed counter names changed. All1,229 historical draft artifacts are preserved and rehashed. See the mandatory counting/chronology companion.

Actual source-stage proof preserves initial461ea2d+Unit200+Unit27 and independently checks all7,711 current paths after coordinator head-only4349ad8f and gate28 advance5614d7e8. All241 original model source/ROM envelopes remain exact. All21 images/9,945 bounds/424 qualified references and77 critical original ARM words retain the prior independent proof;the77 words were freshly checked again here. All40 owner brief inputs remain exact. Root owns compiler-backed39-owner matching and final fullROM gate after application.

The hypothetical UI41 global projection preserves every scoped binding/type/layout and adds no private/global identifier capture;portable path/object casefold checks pass. No global alias/data proposal or path movement is made by this scope. Python3.9.6 and actual executable hashes/Clang flags/version are recorded;the current xcrun backend path/hash is additive provenance and is not retroactively attributed to older compiler runs. Independent harness failures/strict-tag discovery are preserved separately,with no changes to frozen author components. No author validator was imported/executed,and no production/Git/build/config/docs/records mutation occurred.

## ui_extra_01_independent_errata.md

# Mandatory UIExtra01 review clarification

The frozen author table and evidence remain unchanged. All41 first-four-column tuples are approved. Apply the reviewed table’s corrected fifth column for `func_020b3208` / `UiList_DrawItems`.

The original reason and evidence lines312/326 call child byte+0x36 a “drawn-cell byte”. Read this as a processed intersecting-cell count, including callbacks returning0; it does not establish successful drawing. The complete source increments it before the callback-zero path skips the renderer and x step. Original ARM at020b334c calls the callback;020b3350/54 branches on its result;020b3358..64 increments the same byte and skips to020b341c. The nonzero branch also increments it at020b33ec..f8. Register r5 points to child+0x36 at020b32e4.

Visible-column byte+0x35 is separate: the original producer020b0e4c copies definition+0x12 into it, and020b397c reads it. No source, prototype, field name, expression, layout, control flow or ABI change is authorized. Keep this clarification with any durable copy of the frozen evidence/report. Exact old/new row hashes and primary source/ROM words are in `ui_extra_01_independent_errata.json`.

## ui_locals_01_independent_chronology.md

# UI310 review chronology and counting companion

The approved exact patch has310 primary selected map rows:60 parameters(57 owner and3 private inline),72 locals,45 private typedef cohorts and133 private fields,across39 productive owners. The40th owner020b4cec is unchanged. Its1,633 identifier edits also include22 associated named RecordDecl tag declarations. These22 tags are independently linked by actual ownedTagDecl/RecordType identities and preserved as a separate metric;they are not22 extra map rows or recounted scope work. No arbitrary same-spelling tag rewrite is authorized.

Three immutable actual map stages are distinct:

- Earlier unpublished310map observed in the whole-UI independent review:49,435 bytes,SHA256 a55a260ce75f7e759bcf3a8f16a4a310d7862ea988e21804fc9bd1dcca062dad. Evidence was shorter.
- Author’s archived first310AST draft:163,257 bytes,SHA256326cab76f9d91036457919e66a948de8b7be2d3226a39c7aae8cf82ce2e1f637. Evidence had expanded. It has the same310 mapping first-four tuples as the earlier observation.
- Final reviewed map:166,140 bytes,SHA25688105d049fe95112a3aed5f6095a8efc57a701bac745b3a381493258e307081d. Only the S.f36 and local cnt proposed names in020b3208 change from drawnCellCount to processedCellCount;the23 evidence sentences in that owner also reflect the corrected wording.

All three preserve the same310 original declaration identities. Neither older table is a prior accepted scope. All1,229 archived draft artifacts were rehashed;their original39 AST runs are historical,not relabelled as final processed-cell runs. The counter increments for an intersecting cell even when callback returns0 and skips rendering and x stepping. Carry the separate mandatory UIExtra01 reason/evidence erratum with its whole-function evidence;the scoped proposal already uses the corrected names.

Initial actual source is461ea2d plus exact Unit200 patch65118d7f then approvedUnit27 aliases22f8e5ac,with UI41 unapplied. Initial8,025 author raw files and independent7,711 current production paths are immutable. Coordinator HEAD4349ad8f was a commit-only notice;later fullROM gate28 advanced main/NAMING to5614d7e80896476cf570853c3a78c449fa69b03d without changing audited source/config/registry bytes. This review independently rechecked the physical bytes rather than inferring from HEAD.

Keep all8 scoped limits: mixed texture-address/index formal, mismatched S* wrapper returns,unknown mode/extra bytes,selection policies,polymorphic entry words,opaque transfer pair contents,unknown render-context words,and useful/foreign placeholders/padding/tails. Void physical-r0 forwarding,surplus/omitted operands,u8 wrapping,partial transfer clearing,cancellation without decrement/notification,idle release without notification and terminal-state/error distinctions remain exact.

The old UnitExtra02 UI hold and its stronger whole-operation/pool closure remain in the separate independently reviewed UIExtra01 packet;this scoped work adds no formal global decision or canonical-drop exception. Any durable copy must retain this counting/chronology companion and the independent scope report,not merely the map.

## ui_extra_01_unresolved.tsv

```tsv
func	func_020b31e8	func_020b31e8	drop	Controller callback is a no-op/Stub_ReturnZero dispatcher; callback position alone does not establish a useful complete operation.
func	func_020b20d0	func_020b20d0	drop	Shared hierarchy attachment has a four-child capacity branch followed by unconditional parent/flag updates; separate tree contract, no ownership guarantee.
func	func_020b3ce8	func_020b3ce8	drop	Returns totalColumns*verticalScroll only, omitting horizontal offset; a general viewport-base index name would overclaim.
func	func_020b3a44	func_020b3a44	drop	Selection/window correction includes asymmetric quotient assignment; retain exact policy until full producer/consumer closure.
func	func_020b3c50	func_020b3c50	drop	Selection backtracking does not establish a universal clamp for invalid/empty ranges.
func	func_020b3990	func_020b3990	drop	Combines style-dependent height/minimum rows with item-count forwarding; policy remains unresolved.
func	func_020b1834	func_020b1834	drop	Resets field14 only in kind3 nodes; semantic meaning of field14 is not established.
func	func_020a391c	func_020a391c	drop	Writes raw file header byte3; pointer-valued context reaches its u8 operand, no proved header/enum meaning.
func	func_020a3250	func_020a3250	drop	Texture data setup/transfer preparation has unproved format/category/flag branches; no subtype label.
func	func_020a4d00	func_020a4d00	drop	Cell intersection predicate is referenced by drawing; exact standalone geometry contract is outside the fixed briefed partition.
```

## ui_locals_01_unresolved.tsv

```tsv
function_symbol	reason
func_020a3f2c	formal o is both initial texture address and later request-slot index;retain its generic identifier rather than choose one false uniform role.
func_020b4db4 / func_020b4de8	S is both actual batch input view and mismatched texture/buffer return typedef;retain S,do not repair prototypes or pretend homogeneous return semantics.
func_020a477c	Descriptor mode/extra bytes and overwritten request+0x10 mode/context remain raw;no heap/format/color category guess.
func_020b3cf8	Unknown selection-policy fields,raw masks/state bits and asymmetric correction behavior remain unnamed;only existing exact controller/count/touch roles selected.
func_020e40bc	Mixed case locals a/n/x8/x9,duplicate q/s/nm and polymorphic descriptor/entry words remain generic;do not force resource-category,ownership or unit meanings.
func_020a34f8	Transfer-pair a/b content identities and bookkeeping words stay opaque;only actual transfer-view/traversal names selected.
func_020b3208	Render-context extrema/depth and child+0x3c/+0x44 meanings remain raw. Processed-cell counter is not successful-render count.
all40	Foreign prototype placeholders,padding/opaque tails,useful short indices/components and unsupported flags/modes remain unchanged.
```

## ui_extra_01_observations/prior_leads/build/research/names/naming-pass1/unit_extra_02_unresolved.tsv

```tsv
func_020b5060 / func_020b50cc	Actual type predicates compare property6 against0x5c..0x61 or0x34.	No primary producer/resource model establishes useful category labels; numeric-only category naming is held.
func_020b51d4 / func_020b5254	Actual eligibility predicates combine data properties0x7f/0x59 or ability-ID0x36a.	Their complete effects are read, but the underlying policy/capability identity remains unproved.
func_020b546c	Filtered slot selection sorts units by one-based index, then applies0xf8..0xfe selector branches and raw flag priorities.	Comparator is proved and proposed separately; selector/faction/priority policy remains numeric, so the broad selector operation is held.
func_020b58bc	Returns Battle_GetContext()+0xc918 word for the0x7f selector branch.	Need the actual producer and all consumers before naming the stored unit/context role.
func_020bbb00	Complete ability-index/status resolver feeds progress-pointer lookup; maps ability ranges/tables and numeric eligibility outputs.	Byte-index/-2/null mapping is now primary support, but exact category/search-policy labels remain opaque; no whole-function proposal here.
func_020baa44	Actual teardown separately unlinks/clears slot/unit fields and removes a battle pointer, with flag-dependent storage retention.	Old Unit01 research lead remains exact; no free/destroy/lifetime claim is made from its callee list.
func_020b4c24 / func_020b4c84 / func_020b4cec..func_020b4de8	Separate hit-rectangle and four-record async texture callback group found during reconnaissance.	Outside this coherent Unit partition; its full async ownership/cancellation and callback contract needs a separately announced investigation.
```

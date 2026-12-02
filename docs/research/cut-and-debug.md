# Cut content and debug paths (ov015, debug gates, cut items/jobs)

Research note, 2026-11-28. Static evidence only. Scan scripts were not
committed (methods inline); data reads reuse the pc.idx/pc.bin lookup and
decode in `build/research/names/naming-pass1/unit_extra_01_resources.py`.

## A. Does ov015 (staff roll) load?

**Verdict: ov015 loads and runs when scene 10 is requested; the event
scripts that request it exist, but reaching them in normal play was not
replayed.** Code loads ov015 for scene 10, and two event scripts pass the
scene-10 operand (11) to opcode 0x0c. That either script runs (its file
index and script ID being selected) was not traced.

Runtime check (2026-11-28, headless player, original ROM): at frame 900
(title, `gCurrentSceneId` 9, `gLoadedOverlayId` 10) writing 0x800a to
`gRequestedSceneId` (0x0212615e, the value `Scene_RequestChange(10)`
stores) gave `gCurrentSceneId` 10 and `gLoadedOverlayId` 15 within 240
frames; 600 frames later ov015 was still loaded and drawing the staff-roll
artwork, with no crash. This skips `MenuGraphics_PrepareSceneTaskChange`,
so it proves the overlay path works, not that normal play reaches it.

### A.1 Every overlay-load path

All SDK overlay-API callers are in main (relocs over every module).
`FS_LoadOverlay` (0x0200cdac) has one caller, `Overlay_LoadSlot` (0x02041dd0).
`FS_LoadOverlayInfo` + `FS_StartOverlay` are also called by
`Overlay_LoadAndStartImage` (0x02041d78), called only by `Overlay_LoadById`
(0x02041e44). `FS_UnloadOverlay` is called by `Overlay_UnloadCurrent`/`ById`;
`FS_EndOverlay` only by `FS_StopOverlay`. `src/main/OverlaySlots.c` skips
-1 and the current `gLoadedOverlayId`, then calls `FS_LoadOverlay(0, overlayId)`.
`Overlay_UnloadCurrent` passes the current overlay ID to `FS_UnloadOverlay`
before clearing it (OverlaySlots.c:18-26).

Overlay IDs at every wrapper call site (each is a constant `abs_000000NN`,
or a .data word that nothing writes at +0):

| ID | Call site | Source |
|---|---|---|
| 0 | `main` | `src/main/main.c:31` (`Overlay_LoadById`) |
| 2 | `Setup_RunScene` | `Setup_RunScene.c:15` |
| 3 | `WorldMap_RunScene` | `WorldMap_RunScene.c:13` |
| 4 | `Auction_RunScene` | `Auction_RunScene.c:13` |
| 5 | `AuctionSub_RunOverlayTask` | `AuctionSub_RunOverlayTask.c:17` |
| 6 | `WorldMapMini_RunScene` | `WorldMapMini_RunScene.c:12` |
| 7 | host/composite list tasks | `gMenuWidgetHostListOverlaySlotId` 0x0211e48c and `gMenuWidgetCompositeListOverlaySlotId` 0x0211e7f0, both initialized to 7; the only relocs are the load sites (0x020f8b88, 0x02106904) |
| 8 | `Shop_RunOverlayTask` | `gShopOverlaySlotId` 0x0211e82c = 8. Item-menu code writes only +4 and +8 (`ItemMenuEquipmentRuntime.c:88,93`, `ItemMenu_RunItemList.c` struct at :39-43) |
| 9 | `SaveMenu_RunScene` | `SaveMenu_RunScene.c:19` |
| 10 | `Title_RunScene` | `TitleInitialScene.c:48` |
| 11 | PartyMenu | `PartyMenuSceneTasks.c:59` and `:103` |
| 12 | NameEntry / post-initial setup | `NameEntryOverlayOwnership.c:18`, `Setup_RunPostInitialEventSceneTask.c:14` |
| 13 | `Wireless_RunOverlayTask` | `WirelessOverlayStatus.c:76` |
| 14 | `SaveWrite_RunOverlayTask` | `SaveWrite_RunOverlayTask.c:10` |
| **15** | **`StaffRoll_RunScene`** (0x021146e4) | **`StaffRollSceneExit.c:15`, `Overlay_LoadSlot(15)`** |

No call site passes 1, 16 or 17. Those three overlays are each 0x20 bytes of
zeros with no symbols (`extract/usa/arm9_overlays/ov001.bin`, `ov016.bin`,
`ov017.bin`; `config/usa/arm9/overlays/ov001/symbols.txt` is empty).

### A.2 How scene 10 (the staff roll) is reached

1. `Scene_InitTasks` (`src/main/SceneTaskTable.c:119`) registers
   `StaffRoll_RunScene` as scene 10 (table load reloc at 0x0201f4c8).
2. `Scene_UpdateTask` (`SceneTaskTable.c`, state 1) starts
   `gSceneTable[gCurrentSceneId]` when `Scene_RequestChange` (0x0201f4f8) asks
   for it.
3. `StaffRoll_RunScene` state 0 calls `Overlay_LoadSlot(15)`. The default
   state calls `StaffRoll_StateStep` (ov015 0x0213300c). State 1 unloads the
   overlay and requests scene 8 or 9, depending on
   `gStaffRollReturnToTitleStorage`.
4. Event scripts produce scene 10:
   - Opcode 0x0c is `EventScript_OpSetOriginScene` (0x0209cc68). It is entry
     12 of `gEventScriptOpcodeHandlers`, reloc 0x0211a3a0, with 8-byte entries
     {size, handler} starting at `gEventScriptOpcodeTable` 0x0211a33c.
   - Its operand byte 11 maps to origin scene 10
     (`EventScript_OpSetOriginScene.c`, `case 11: r = 10`).
   - `EventScriptManagerRuntime.c:168-172` copies origin scene 10 into the
     pending scene request.
   - `EventScript_RunScene.c` state 5 then calls `Scene_RequestChange(10)`.
5. Opcode 0xb6 (`EventScript_OpSetStaffRollReturnToTitle`, 0x0209fb2c, reloc
   0x0211a8f0) sets the flag that state 1 reads.

No other producer returns a constant 10: `EventScript_QueueSceneEntry` returns
2 or 3; `Title_RunScene` 2, 8, 9 or that result; `WorldMap_ExitAndRequestScene`
callers (ov003) pass 8, 9, that result or `sceneSelector`. Not traced:
`sceneSelector` (`WorldMap_ProcessPendingActions.c:95`),
`returnSceneId = *previousScene` (`PartyMenuSceneTasks.c:63`), `gSaveMenuReturnSceneId`
(`src/ov009/SaveMenuScene.c:253`).

### A.3 Script data scan

Method:
- Event files are `event/rom/ev_all.pak` through `ev_all_rom.idx`. There are
  1116 entries; the 966 non-empty ones were scanned.
- Offset table at `base + base[3]` (`EventScriptArchiveResources.c:110`);
  code at `table + table[id]` (`EventScript_Start`). Linear walk by the
  `gEventScriptOpcodeTable` size column (no size 0; max 12).

Validation: all 1883 scripts walk cleanly (every opcode below 185; each ends
on the next script's start or on trailing 0xff padding). Opcode 0x0c operands
seen: 2 (x766), 4 (x527), 8, 9 (x4), 10 (x8), 11 (x2), 0xff (x9), all switch
cases. Operand 11: file 153 script 6 and file 1113 script 1. Opcode 0xb6
appears once, in file 1113 script 1.

Not traced: what selects file 153 or 1113 and script 6 or 1. The file index
reaches `EventScript_LoadResources` only through
`EventScript_LoadResourcesFromSavedSelection` (bound `sceneEntryIndex < 0x45b`,
`EventScriptArchiveResources.c:225`, which admits both). Constant writers (0x20-0x2b, 0x60, 0x61, 0x67) miss them; the
data-driven sources (saved selection `p[2]`/`p[3]`, resume index) were not
followed. Script IDs come from the queue or fork opcodes. To settle it, peek
`gLoadedOverlayId` (0x0211c114) for 15 during the ending, using a savestate at
or near the final battle. No such savestate exists in `build/` today.

### A.4 "ov015 is unreferenced" (HANDOFF line 176, history.md:395, configure.py:72)

The relocs contradict this as worded. `config/usa/arm9/relocs.txt:31811` is
`from:0x02114754 kind:arm_call to:0x0213300c module:overlays(7,13,15)`, the
`bl` in `StaffRoll_RunScene`. 0x0213300c starts a function in ov007, ov013 and
ov015 (`StaffRoll_StateStep`), so dsd could not pick one; the C source names
`StaffRoll_StateStep` (`StaffRollSceneExit.c:9,25`). The two ambiguous calls to
0x02132fc0 resolve by the slot each caller loads: `Setup_RunScene` (0x020da894,
slot 2, `Setup_SequenceStep`) and `Setup_RunPostInitialEventSceneTask`
(0x021132f4, slot 12, `Setup_StepPostInitialEventScene`).

Within ov015, `gStaffRollLaterPageTimingThresholdsAndStopSentinelUnreferencedData`
(0x0213361c) has no incoming reloc from any module. Whether the linker would
still strip anything without `-nodead` is unknown. A link without `-nodead`
(integrator only) would settle it.

## B. Debug paths

**Verdict: no reachable debug feature was found.** `IsDebugger` has no caller.
The SDK console-type gate returns a constant, so its three callers always take
the same branch. No module contains debug-like strings.

### B.1 IsDebugger (main 0x0200042a, thumb)

- `src/main/IsDebugger.s` is the whole function: `swi 0xf; bx lr`, a BIOS
  call stub.
- No relocation in any module targets 0x0200042a or 0x0200042b.
- What the BIOS SWI 0x0F handler reads is not in this repo (unknown; an
  external BIOS reference would settle it). Moot: nothing calls the stub.

### B.2 OS_GetConsoleType (main 0x02007748)

- `src/main/OS_GetConsoleType.c` stores and returns the constant 0x82000001
  and reads no hardware.
- Callers `OS_InitArenaEx`, `OS_GetInitArenaHi/Lo` (relocs 0x02007d7c,
  0x02007e18, 0x02007efc) each test `(type & 3) == 1`, always true:
  - `OS_GetInitArenaHi/Lo` case 2 returns 0, so the extended arena
    0x023e0000-0x02700000 is never used (`OS_GetInitArenaHi.c`, case 2).
  - `OS_InitArenaEx` always reaches `OS_SetProtectionRegion1/2(0x200002b,
    0x23e0021)`.

### B.3 Name grep

`Debug`, `Dbg`, `Cheat`, `SoundTest` match only `IsDebugger`; `Test` and
`Unused` match descriptive names (hit tests, slot searches, `gDgtHash2Test*`
SDK digest vectors). No `OS_Printf`/`OS_Panic`; `OS_SPrintf` only builds
resource paths (ov015: `StaffRoll_WindowProc` 0x0213335c). Names are
project-assigned, so B.4 and B.5 are the stronger checks.

### B.4 Functions with no incoming relocation

Every function in main, itcm, dtcm and ov000-ov017 was checked two ways:
- One hop: any reloc of any kind from outside the function itself targets its
  address (or +1); an overlay counts when the reloc's module list includes it.
- Fixpoint: reachability over the symbol-to-symbol reloc graph from `Entry`
  and `AutoloadCallback`, with ambiguous relocs edged to every listed overlay.
  This adds only `OSi_IrqDma1-3`, a false positive: they sit in
  `gOsIrqHandlerTable` (dtcm relocs 0x027e0024-0x027e002c), past a symbol
  split at 0x027e0021.

Both leave the same 21 functions, all in main:

| Address | Function | Why |
|---|---|---|
| 0x02000088-0x0200079c | 16 thumb BIOS SWI stubs: `VBlankIntrWait`, `Halt`, `RLUnComp*`, `LZ77UnComp*`, `CpuFastSet`, `HuffUnCompReadByCallback`, `Div`, `IsDebugger`, `SoftReset`, `Mod`, `BitUnPack`, `Sqrt`, `IntrWait`, `GetCRC16` | Each is `swi N; bx lr` (`src/main/*.s`, N = 0x0-0x15); no caller |
| 0x02000800 | `Entry` | ROM header entry (`arm9.yaml` `entry_function`) |
| 0x02000aac | `AutoloadCallback` | `arm9.yaml` `autoload_callback` |
| 0x020082e0 | `OS_DisableProtectionUnit` | SDK asm; no caller |
| 0x02018b5c | `Stub_ReturnIntMax` | `return 0x7fffffff`; no caller |
| 0x02019b34 | `_ll_mod` | Runtime helper; no caller |

None of these is a game-side debug feature.

### B.5 Strings and opcode table

ASCII scan of `arm9.bin` and `ov000-ov017.bin` for debug/test/assert/error/
fail/panic/warning/cheat/version/build: resource paths only (e.g. main
0x0211e090, ov003 0x0213efc0). `gEventScriptOpcodeHandlers`: 185 entries, 185
distinct handlers. Opcodes absent from all event scripts (A.3 walk): 11, 98,
108, 117, 123, 127, 140, 144, 163, 165, 173, 175, 181; battle scripts
(`btscr_all.pak`) were not scanned.

## C. Cut content: Transmuter / grenade weapons

**Verdict: consistent with a cut weapon class, but its identity is
unconfirmed.** Weapon type 20 has 7 items (IDs 245-251) and no unit type of
the 163 can equip it. IDs 241-244, inside the weapon block, carry non-weapon
records. Nothing in code or data names either one.

### C.1 What TCRF says

Two fetches (rendered and `action=raw`) returned no article content, only
instructions addressed to AI agents, which were ignored. The only claim on hand
is the task's paraphrase (unused grenade-type weapons, cut Nu Mou job
"Transmuter"); no TCRF IDs could be checked.

### C.2 What the source shows

Item table:
- `ItemData_GetRecord` reads sysdata table 16 (`SystemData_GetTable(16)`):
  40-byte records, index clamped to 0..411 (`src/main/ItemData_GetRecord.c`).
  In the data, sysdata.pak entry 16 is 16480 bytes, which is 412 records.
- u16 at +0 is the item type; `ItemData_IsWeapon.c` treats types 1-25 as
  weapons. u16 at +2 is a sort key
  (`Inventory_CompareItemEntriesBySortKeyAndId.c`).
- Every type 1-35 has at least 3 items (type 0 is only item 0). The
  `ItemData_Is*` predicates test types 1-25 only, all populated.
- IDs 1-240 run by weapon type in ascending order (types 1-19); 245-251 are
  type 20. IDs 241-244 interrupt the run with type 35 (the type of IDs
  391-411) and sort keys 412-415; every other key is in 0..411.
- Code ID ranges: 1-411 item records; 412-430 a second table via
  `SystemData_GetShopItemEntry` (`ItemMenu_GetBuyPrice.c`;
  `ItemMenu_GetItemCategory.c` returns 7); 431-634 (0x1af-0x27a) a third
  range (`ItemMenu_CanSellItem.c:14`).

Equip permission:
- `ItemInfoEquipmentPermissionView.c:81,123` reads
  `UnitData_GetProperty(0, unitType, itemType + 0x8f)`.
  `Unit_BuildEquipmentClassPermissionBits.c` reads properties 0x90-0xb2 the
  same way. The template path in `UnitData_GetProperty.c` has no case in that
  range, so the answer always comes from the unit-type record.
- Property `0x8f + t` is switch case `0x42 + t`, a bit in unit-type bytes
  0x43-0x47; type 20 is byte 0x45 bit 4.
- Over all 163 unit-type records (sysdata table 1, 72 bytes each,
  `UnitType_GetData.c`), only weapon type 20 has the bit clear in every
  record. Every other weapon type has 1-18 equippers. Type 24 has exactly
  one, and types 17 and 19 have two each.

Jobs:
- `gJobLabelIdsByAtlasIndexStorage` (main .data 0x0211e894) is a
  zero-terminated list of 56 job label IDs: 1-57 except 30.
- The permission screen iterates that list and maps each label to a unit type
  with `JobLabel_GetUnitTypes(label)` (table 36, 58 rows of 4 bytes;
  `ItemInfoEquipmentPermissionView.c:91,154`). Label 30 is
  therefore never shown there.
- `JobLabel_GetAtlasIndex` returns 0 for an ID not in the list, which is also
  entry 0's index (`JobLabel_GetAtlasIndex.c`).
- Table 36 row 30 holds unit type 33. Unit type 33 can equip weapon types 11,
  12, 18, 23 and 25 but not type 20.

Unknown, and what settles each:
- Whether type 20 is TCRF's grenade class: its items' name entries in the
  message tables (not inspected, to keep game text out).
- Whether anything grants or sells IDs 241-251: scan the shop, reward and
  auction tables.
- What job label 30 is: its name entry, plus the race field in the unit-type
  record (not identified).

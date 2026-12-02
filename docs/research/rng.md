# RNG

All random numbers in the ARM9 code, from the matching C in `src/`. Addresses are from `config/usa/arm9/**/symbols.txt`; call counts are the `relocs.txt` entries whose `to:` is the generator. The predictor is `tools/rng.py` (tests: `tools/tests/test_rng.py`). Evidence from the headless player was read on 2026-11-28 from the local savestates `build/st_*.state`.

## Generators

Six generators. Each has its own state; none shares state with another.

| gen (`rng.py --gen`) | state | step | output |
|---|---|---|---|
| main | `gRngState` 0x02126004, 24 bytes: u64 s, u64 m, u64 a | s = m*s + a mod 2^64 | `Rand_NextU32` returns s >> 32 |
| efx | `gRandLcgState` 0x027e12d0 (DTCM), 24 bytes, same layout | same | `Rand_NextBelow(n)`: ((s >> 52) * n) >> 12 |
| msl | `gMslRandState` 0x0211bd2c, u32 | x = x*0x41c64e6d + 0x3039 mod 2^32 | `rand` returns (x >> 16) & 0x7fff |
| battle | battle context + 0xc944: u32 s, m, a | s = m*s + a mod 2^32 | `Battle_NextRandomU16` returns s >> 16 |
| actor | unit actor + 0x10: u32 s, m, a | same | `UnitActor_NextRandomU16` returns s >> 16 |
| wireless | `gWirelessRngState` 0x0213e570 (ov013), u32 | x = x*0x10dcd + 0x3039 mod 2^32 | caller uses x & 0xff |

### main: Rand_Init 0x0201eb38, Rand_NextU32 0x0201eb88

- `src/main/RandState.c:14-17` (Rand_Init): s = the u32 at 0x027ffc3c (zero-extended), m = 0x5d588b656c078965, a = 0x269ec3. (External, not established by this repo: these are the NitroSDK `MATH_InitRand32` constants.) m mod 4 = 1 and a is odd, so the period is 2^64.
- `src/main/RandState.c:22-23` (Rand_NextU32): one 64-bit multiply-add, return the high word. The function takes no argument. Callers that pass one (`Rand_NextU32(0)`, `BattleUnitAiRuntime.c:186` (Battle_InitializeUnitAiRuntime) passes `i`, `SaveMenu_EncodeMainPayload.c:18` passes three) are ignored. m and a are read from RAM on every call, and only `Rand_Init` writes them.
- Only `Rand_Init` (0x0201eb78) and `Rand_NextU32` (0x0201ebc4) reference `gRngState` (2 `load` relocs); no reloc in any module targets an address inside it (0x02126004-0x0212601b).
- Wrappers on this stream:
  - `Rand_NextU16` 0x02049d5c returns the low 16 bits of the u32 (`Rand_NextU16.c:5`).
  - `Rand_GetTernarySign` 0x020c12a0: r = u32 % 100; r > 50 gives -1, r < 50 gives 1, r == 50 gives 0 (`Rand_GetTernarySign.c:5-9`).
  - `Rand_GenerateScaledSignedOffsetPair` 0x020c7128: two values, each `u32 % |v| + 1` with the sign of v, where v = field * scale / 100. It takes 0 to 2 draws (`Rand_GenerateScaledSignedOffsetPair.c:30-41`).
  - `ScriptBuiltin_GetRandomU16` 0x0203b8ac: n = u32 % 20 + 1, then n more draws. Only the last draw, as (u16), is stored in the script VM result (+0x208). That is 2 to 21 draws per call (`ScriptBuiltin_GetRandomU16.c:8-16`).

### efx: Rand_SeedLcg 0x01ffe318, Rand_NextBelowForEffects 0x01ffe35c, Rand_NextBelow 0x01ffe3bc (ov000)

- `src/ov000/RandLcgRuntime.c:11-16` (Rand_SeedLcg) writes six u32s: s = seed sign-extended (`seed >> 31` on an s32), then the same m and a as main.
- Its only caller is `EfxSceneRuntime.c:73` (Efx_InitializeSceneRuntime), which passes the constant 0x11b9. `Efx_InitializeSceneRuntime` 0x02026454 has 8 callers: `EventScript_StartSceneQueue`, `WorldMap_Init` (ov003), `Auction_InitializeRuntimeResources` (ov004), `WorldMapMini_Initialize` (ov006), `Title_Initialize` (ov010), `Efx_InitializeSceneRuntimeThunk` (ov011, pointer), `Setup_StepPostInitialEventScene` (ov012), `StaffRoll_StateStep` (ov015).
- The two `Rand_NextBelow*` functions have identical bodies. Each returns 0 without stepping when n == 0. Otherwise it steps and returns `((s32)((s >> 32) >> 20) * n) >> 12`. The result has 4096 levels: it is in [0, n) for 0 < n, and only 4096 distinct values are reachable when n > 4096.
- 3 `load` relocs reference the state, all from these three functions; no reloc targets an address inside it (0x027e12d0-0x027e12e7) other than its base.
- Live (2026-11-28): `play.py read 0x027e12d0 24` now reads DTCM (the player's `read` and `write` go to the ARM9's DTCM for addresses inside it). In the first pub quest's battle (`docs/sessions/claude-2.md` states) it held s = 0x11b9 with the m and a above. Over 3000 frames of battle every change of s was a whole number of LCG steps from the previous value (3 changes, 104 steps). The main stream (0x02126004, same check, 120 inputs) changed 10 times, 752 steps, all reachable the same way.

### msl: rand 0x02013f88

- `src/main/rand.c:7-8`. (External, not established by this repo: these are the constants of the ISO C sample `rand`.)
- The initial value is 1 (bytes at 0x0211bd2c in `build/arm9.bin`).
- No `srand` exists in the symbols. The only reloc to 0x0211bd2c is `rand`'s own load, so the state starts at 1 at power-on and is never reseeded.
- It reads 1 in all five savestates: `rand` had not run in those runs.
- `Rand_NextModulo` 0x0204263c returns `rand() % n` (signed; `Rand_NextModulo.c:28`).
- `Rand_NextHalfDifferenceOfModuloPairs` 0x02042658 returns `(r1 + r2 - r3 - r4) >> 1` with r = `Rand_NextModulo(n)`. That is 4 draws, symmetric around 0 (`Rand_NextHalfDifferenceOfModuloPairs.c:28-32`).

### battle: Battle_NextRandomU16 0x0206f264

- Seeded in `Battle_CreateContext` 0x0206f4f4 (`BattleContextRuntime.c:168-170`): s = the u32 at 0x027ffc3c, m = 0x5d588b65, a = 0x269ec3. The context is allocated there and published in `gBattleControl` 0x02129a74 (`Battle_GetContext` returns it).
- When `gBattleControl` is 0, `Battle_NextRandomU16` returns (u16) of a main draw instead (`Battle_NextRandomU16.c:7`).
- No other source in `src/` references offset 0xc944.
- Live: `gBattleControl` = 0x022e7620 in `st_battle1`. The state at 0x022f3f64 read `77100000 658b585d c39e2600` (s = 0x1077) and did not change over 300 idle frames.

### actor: UnitActor_NextRandomU16 0x0205e950

- Seeded in `UnitActor_GetOrCreate` 0x020597e8 when a new actor is taken (`UnitActor_GetOrCreate.c:39-42`): s = the u32 at 0x027ffc3c plus one main draw, m = 0x5d588b65, a = 0x269ec3. Each actor has its own state.
- `UnitActor_NextRandomU16ByUnit` 0x0206f1a0 finds the actor of a unit in the battle context's actor manager (+0x9db8). It falls back to (u16) of a main draw when the unit is 0, there is no battle context, or the unit has no actor (`UnitActor_NextRandomU16ByUnit.c:9-12`).
- Finding it: ctx = u32 at `gBattleControl` 0x02129a74; walk the list from the u32 at ctx + 0x9db8 + 0x25a0 (`UnitActor_FindByUnit.c:3`, `UnitActor_GetOrCreate.c:71`). Each node is an actor: +0x0 next, +0xc unit, +0x10 s, +0x14 m, +0x18 a (`List_FindByKey.c:3-8`, `UnitActor_GetOrCreate.c:27`). Read +0x10, 12 bytes, and pass it to `rng.py from-ram --gen actor`. Live in `st_battle1`: ctx 0x022e7620, 7 actors at 0x022f19a8, 0x022f18b0, ... 0x022f13d8, each with m 0x5d588b65 and a 0x269ec3.

### wireless (ov013)

- `WH_StartMeasureChannel` 0x02135688 seeds `(mac0 + mac1 + mac2 + [0x027ffc3c]) * 0x10dcd + 0x3039` (`WirelessWhChannelMeasurement.c:30-35`).
- `WirelessManager_SelectChannelFromMask` 0x021358f0 steps once and picks channel index `(count * (x & 0xff)) >> 8` (`:24-25`).
- These are the only two references to the state (2 `load` relocs).
- Only the low 8 bits of a power-of-two LCG are used, and bit k of such an LCG has period 2^(k+1).

No other generator was found by these searches. The binaries (`build/arm9.bin`, `itcm`, `dtcm`, `arm9_ov*.bin`) were searched for the constants 0x41c64e6d, 0x6c078965, 0x5d588b65, 0x269ec3, 0x10dcd, 0x343fd and 0x19660d. Every hit is in one of the seed or step functions above. 0x5d588b65 occurs 3 times in arm9 (`Rand_Init`, `UnitActor_GetOrCreate`, `Battle_CreateContext`), 0x10dcd twice in ov013.

A grep of `src/` for `^=` with a shift found no xorshift. A search for literal constants misses constants built by instructions, so this does not rule out a generator built without them. Two stateless values use the frame counter directly: `WM_GetDispersionBeaconPeriod` (ov013) returns `(sum of 6 MAC bytes + [0x027ffc3c]) * 7 % 20 + 200` and `WM_GetDispersionScanPeriod` returns `(... ) * 13 % 10 + 30` (u16 arithmetic; `WM_GetDispersionBeaconPeriod.c:11-18`, `WM_GetDispersionScanPeriod.c:11-18`).

## Seed source

The word 0x027ffc3c occurs in the binaries as a literal in 9 functions, all of which only read it: `PM_Init`, `PM_GoSleepMode`, `PMi_SetLCDPower` (power management, not randomness), `Rand_Init`, `UnitActor_GetOrCreate`, `Battle_CreateContext`, and in ov013 `WH_StartMeasureChannel`, `WM_GetDispersionBeaconPeriod`, `WM_GetDispersionScanPeriod`. No ARM9 code writes it. (External, not established by this repo: NitroSDK names it `HW_VBLANK_COUNT_BUF` and the ARM7 increments it; the ARM7 binary is not in this repo.)

Live check: across 600 stepped frames in each of four savestates the value rose by exactly 600 (st_named 0x0b70 -> 0x0dc8, st_class 0x1aac -> 0x1d04, st_portal 0x2d6c -> 0x2fc4, st_forest 0x3c6c -> 0x3ec4). It is a frame counter.

The main stream is reseeded, from the counter, by every `Rand_Init` call (5 call sites):

| caller | when |
|---|---|
| `System_InitApplicationServices` 0x0201d990 | boot, called from `main` |
| `Title_RunScene` 0x021129c8 (`:32`) | after `Title_Main` returns, before the chosen path runs |
| `Setup_InitializeRuntimeDefaults` 0x020da8a0 (`:13`) | new-game setup (`Setup_RunInitialEventSequence`, ov002 `Setup_SequenceStep`) |
| `SaveMenu_RunScene` 0x0210cf24 (`:22`) | after `SaveMenu_Main` returns |
| `SaveWrite_Main` 0x02133354, ov014 (`:42`) | after a save write and its message |

So the main seed is the frame count at which the player leaves the title screen, finishes new-game setup, leaves the save menu or completes a save write. Live: the main state in all five savestates walks back, by the inverse LCG, to s = 0x567 after 117 (`st_named`), 392 (`st_class`), 487 (`st_portal`) and 620 (`st_battle1`) draws. They come from one run seeded once at frame 1383. `test_rng.py` checks the `st_battle1` value.

## Modulo methods and bias

- **u32 % n.** Bias at most n / 2^32: negligible.
- **(u16 or Rand_NextU16) % n, and (u32 >> 16) % n.** With 65536 = q*n + r, the first r results get q+1 chances in 65536 and the rest get q. The 16-bit LCGs (battle, actor) have a full 2^32 period (m mod 4 = 1, a odd), so each 16-bit output occurs equally often over a period.
- **`UnitActor_TestPercentChance` 0x0206f204** (`:6-9`). The ability hit gate passes when `u16 % 10000 <= chance * 100`. chance >= 100 always passes and chance <= 0 never does, both without a draw. Counting u16 values gives the true pass rates: 1 -> 1.079%, 25 -> 26.714%, 50 -> 53.416%, 75 -> 77.121%, 90 -> 90.854%, 95 -> 95.432%, 99 -> 99.094%. Values 0..5535 get 7 of 65536 and 5536..9999 get 6, and `<=` adds one more value.
- **`rand() % n`.** 15-bit, bias up to n / 32768.
- **efx.** Multiply-shift on 12 bits, described above.

## Callers

Totals per generator:

| generator | call sites | distinct functions |
|---|---|---|
| `Rand_NextU32` 0x0201eb88 | 62 | 51 (the "about 51" in earlier notes) |
| `Rand_NextU16` | 13 | 10 |
| `Rand_GenerateScaledSignedOffsetPair` | 4 | 3 |
| `Rand_GetTernarySign` | 1 data pointer, `gBattleAiRandomSortComparator` 0x0211aa7c | read by `Battle_SortAiAbilityListByMode` |
| `ScriptBuiltin_GetRandomU16` | 1 data pointer at 0x021199e0 in `gScriptBuiltinTable` | dispatched by `ScriptVm_DispatchBuiltin` 0x0203c0d8 |
| `UnitActor_NextRandomU16` | 1 | 1 |
| `UnitActor_NextRandomU16ByUnit` | 1 | 1 |
| `UnitActor_TestPercentChance` | 1 | 1 |
| `Battle_NextRandomU16` | 1, in `BattleCalc_DispatchNative`, itself reached by pointer from `BattleCalc_CallFunction` | |
| `rand` | 2 | 2 |
| `Rand_NextModulo` | 4 | 1 |
| `Rand_NextHalfDifferenceOfModuloPairs` | 1 | 1 |
| `Rand_NextBelow` | 47 | 11 |
| `Rand_NextBelowForEffects` | 17 | 8 |
| `Rand_SeedLcg` | 1 | 1 |
| wireless LCG | 1 seed, 1 step | |

Both efx functions together have 17 distinct callers.

Range is the expression the caller applies. Freq: "event" = runs only on an action, roll or creation; "step" = once per task iteration ending in `yield(1)`/`cb(1)`; "unknown" = `src/` does not settle it (a call trace on the player would). "wrapper" = listed above. `:N` is a line in `src/<module>/<function>.c`.

### Battle action resolution (main stream unless noted)

| function | module | use (from code) | range | freq |
|---|---|---|---|---|
| `Battle_CalculateAbilityEffectResults` via `UnitActor_TestPercentChance` | main | hit gate per effect target (`:337-343`). No draw when previewMode is set (`:336`) or chance >= 100. AI evaluation (`Battle_BuildAiActionCandidatesForUnits.c:145`), the target preview (`Battle_CalculateAbilityTargetPreview.c:90,150`), `Battle_CalculateAndTestAbilityTargetOutcome.c:31` and `Battle_ApplyTemporaryUnitPositionOverrides.c:64` set previewMode = 1; `Battle_ResolveQueuedUnitSelfEffects.c:86` sets 0; `Battle_ResolveActionResults` and `Battle_ResolveSelfAbilityEffects` pass their own previewMode argument | actor u16 % 10000 <= 100*chance, on the target's actor stream (main fallback) | event |
| `BattleCalc_DispatchNative` (case 4) | main | battle-calc script native 4 writes `Battle_NextRandomU16()` to VM +0x208 (`:21-23`). Which calc scripts use it is in script data, unknown | battle stream u16 | unknown |
| `Battle_ResolveActionResults` | main | facing of placed units (`:919`) | u32 & 3 | event |
| `Battle_SelectRandomReplacementAbilityId` | main | index into `gBattleRandomReplacementAbilityIds` (`:6`); caller `Battle_ResolveActionResults` | u32 & 7 | event |
| `Dir_ShufflePositions` | main | one key per position, then sort (`:18-23`); callers `Battle_ResolveActionResults` x3, `Battle_QueueAiAbilityAction` | u32, n draws | event |
| `Battle_ChooseRandomTraversableDestination` | main | after a distance-band sort: k = \|half-diff(n-1)\| (4 msl draws, `:71`), then first + `Rand_NextU16() % (last-first)` (`:91`); caller `Battle_ResolveActionResults` | msl + u16 % span | event |
| `Battle_GetDirectionToFilteredUnitCentroid` | main | facing when no centroid (`:10`); caller `Battle_ResolveActionResults` | u16 % 4 | event |
| `Battle_GetDirectionTowardNearestFilteredUnitOrRandom` | main | facing when unit flag 0x1d is set, or no offset (`:21`, `:50`); callers `Battle_GetPreferredUnitFacingDirection`, `Battle_RunUnitDirectionSelection` | u16 % 4 | event |
| `EventScript_ResolvePlacementTemplateIndex` | main | picks the k-th matching placement template (`:48`, `:86`); 5 callers incl. `Battle_CalculateAbilityEffectResults`, `EventScript_CreateUnitEntranceTask` | u32 % count | event |
| `ScriptBuiltin_RunUnitCommandLoop` | main | replacement roll vs chance (`:251-252`) | u32 % 99 + 1 | event |
| `EventMessage_StartGroup40UnitMessageTask` | main | adds 0..2 to a message id (`:55-56`); caller `BattleVisual_RunUnitHideOrEffectSequence` | u32 % 3 | event |

### Battle AI (main stream)

| function | module | use (from code) | range | freq |
|---|---|---|---|---|
| `Battle_InitializeUnitAiRuntime` | main | one random byte per grid tile (`:86`); `scoreRollScale` when cnt != 0 (`:132`); callers `Battle_SelectUnitCommand`, `ScriptBuiltin_SelectUnitDirection` | u32 (u8 store); u32 % mean | event |
| `Battle_AccumulateUnitInfluenceOnAiGrid` | main | flips the influence channel if flag 0x1d (`:31`) | u32 % 100 > 50 | event |
| `Battle_BuildAiActionCandidatesForUnits` | main | randomized target comparison (`:114`) | u32 % 100 > 50 | event |
| `Battle_BuildAiPlacementPositionCandidates` | main | candidate tie-break byte (`:45`) | u32 (u8 store) | event |
| `Battle_BuildAiAbilityCandidatesForUnitTarget` | main | same (`:91`) | u32 (u8) | event |
| `Battle_BuildAiAbilityPositionCandidates` | main | same (`:121`) | u32 (u8) | event |
| `Battle_BuildAiSelfTargetPositionCandidates` | main | same (`:149`) | u32 (u8) | event |
| `Battle_BuildAiAbilityCandidateAtCurrentTile` | main | same (`:60`) | u16 % 256 | event |
| `Battle_ScoreAndSortAiActionCandidates` | main | score mode 0 (`:66`); score cap (`:186`); offset pairs (`:74`, `:96`) | u16 % 256 + 1; u16 % score + 1; wrapper | event |
| `Battle_ApplyRandomizedAiActionScorePolarity` | main | offset pair vs score sign (`:9-12`) | wrapper | event |
| `Battle_InvalidateAiActionCandidatesByFlags` | main | offset pair per candidate (`:30`) | wrapper | event |
| `Battle_RollScaledAiActionScore` | main | `u32 % (n*f6/100) + 1` (`:7-9`); callers score functions | u32 % t + 1 | event |
| `UnitList_BuildFilteredSortedBattleUnits` | main | sort key for sort mode 4 (`:70`) | u32 | event |
| `Battle_GetDirectionTowardFilteredUnitOrRandom` | main | facing when no unit or no offset (`:14`, `:29`) | u32 & 3 | event |
| `Battle_FindUnoccupiedAiAbilityTile` | main | picks among the first quarter of free tiles (`:46`) | u16 % (count >> 2) | event |
| `Battle_SelectAiMapObjectFreeAbilityPosition` | main | shuffle key per ability (`:73`) | u16 | event |
| `Battle_RandomizeAndSortAiAbilityRecordsForLimit` | main | shuffle key per record (`:18`) | u16 | event |
| `Battle_SortAiAbilityListByMode` | main | sorts with `Rand_GetTernarySign` as comparator (`:22-23`); draws once per comparison, so the count depends on the sort and list | u32 % 100 | event |
| `Unit_GetRandomStockItem` | main | one of 4 stock items (`:44`); caller `Battle_QueueAiAbilityAction` | u32 & 3 | event |

### Units, growth, items, rewards (main stream)

| function | module | use (from code) | range | freq |
|---|---|---|---|---|
| `Unit_CalculateGrowthProperty` | main | step (`:17`) and growth threshold test (`:27`); caller `Unit_AdvanceGrowthStage` x7 | u32 % 3; u32 % 100 < threshold | event |
| `Unit_AdjustGeneratedGrowthStage` | main | +1/0/-1 stage (`:12`); callers unit creation from event templates | u32 % 3 | event |
| `Unit_GenerateNameMessageId` | main | name id (`:26`); callers `Unit_InitRecord`, `Unit_RerollDuplicateName` | u32 % count | event |
| `Unit_GetRandomItemFromStockRecord` | main | stock index (`:6-7`); callers `ScriptBuiltin_DispatchGameDataOperations`, `EventScript_ReadRandomStockItemForText` | u32 & 3 | event |
| `UiWindow_SelectAndRequestItemRewards` | main | reward index once the counter variable reached n (`:42`) | (u32 >> 16) % n | event |
| `PartyMenu_HandleUnitRecordActionMessage` | ov011 | adds 0..2 to a message id (`:146-147`) | u32 % 3 | event |
| `ScriptBuiltin_GetRandomU16` | main | script VM random (wrapper) | u16, 2-21 draws | event |

### World map and auction (main stream)

| function | module | use (from code) | range | freq |
|---|---|---|---|---|
| `WorldMap_RollAuctionReward` | ov003 | reward entry (`:42-43`) | u32 % n | event |
| `WorldMap_RollAuctionAreaReward` | ov003 | reward entry via `_u32_div_f` remainder (`:35`) | u32 % n | event |
| `WorldMap_AddAuctionBidderCandidates` | ov003 | bidder weight test (`:93`) | u32 % 100 > weight skips | event |
| `WorldMap_AssignAuctionBidders` | ov003 | bidder selection (`:106`) | u32 % 100 <= weight | event |
| `WorldMap_UpdateAreaEfxChoiceCache` | ov003 | area effect choice on change (`:16`); caller `WorldMap_LoadAreaMap` | u32 % 101 <= e->a | event |
| `Auction_HandleScriptCommand` | ov004 | slot moves (`:99`, `:104`) | u32 % 100 | event |
| `Auction_SelectActiveBidderSlotAscending` | ov004 | slot choice (`:13`) | u32 % 50 < threshold | event |
| `Auction_SelectActiveBidderSlotDescending` | ov004 | slot choice (`:14`) | u32 % 50 < threshold | event |
| `Auction_BuildBidderOrderWithRandomTies` | ov004 | tie swap (`:77`) | u32 & 1 | event |
| `Auction_PresentAndStoreBidderResult` | ov004 | one of 3 values (`:84`) | u32 % 3 | event |
| `Auction_InitializeBidderCountdowns` | ov004 | countdown bonus (`:42-43`); caller `Auction_Main` x2 | u32 % 100 < v | event |
| `AuctionSub_AddEligibleBiddersByChance` | ov005 | `:52` | u32 % 100 > v skips | event |
| `AuctionSub_TryAddAssignedBidderByChance` | ov005 | `:32-33` | u32 % 100 > sum skips | event |

### Unit actors and sprites (main stream unless noted)

| function | module | use (from code) | range | freq |
|---|---|---|---|---|
| `UnitActor_GetOrCreate` | main | seeds the new actor's LCG (`:43-46`) | u32 + VBlank | event |
| `UnitActor_RunShrinkingAnimationSwitchTask` | main | scaleY jitter (`:63-64`, `:72-73`) | u16 % \|delta\| | step |
| `UnitActor_RunStretchingAnimationSwitchTask` | main | scaleY jitter (`:59-60`) | u16 % 0x400 | step |
| `UnitActor_CalculateAvoidanceOffsetDirection` | main | flips the offset direction (`:70`); caller `UnitActorManager_UpdateMovementAvoidanceOffsets` | u32 % 100 < 50 | unknown |

### Save data (main stream)

| function | module | use (from code) | range | freq |
|---|---|---|---|---|
| `SaveMenu_EncodeMainPayload` | main | header field then `SaveMenu_SetEncodingSeed((s8)c)` (`:18-21`); 4 save-write callers | u32 | event |
| `SaveMenu_BuildEncodedSecondaryBlock` | main | same for the secondary block (`:17-20`) | u32 | event |
| `SaveWrite_WriteSlot` | ov014 | byte +0x2797 of the slot (`:65`) | u32 % 20 | event |

### Wireless (main stream)

| function | module | use (from code) | range | freq |
|---|---|---|---|---|
| `Wireless_Main` | ov013 | one discarded draw per `cb(1)` while waiting (`:30-35`) | u32 | step |
| `Wireless_BeginParentOrScanAttempt` | ov013 | timeouts (`:33`, `:45`) | u32 % 30 + 0xf0 / + 0xb4 | event |
| `Wireless_StepParentHandshake` | ov013 | handshake timeout (`:28`) | a + u32 % 30 | event |
| `Wireless_StepChildHandshake` | ov013 | handshake timeout (`:28`) | a + u32 % 60 | event |

### Visual effects (efx stream; one msl caller)

All are reached from `EfxNode_EvaluateEmissionState`, `EfxElement_InitializeByKind`, `EfxNode_Update` or the efx curve evaluators. They run per emitted element or per curve evaluation while an effect plays; how often that is per frame is unknown.

| function | module | use (from code) | range | freq |
|---|---|---|---|---|
| `EfxNode_EvaluateBoxEmission` | main | point in or on a box (`:69-117`) | NextBelow(dim); ForEffects(6), (8) | per element / curve eval |
| `EfxNode_EvaluateCylindricalEmission` | main | rotation, radial, axial offsets (`:72-95`) | NextBelow | per element / curve eval |
| `EfxNode_EvaluatePlanarRadialEmission` | main | `:71`, `:79` | NextBelow | per element / curve eval |
| `EfxNode_EvaluateSpatialRadialEmission` | main | `:69-76` | NextBelow | per element / curve eval |
| `EfxNode_EvaluateRandomAngleRadialEmission` | main | `:81-92` | NextBelow | per element / curve eval |
| `EfxNode_EvaluateDiscreteRadialEmission` | main | step index (`:87`) | ForEffects(count) | per element / curve eval |
| `EfxNode_EvaluatePointTableEmission` | main | point index (`:108`) | **msl**: `FX_ModS32(rand(), count)` | per element / curve eval |
| `EfxNode_EmitElement` | main | insert at head or tail (`:59`) | ForEffects(2) | per element / curve eval |
| `EfxElement_InitializeSprite` | main | flips, playback offset, color curve offset (`:102-157`) | ForEffects | per element / curve eval |
| `EfxElement_InitializeMesh` | main | texture offsets, mesh choice (`:33-47`) | NextBelow, ForEffects | per element / curve eval |
| `EfxElement_InitializeRandomizedState` | main | texture offsets (`:29-31`) | NextBelow | per element / curve eval |
| `EfxElement_InitializeRibbonSegments` | main | texture U/V offsets (`:33-35`) | NextBelow | per element / curve eval |
| `Curve_ApplyRandomVariation` | ov000 | curve value variation by mode (`:17-31`) | NextBelow | per element / curve eval |
| `Curve_ApplySampledVariation` | ov000 | mode 5 variation (`:31`) | NextBelow | per element / curve eval |
| `Curve_ApplyIntegerRandomVariation` | ov000 | integer curve variation by mode (`:17-31`) | ForEffects | per element / curve eval |
| `Curve_ApplyIntegerSampledVariation` | ov000 | mode 5 variation (`:31`) | ForEffects | per element / curve eval |
| `Curve_EvaluateVector` | ov000 | per-axis samples (`:74-103`) | NextBelow | per element / curve eval |
| `Curve_EvaluateColorChannels` | ov000 | channel sample (`:65`) | ForEffects | per element / curve eval |

## Open questions this answers

- **Battle AI, unit growth, stock items, rewards, the auction, world-map rolls, save encoding seeds, wireless timeouts, unit-actor scale jitter and movement avoidance all draw from one stream, `gRngState`.** A draw in any of them shifts every later one.
- **Particle effects do not draw from the main stream.** They use `gRandLcgState`, reset to the constant 0x11b9 by every `Efx_InitializeSceneRuntime`, so the efx sequence restarts identically at each such scene start. The one exception, `EfxNode_EvaluatePointTableEmission`, uses MSL `rand`.
- **The ability hit gate has a separate stream when a battle is live and the target has an actor: that actor's own LCG.** It is seeded at actor creation from the frame count plus one main draw. Only without a battle context or actor does it consume main. AI evaluation and the target preview set previewMode, so they never draw from it.
- **BattleCalc native 4 has its own battle-context stream.** It is seeded once per `Battle_CreateContext` from the frame count.
- **MSL `rand` is a fixed sequence from power-on (first value 16838).** It is shared by effect point tables and `Battle_ChooseRandomTraversableDestination`.
- **The main stream is reseeded from the frame counter only at boot, title exit, new-game setup, save menu exit and save write.** Nothing else calls `Rand_Init`.
- **The chance passed to the hit gate is not the rate it applies.** 50 gives 53.4% (see bias above).
- **No savestate showed a steady drain of the main stream while idle.** `st_named`, `st_class` and `st_forest` did not advance over 600 frames, `st_battle1` over 420. `st_portal` made one burst of 116 draws (71 in frames 195-210 after load, 45 in 210-225), while both screens were black, then nothing to frame 600. It ends at exactly the state `st_forest` starts with (checked by `test_live_ram`).

## Not settled

- **Which caller makes the 116-draw burst in `st_portal` (frames 195-225).** A breakpoint or call trace on 0x0201eb88 in the player would settle it.
- **Which battle-calc scripts use native 4, and so `Battle_NextRandomU16`.** This is in the calc script data. Decoding the scripts that `BattleCalc_CallFunction` runs would settle it.
- **Whether `st_battle1`'s battle state 0x1077 was never advanced.** It is below the frame count, which fits an unused seed but does not prove it.
- **How many frames a task `yield(1)` / `cb(1)` waits.** Counting frames between two steps of a task on the player would settle it.
- **The ARM7 writer of 0x027ffc3c.** The ARM7 binary is not in this repo; the frame-count behaviour above is measured.
- **The rate of effect-element emission and curve evaluation per frame.** This depends on effect resource data.

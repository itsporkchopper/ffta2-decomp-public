# Auction

A period opens when the calendar month (day 1..240, 20 days a month: `SaveData_AdvanceCalendarDay.c`,
`SaveData_GetCalendarMonth.c`) equals byte var 0xc3 (`WorldMap_UpdateAuctionState.c:28-31`). Houses (table 32) put
up fixed area lots; only rewards and rival bidders are random. In the ov004 minigame (`Auction_Main` 0x0213d284)
chips worth 1/2/3/5 are spent at gauge ticks; most points wins, ties go to the area's holder, then the player (0x20),
then a coin flip. Rival picks come from the AuctionMain.sbn VM via `Auction_HandleScriptCommand` 0x02134948.

## Functions by role

Setup and rewards (ov003 world map, main, ov005). A helper agent decoded table 32 from the game data (128 bytes,
sha256 matches `docs/research/names/evidence-2026-11-24-inventory-auction-curves.md:142`): five houses (records
1-5, house areas 2, 5, 9, 10, 17), lots of 3-4 areas, entry charge 20, event-state gate 0x172. That is data, not C.

| Role | Functions |
|---|---|
| Period / lineup | WorldMap_UpdateAuctionState 0x0213b58c; WorldMap_ResetAuctions 0x02133ecc; WorldMap_RefreshAuctionLineup 0x021340cc; WorldMap_ResetAuctionPhaseFlags 0x0213ae04 |
| Reward rolls | WorldMap_RollAuctionRewards 0x02133e80; WorldMap_RollAuctionAreaReward 0x02133990; WorldMap_RollAuctionReward 0x02133c04 |
| Ownership at period end | WorldMap_AssignAuctionBidders 0x0213b054; WorldMap_BuildAuctionBidderList 0x0213add0; WorldMap_SeedAuctionBidderList 0x0213a920; WorldMap_AddAuctionBidderCandidates 0x0213aa0c |
| Owners (main) | Auction_GetAssignedBidder 0x020e88e8 / Auction_SetAssignedBidder 0x020e8948 (byte var 0xa9+area); Auction_GetEffectiveAssignmentCode 0x020e8900; Auction_InitializeAssignedBiddersFromTable 0x020e887c; Auction_GetAssignmentGroupIndex 0x020e89b4; Auction_GetAssignmentGroupFlagMaskOne/Two 0x020e8a70/0x020e8a94; Auction_TestMappedAssignmentGroupFlag 0x020e8ab8 |
| Data (main) | Auction_GetGroupRecord 0x020cb688 (table 27, 28 B, by area); Auction_GetBidderData 0x020cb6c4 (28, 48 B); Auction_GetProgressCounterData 0x020cb700 (29, 4 B); Auction_GetAssignmentCountWeights 0x020cb738 (30, 4 B); Auction_GetActionChoiceData 0x020cb770 (31, 4 B); Auction_GetAssignmentGroupData 0x020cb7a8 (32, 16 B); Auction_GetAreaRewardData 0x020cb7e0 (33, 32 B); Auction_GetRewardData 0x020cb818 (34, 32 B) |
| House menu (ov005) | AuctionSub_RunOverlayTask 0x020f64fc; AuctionSub_Main 0x021388cc; AuctionSub_RunThreeChoiceWindow 0x021364c8; AuctionSub_RunActionChoiceList 0x02133bd8; AuctionSub_InitializeTypeValueRows 0x02136e74; AuctionSub_BuildBidderList 0x021361b4; AuctionSub_RunPendingOutcomeSequence 0x02137bdc |
| Price effect | ItemMenu_IsAuctionPriceAdjustmentActive 0x0210ac3c |

Setup logic (pseudocode in prose; cites are the helper's, spot-checked): byte var 0x16 is the current area
(`WorldMap_TravelWorldRoute.c:136`); its house is the table-32 record whose byte 0 or bytes 8-12 match. Period
start (month == var 0xc3) runs ResetAuctions: winners +0x14[a] = current owners, and for each unlocked house (event
state >= u16 +2, or area b1 enabled) roll rewards and pack the enabled areas of bytes 8-11 into the lineup
saved+0x74+group*5 (`WorldMap_ResetAuctions.c:35-92`). Var 0xc3 itself is written in C only at
`Auction_Main.c:367-369` (event state 0x172). Entering a house: charge u16 table32 +4 from the balance u16
roster+0x25e0 (not gil), refuse if short (`AuctionSub_RunThreeChoiceWindow.c:93-99`). Chips: all six bidders
start with the same 4 counts, the sum of table-27 bytes +5/+4/+3/+2 over the house's lots; the player gets +1 per
saved+0x9f bits 5-7 / +0xa0 bit 0 (`AuctionSub_InitializeTypeValueRows.c:35-51`). If saved+0x9f bit 3 is set the
player may buy chip k for table-31 record k+1 u16 +2, up to cap byte +1 (`AuctionSub_RunActionChoiceList.c:49-70`).
Bidders (`AuctionSub_BuildBidderList`): 0x20 first (so index 0), then the current owners of the lots, then owners
of related houses' lots by chance, then table-28 bidders by weight (+5..+9 per house) until the house's target
count b6 / limit b7; event state 0x172 at houses 2/5 uses preset lists.

ov004 minigame (157 `Auction_*`; sprite, tilemap, text and message plumbing omitted):

| Role | Functions |
|---|---|
| Driver | Auction_Main 0x0213d284; Auction_InitializeRuntimeResources 0x02136d70 (allocates the 0x8ef4-byte state, loads 8 resources, binds AuctionMain.sbn to the VM at state+0x5c with native handler Auction_HandleScriptCommand, `:104,119,236-240`); Auction_UpdateScriptAndBlinkSprites 0x0213659c (task post-callback: `ScriptVm_ResumeAfterDelay` each frame, `:11`); Auction_ReleaseRuntimeResources 0x021377fc; Auction_RunRecordChoiceLoop 0x0213932c; Auction_LoadRecordProgressThresholds 0x02136634; Auction_ScaleProgressThresholdPercentage 0x021365fc |
| Bidders and chips | Auction_InitializeBidderSlots 0x02136ad8; Auction_IsBidderSlotActive 0x02134554; Auction_GetBidderSlotValue 0x0213459c; Auction_HandleBidderSlotInput 0x0213d128; Auction_SelectBidderSlot 0x0213d0c0 |
| Spending | Auction_ProcessBidderSlotSelections 0x02137a78; Auction_BeginBidderSlotCountTransfer 0x02137980; Auction_ApplyBidderSlotCountTransfer 0x02137b98; Auction_ApplyPendingBidderCountTransfers 0x0213ae9c; Auction_RunConfiguredBidderCountTransfer 0x0213ce44; Auction_AddConfiguredCountToMatchingBidders 0x0213cdc4 |
| Rival AI primitives | Auction_HandleScriptCommand 0x02134948; Auction_SelectActiveBidderSlotAscending 0x02134698 / Descending 0x0213461c; Auction_FindNext/Previous/LastActiveBidderSlot 0x021345e0 / 0x02134714 / 0x021347d8; Auction_InitializeBidderCountdowns 0x0213ad30; Auction_ProcessBidderStateAndCountdownTask 0x0213abc8; Auction_ConfigureBidderAnimationRequest 0x0213aad0 |
| Ranking | Auction_BuildBidderOrderWithRandomTies 0x02137d90; Auction_BuildBidderOrderWithSlotTies 0x02137fec; Auction_FindBidderOrderTieStart 0x02137cec; Auction_IsBidderOrderValueLimitReached 0x0213cf50; Auction_UpdateRankMatchedBidderRequests 0x02139b44; Auction_RunBidderSlotEffectTask 0x0213a670 |
| Player absent | Auction_HandleRoundExitChoiceInput 0x0213cb64; Auction_RunBidderSequenceWithSpriteContexts 0x021390e0; Auction_RunBidderStepsAndPresentResult 0x02138cfc; Auction_RunBidderStepSequence 0x0213af10 |
| Result and stats | Auction_PresentAndStoreBidderResult 0x02139840; Auction_StoreRecordResultBidder 0x02139824; Auction_IncrementSpecialBidderOrderCounter 0x02139790; Auction_RunProgressCounterResults 0x0213c4cc; Auction_HandleProgressCounterListMessage 0x0213b74c; Auction_ProcessProgressThresholdEvents 0x0213bf1c |

## State

Runtime block: heap, pointer at `gAuction`+8 = 0x0213e0d0 (`gAuction` 0x0213e0c8, ov004 bss). Offsets below are
from that pointer (`S`). Bidder record `B(i)` = S + 0x114 + i*0x118, i = 0..5; index 0 is the player, ID 0x20,
which ov005 always adds first (`AuctionSub_AddConfiguredBidders.c:18`, `AuctionSub_AddPresetBidders.c:12`) and
whose chip pointers are the ones `Auction_SelectBidderSlot` drives (`:11-17`).

| Field | Offset | Notes |
|---|---|---|
| progress counter (frames this round) | S+0x60 | `Auction_Main.c:259-263` |
| round length | S+0x64 | lot record +8 (`AuctionBidderRuntime.c:329`) |
| selected chip per bidder | S+0x68+i*4 | 0..3 chip, 4 none, 5 spent (`AuctionBidderRuntime.c:886`) |
| tick count / tick frames | S+0xcc / S+0xd0[8] | ticks = nonzero percentages; frame = pct*len/100, else -1 |
| chip pointers | B(i)+0x0..0xc | -> `gAuctionFirstBidderSlotValue0` 0x021318ac + i*8 + k (`AuctionBidderRuntime.c:484-487`) |
| points (committed) | B(i)+0x12 | Begin transfer and round-start grant clip at 0x22; Apply/AddConfigured do not |
| bidder ID | B(i)+0x13 | from `gAuctionFirstBidderId` 0x021318e4[i] |
| chip disabled flags | B(i)+0x14+k | script op 0x11/2 |
| in-flight point nodes | B(i)+0x18 + n*0x10, n<16 | each used node counts one point |
| bidder order | S+0x924+n*8 {s8 id, s32 points} | built by the two BuildBidderOrder functions |
| tables 27/28/29/30/31/32 bases | S+0x954/0x958/0x95c/0x960/0x964/0x968 | `AuctionBidderRuntime.c:658-663` |
| script bidder ID / tick index / lot index | S+0x96c / S+0x96d / S+0x972 | s8 each |
| player-absent flag | S+0x9f0 | 1 when the player skipped or quit the lot |
| run stats (10 x u16) | S+0x9f4 | copy of saved state +0 (`Auction_Main.c:119-127`) |
| lot list / lot list copy | S+0xd8c[5] / S+0xd91[5] | area IDs, 0-terminated |

Main RAM (readable with `tools/play.py read`): `gAuctionBidderListCount` 0x021318a8 (u32), chip counts 0x021318ac +
i*8 + k (k = 0..3), snapshot 0x021318b0 + i*8 + k, `gAuctionBidderResultFlags` 0x021318e0[lot] (1 = player won),
`gAuctionFirstBidderId` 0x021318e4[6], `gAuctionSelectedAreaId` 0x021318a6, `gRngState` 0x02126004. Saved auction
state = `gMainSaveBlock` 0x0212b0a0 + 0x29ec = 0x0212da8c (`Auction_GetSavedState.c`): +0x00 u16[10] stats,
+0x14+area winner ID, +0x2c+area*2 lot item ID, +0x74+group*5 lot area lists, +0x5c+group*2 sweep item
(0x0212dae8), +0x6c+group flags (0x0212daf8), +0x9c period/held bits (0x0212db28), +0x9f..+0xa1 milestone and
unlock bits. Byte variables live at `gMainSaveBlock` + 0x2794 = 0x0212d834 (`SaveData_GetByteVariable.c`,
`SaveData_GetFlagArray.c`): area owner var 0xa9+area = 0x0212d8dd + area, var 0x16 (current area) 0x0212d84a, var
0xc3 0x0212d8f7. Chip-purchase balance u16 roster+0x25e0 = 0x0212d700 (roster = save+0x80,
`SaveData_GetUnitRosterBase.c`); gil u32 0x0212d6fc. Chip point values `gAuctionBidderSlotTransferCounts`
0x0213dd80 = {1, 2, 3, 5, 0, 0} (ROM bytes).

## Decision logic

Lot loop (`Auction_RunRecordChoiceLoop.c`, called at `Auction_Main.c:145`):

```
area = lots[cur]; lots[cur] = 0                                   // :83-84
if area == 0: return 1  (no lots left: Main ends)                 // :87-88
show lot item saved+0x2c+area*2 and choice 0xac22 (0xac23 if group flag one)  // :97-102
choice 0 -> return 0: player bids (thresholds loaded :155)
otherwise confirm 0xac20; confirmed -> player-absent run:          // :105-114
    S+0x9f0 = 1; RunBidderSequenceWithSpriteContexts(0xac21)  -> rivals only
    cur++; next lot
```

Round (`Auction_Main.c`):

```
stats[0]++ (cap 999)                                              // :227-228
RunConfiguredBidderCountTransfer: the area's effective owner gets table-31
    base byte +0x14 (record 5 byte 0) free points (cap 0x22)    // RunConfiguredBidderCountTransfer.c:29-46
InitializeBidderCountdowns
every frame:
    input -> player pick: A->chip 2, B->1, X->3, Y->0, R->none; touch rects map to
            the same masks; ignored once all ticks are done      // HandleBidderSlotInput.c:11-29, Main:237-260
    if progress == tick[t]:                                       // Main:261-263
        for each bidder i: spend pick (Begin transfer), pick = 5  // AuctionBidderRuntime.c:875-886
            player only: stats[5+chip]++ (none -> stats[9])
        rank bonus (below); start rank effects
        if any bidder points+nodes >= 30: round over (limit)      // IsBidderOrderValueLimitReached.c:38
        if t is the last tick: round over; else t++, re-roll countdowns
    progress++ (cap round length)
    START (or touch rect 4), unless on the last tick -> quit prompt 0xabe5;
        yes -> S+0x9f0 = 1, round over                            // HandleRoundExitChoiceInput.c:25-85
if player present: run gauge to the end, build order, present result,
    stats[2/3/4]++ if the player's tie group starts at 1st/2nd/3rd  // Main:310-363, IncrementSpecialBidderOrderCounter.c:10-19
else: rivals finish the remaining ticks alone (0xabe7)           // Main:381-385
next lot while lots[cur+1] != 0, then RunProgressCounterResults, flags 0x3a, 0x711, 0x4a set;
    if saved event state == 0x172: byte var 0xc3 = calendar month  // Main:396-408
```

Spending a chip k (`AuctionBidderRuntime.c:821`): no-op for k 4/5, a missing pointer, a disabled chip,
zero count, or no room; else m = {1,2,3,5}[k], clipped so points + m <= 0x22 (`:31-32`); count--, m nodes start
flying (free slots of 16). Ranking and the 30-point limit always count points + used nodes;
`Auction_ApplyPendingBidderCountTransfers` (from `Auction_RunBidderStepSequence.c`) folds nodes into points. In
player-absent runs rivals use `Auction_ApplyBidderSlotCountTransfer` (points += m directly, no clip, `:35`).

Rank bonus at tick t (`Auction_UpdateRankMatchedBidderRequests.c:31-64`): rank = tie-group start + 1; if lot record
byte +0xa+t != 0 and byte +0x12+t == rank, that bidder gets +1 of chip 3 (5-point, cap 255) via the effect task
(`Auction_RunBidderSlotEffectTask.c:43-47`) or directly when the player is absent (player skipped there); the
player also gets stats[1]++.

Rival timing (`Auction_InitializeBidderCountdowns.c:21-34`): gap = next tick - this tick; q = max(0, gap*3/4 - 30);
for rival i, p = bidder table record (stride 0x30, `[id].f` at +0x2e) as a percent: countdown = 30, plus q*p/100
when `Rand_NextU32 % 100 < p`. At 0 the rival's current pick is shown (`Auction_ConfigureBidderAnimationRequest`);
for a chip-3 pick with p != 100 it sets state S+0x80+i = 5 and the countdown to the frames left before the tick
(`:29-31`). The pick itself is written only by script ops below.

Ranking (`Auction_BuildBidderOrderWithRandomTies.c`): sort by points desc; on a tie the area's assigned bidder (or
0x20 when group flag one is set, `:32-33`) wins, else 0x20 wins, else `Rand_NextU32 & 1` swaps (`:72-77`). Player
absent: 0x20 moved to last with 0 points (`:93-114`). The `...WithSlotTies` variant breaks ties by higher top
usable chip (`:85`), no RNG.

Result (`Auction_PresentAndStoreBidderResult.c`): winner = order[0]; `gAuctionBidderResultFlags[lot]` = winner is
0x20 (`:54-57`); saved+0x14+area = winner (`:102`); saved+0xa1 |= 0x10 (`:103`). `Rand_NextU32 % 3` (`:84`) only
picks one of three message IDs.

Rival AI primitives the script calls (native 0x11 op, args read with `gAuctionCommand11ArgumentFormatStorage`;
`Auction_HandleScriptCommand.c`):

```
op 0: pick = highest active chip (a1=0) / lowest (a1=1); a1=2: S+0x970 = 1 (lot loop waits on it)
op 1: current bidder = a1      op 2: disable flag[a3] = a1     op 3: S+0x974 = a1
op 4: pick = a3 if Rand%100 < S+0x974 and active; else Rand%100 < a1 ? next active above a3
      (else below) : previous active below a3                    // :95-111
op 5: if in the leading tie group and lead L over the first other order entry is < 6: bound b from L and that
      rival's top chip k: L5 k3->0; L4 k3->1; L3 k3->2,k2->0; L2 k3->3,k2->1,k1->0; L1 k->k; L0 k3,k2->3,k1->2,k0->1.
      a1>=50: Descending(3..b, a1-50), else Ascending(b..), else next active >= b; a1<50: Ascending(0..b, 50-a1),
      else Descending, else previous active <= b; each candidate taken if Rand%50 < threshold // :113-193
op 6: chip[a3] count += a1                                       // :195-202
op 7: if behind by d and d < 3*ticksLeft and a greedy 5/3/2/1 spend over ticksLeft covers d:
      bound min(d,3), chosen as op 5 without the last fallback      // :204-261
native 0x12: queries (area, tick, ticks left, order values, owner checks, count of byte vars 0xa9-0xbd
      equal to the current bidder, group flag) -> VM+0x208 (:268-417); other IDs -> ScriptBuiltin_DispatchGameDataOperations
```

Milestones (`Auction_HandleProgressCounterListMessage.c:82-90`, then `Auction_ProcessProgressThresholdEvents.c`):
the saved stat k steps toward the run value (every 16th message-8 call); milestone k fires once stat >= milestone
record byte +0 (4-byte records, table S+0x95c) and its claimed bit is clear. Record byte +1 is the reward: 2-7 set
saved+0x9f bits 3-7 / +0xa0 bit 0 (unlocks), 8 adds item u16 +2 (`Inventory_AdjustQuantity`, `:164`), 9
`SaveData_AdjustBoundedIntCounter(+2)` (`:158`), 10 `SaveData_AdjustChargeAmountClamped(+2)` (`:172`). Claimed
bits: saved+0xa0 bits 1-7, +0xa1 bits 0-2 (`:111-120`). Stats go back to the save at
`Auction_RunProgressCounterResults.c:182`.

Rewards and control (`AuctionSub_RunPendingOutcomeSequence.c`, run on the next entry to the house menu via
`AuctionSub_RunFollowupChoiceSequence`): for each lot area, owner var 0xa9+area = winner saved+0x14+area
(`:90-94`). If the house's group flag one is set: each lot with `gAuctionBidderResultFlags[i]` gives item
saved+0x2c+area*2 (`:175-188`), and a sweep (player owns all lot areas) gives saved+0x5c+group*2 (`:192-202`).
Otherwise a sweep with saved+0x9f bit 4 sets group flag bit 1 (`:208-216`). Houses not visited are reassigned at
period end by `WorldMap_AssignAuctionBidders` (weighted rolls; the player is never in that list). Control effect:
when `Auction_GetEffectiveAssignmentCode(var 0x16)` is 0x20 (player owns the current area, or its group has flag
bit 0 or 1), buy price x0.8, sell price x1.2, and `MenuWidget_GetEntryRequiredAmount` x0.5
(`ItemMenu_GetBuyPrice.c:12`, `ItemMenu_GetSellPrice.c:10`; see bazaar.md). The same owner gets the round-start
free points above.

## RNG calls

All use `Rand_NextU32` 0x0201eb88 (64-bit LCG, `gRngState` 0x02126004).

| Call site | Draw | Decides |
|---|---|---|
| WorldMap_RollAuctionAreaReward.c:35 / RollAuctionReward.c:40 | % n | lot item / sweep item from the 8 table-33/34 pairs whose flag is 0 or set |
| AuctionSub_TryAddAssignedBidderByChance.c:31, AddEligibleBiddersByChance.c:49 | % 100 <= w | rival joins the list |
| WorldMap_AddAuctionBidderCandidates.c:88, AssignAuctionBidders.c:103 | % 100 <= w | period-end owner of skipped lots |
| Auction_InitializeBidderCountdowns.c:34 | % 100 < p | rival reveal delay |
| Auction_HandleScriptCommand.c:98,104 | % 100 | op 4 pick |
| Auction_SelectActiveBidderSlotAscending.c:13 / Auction_SelectActiveBidderSlotDescending.c:14 | % 50 per active chip | ops 5 and 7 pick |
| Auction_BuildBidderOrderWithRandomTies.c:76 | & 1 | tie between two non-owner rivals (rerolled on every call) |
| Auction_PresentAndStoreBidderResult.c:79 | % 3 | result message only |

## Open questions

- Rival bidding policy: which ops AuctionMain.sbn calls, with what a1/a3, and when. Settle with the
  BattleScript/event VM disassembler on `auction/AuctionMain.sbn` (entry `ScriptVm_PrepareEntryCall`,
  `AuctionBidderRuntime.c:759`; natives 0x11/0x12).
- Meaning of group flags bit 0 / bit 1 (saved+0x6c) and flag 0x4a; who clears bit 0 and who writes var 0xc3 outside
  event state 0x172: script, untraced.
- Table values (27, 28, 30, 31, 33, 34): not decoded, so tick timing, rank targets, weights and reward items are
  unknown numerically.
- Ticks fire only when `progress == tick[t]` exactly (`Auction_Main.c:227`); whether a tick can be skipped (equal
  percentages) is untested.

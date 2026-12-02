#ifndef FFTA2_SAVE_DATA_H
#define FFTA2_SAVE_DATA_H

#include "types.h"
#include "assert_size.h"
#include "unit.h"
#include "battle_slot.h"
#include "entry_state.h"

/*
 * The two save blocks, defined in src/main/SaveDataBlocks.c:3-4 and cleared
 * whole by SaveData_ClearBlocks (SaveDataBlocks.c:25-26).
 *
 * gMainSaveBlock (0x3400, bss 0x0212b0a0): SaveData_GetMainBlock and
 * SaveData_GetMetadata both return its base (SaveDataBlocks.c:5-18).
 * Interior getters: SaveData_GetUnitRosterBase and UnitRoster_GetArray
 * (+0x80), Inventory_GetEntryArray (+0x1c3c), SaveData_GetEventState
 * (+0x2674), SaveData_GetFlagArray (+0x2694), Auction_GetSavedState
 * (+0x29ec), MenuWidget_GetSavedEntryRecord (+0x2a90,
 * MenuWidgetSavedEntryStateRuntime.c:74), MenuWidget_GetTextContentOrderStorage
 * (+0x3290), MenuWidget_GetMessageImageOrderStorage (+0x3310) and
 * SaveData_GetMenuOptionFlags (+0x04, through the metadata).
 *
 * gSecondarySaveBlock (0x1600, bss 0x02129aa0, the gap to gMainSaveBlock):
 * SaveData_GetSecondaryBlock (SaveDataBlocks.c:10-13) and its thunk
 * SaveData_GetSecondaryBlockThunk. Interior getters: BattleSlot_GetArray
 * (+0x4), Unit_GetAuxiliaryFullRecordPool (+0x514),
 * Unit_GetCompactRecordPool (+0x1264), BattleMapObject_GetTileDataRecordPool
 * (+0x12dc), SaveData_GetSceneLoadParameters (+0x138c) and
 * SaveData_GetTileFlagGridState (+0x13c4).
 *
 * Both blocks are copied whole to and from a save slot
 * (SaveMenu_LoadSlotTwoLinkedPayloads.c:38-39, SaveMenu_WriteSlotTwoSave.c:67-68).
 * Related docs: docs/mechanics/auction.md (auction state, gil, chip balance),
 * docs/mechanics/bazaar.md and docs/mechanics/clan-privileges.md (roster
 * counters), docs/research/laws-quests-judges.md (flags and byte variables;
 * the current law is byte variable 0x172, main +0x2906).
 *
 * Getter prototypes stay in each source: their return types differ from
 * file to file and are part of the matched code.
 */

#define SAVE_MAIN_BLOCK_SIZE 0x3400
#define SAVE_SECONDARY_BLOCK_SIZE 0x1600
#define SAVE_FLAG_COUNT 0x800               /* SaveData_GetFlag.c:6, SaveData_SetFlag.c:6 clamp to 0x7ff */
#define SAVE_BYTE_VARIABLE_COUNT 0x258      /* SaveData_GetByteVariable.c:5, SaveData_SetByteVariable.c:5 clamp to 0x257 */
#define SAVE_INVENTORY_ENTRY_COUNT 0x27b    /* Inventory_CountOwnedEntries.c:18 */
#define SAVE_ITEM_LISTING_FLAG_COUNT 0x19c  /* ItemMenu_GetItemListingFlag.c:7 clamps to 0x19b */

/* ------------------------------------------------------------------ */
/* Main block sub-records                                              */
/* ------------------------------------------------------------------ */

/* Main +0x04, returned by SaveData_GetMenuOptionFlags (SaveData_GetMenuOptionFlags.c:4).
 * System_RunOptionsMenu reads and writes bits 0, 1, 2 and 4 as its four options
 * (System_RunOptionsMenu.c:113-116, :214-217); SaveData_ClearMenuOptionFlags.c:5-8
 * clears the same four. */
typedef struct SaveMenuOptionFlags {
    u32 alternateDirectionKeyMapping : 1;       /* bit 0 Battle_RunAbilityDirectionSelection.c:115, Battle_RunUnitDirectionSelection.c:91, */
                                                /*      MapCursor_HandleTileInput.c:45 */
    u32 textRevealDelay : 1;                    /* bit 1 set: row reveal delay 2, else 0 (Obj_BuildWindowTextPage.c:149, :215, :228) */
    u32 hideDisallowedEquipmentCandidates : 1;  /* bit 2 ItemMenu_RunItemList.c:223, ItemMenu_BuildItemList.c:28, */
                                                /*      PartyMenu_ProcessBankedItemSelection.c:143, PartyMenu_BuildBankedItemRows.c:106, */
                                                /*      PartyMenu_CanOpenEquipmentSelection.c:30 */
    u32 unk_bit3 : 1;                           /* bit 3 no reader */
    u32 showAbilityHelpMessage : 1;             /* bit 4 set: the ability record's help message (BattleMenuChoiceRuntime.c:71, */
                                                /*      UiWindow_SetAbilityTextRequest.c:27) */
    u32 unk_bits5 : 27;
} SaveMenuOptionFlags;
SYSTEM_DATA_ASSERT_SIZE(SaveMenuOptionFlags, 4);

/* Main +0x00, the base SaveData_GetMetadata returns. Its size is the start of the
 * roster at +0x80 (SaveData_GetUnitRosterBase.c:5), not a proven bound. */
typedef struct SaveMetadata {
    s16 mapViewX;                   /* 0x00 EventScript_SetSavedMapViewPosition.c:5, EventScript_GetSavedMapViewPosition.c:5 */
    s16 mapViewY;                   /* 0x02 EventScript_SetSavedMapViewPosition.c:6, EventScript_GetSavedMapViewPosition.c:6 */
    SaveMenuOptionFlags menuOptionFlags; /* 0x04 */
    u8 unk_08[0x10];                /* 0x08 */
    u8 nameEntryModeOneText[0x14];  /* 0x18 name entry mode 1 (NameEntryInputRuntime.c:384, :518), text substitution 1 */
                                    /*      (Text_ResolveSubstitution.c:26); message 0x32e8 (MsgGroupEventMessageRuntime.c:614, :619); */
                                    /*      0x14 bytes sanitized (SaveMenuRuntime.c:824-832) */
    u8 nameEntryModeZeroText[0x14]; /* 0x2c name entry mode 0 (NameEntryInputRuntime.c:381, :514), text substitution 0 and */
                                    /*      default (Text_ResolveSubstitution.c:22-24); slot summary copies 10 bytes */
                                    /*      (SaveMenu_BuildSlotSummary.c:29); sanitized SaveMenuRuntime.c:833-840; MsgGroupEventMessageRuntime.c:593 */
    u8 calendarDayIndex;            /* 0x40 1..0xf0, wraps to 1 (SaveData_AdvanceCalendarDay.c:7-8); starts 0x8c */
                                    /*      (SaveData_InitializeCalendarDayIndex.c:5); month = (v - 1) / 20 + 1 */
                                    /*      (SaveData_GetCalendarMonth.c:5-6) */
    u8 areaEfxChoiceDayIndex;       /* 0x41 day the cached choice was rolled (WorldMap_UpdateAreaEfxChoiceCache.c:12-13) */
    u8 cachedAreaEfxChoice;         /* 0x42 WorldMap_UpdateAreaEfxChoiceCache.c:20, :22; EventScript_OpRequestSceneTransition.c:41 */
    u8 unk_43;                      /* 0x43 */
    u8 selectedMessageIndex;        /* 0x44 SaveData_SetSelectedMessageIndex.c:5, SaveData_GetSelectedMessageIndex.c:5 */
    u8 unk_45[3];                   /* 0x45 */
    u16 playTimeHours;              /* 0x48 capped at 999 (SaveData_IncrementPlayTimeSecond.c:11-13); slot summary copies */
                                    /*      +0x48..+0x4b (SaveMenu_BuildSlotSummary.c:21) */
    u8 playTimeMinutes;             /* 0x4a SaveData_IncrementPlayTimeSecond.c:9-10 */
    u8 playTimeSeconds;             /* 0x4b SaveData_IncrementPlayTimeSecond.c:7-8 */
    u8 unk_4c[0x34];                /* 0x4c */
} SaveMetadata;
SYSTEM_DATA_ASSERT_SIZE(SaveMetadata, 0x80);

/* An inventory entry; three runs of them at main +0x1c3c
 * (Inventory_GetEntryArrayForItem.c:7-11: 0x19c at +0, 0x13 at +0x670, 0xcc at +0x6bc). */
typedef struct SaveInventoryEntry {
    u16 itemId;                     /* 0x00 0 = empty (Inventory_CountOwnedEntries.c:12) */
    s8 equippedCount;               /* 0x02 Inventory_BuildAvailableItemList.c:19 */
    s8 ownedCount;                  /* 0x03 Inventory_CountOwnedEntries.c:13 */
} SaveInventoryEntry;
SYSTEM_DATA_ASSERT_SIZE(SaveInventoryEntry, 4);

/* Main +0x2674, returned by SaveData_GetEventState (SaveData_GetEventState.c:5). Its
 * size is the start of the flag array at +0x2694 (SaveData_GetFlagArray.c:5). */
typedef struct SaveEventState {
    u16 eventState;                 /* 0x00 EventScript_GetSavedEventState.c:5, EventScript_SetSavedEventState.c:5; */
                                    /*      compared with item and auction minimums (include/item_data.h, include/auction_data.h) */
    u16 eventFileIndex;             /* 0x02 EventScript_GetSavedEventFileIndex.c:5, EventScript_SetSavedEventFileIndex.c:5 */
    u8 sceneActionMode;             /* 0x04 EventScript_GetSceneActionMode.c:5, EventScript_SetSceneActionMode.c:5 */
    u8 unk_05[2];                   /* 0x05 */
    s8 queueCount;                  /* 0x07 EventScript_Enqueue.c:7-8, EventScript_ClearQueue.c:8, EventScript_PopQueuedScript.c */
    s16 queuedScriptIds[6];         /* 0x08 EventScript_Enqueue.c:9, EventScript_ClearQueue.c:9, EventScript_PeekQueuedScript.c:6 */
    u16 entryDataSelection;         /* 0x14 0 stored as 0xffff (EventScript_SetSavedResourceSelection.c:12-13); */
                                    /*      EventScriptArchiveResources.c:283; +0x14 is EventScript_GetSavedResourceSelection */
    u16 programEntryIndex;          /* 0x16 EventScriptArchiveResources.c:217, :221 */
    u16 modeZeroSceneEntryIndex;    /* 0x18 EventScriptArchiveResources.c:216 */
    u16 modeOneSceneEntryIndex;     /* 0x1a EventScriptArchiveResources.c:220; +0x14..+0x1b cleared together */
                                    /*      (EventScript_SetSavedResourceSelection.c:16) */
    u8 unk_1c[4];                   /* 0x1c */
} SaveEventState;
SYSTEM_DATA_ASSERT_SIZE(SaveEventState, 0x20);

/* Main +0x29ec, returned by Auction_GetSavedState (Auction_GetSavedState.c:5). Layout as in
 * docs/mechanics/auction.md "Saved auction state"; its size is the start of the saved entry
 * records at +0x2a90. */
typedef struct SaveAuctionState {
    u16 progressCounters[10];       /* 0x00 five AuctionProgressCounterPair (include/auction_state.h) copied whole */
                                    /*      (Auction_Main.c:119-125, Auction_RunProgressCounterResults.c:182-187); */
                                    /*      AuctionSub_DrawCounterRow.c:33-42 */
    u8 areaResultBidderIds[0x18];   /* 0x14 by area id (Auction_StoreRecordResultBidder.c:8); WorldMap_ResetAuctions.c:36-39 */
                                    /*      fills 0x15; 0x18 is the gap to +0x2c */
    u16 areaLotItemIds[0x18];       /* 0x2c to the next field; by area id (Auction_RunRecordChoiceLoop.c:97, Auction_ShowRoundOpeningMessage.c:31) */
    u16 groupRewardItemIds[8];      /* 0x5c to the next field; by assignment group (WorldMap_RollAuctionReward.c:29, :41) */
    u8 groupFlags[8];               /* 0x6c to the next field; by assignment group (Auction_GetAssignmentGroupFlagMaskOne.c:7, */
                                    /*      Auction_GetAssignmentGroupFlagMaskTwo.c:7) */
    s8 groupLineupAreaIds[8][5];    /* 0x74 written WorldMap_RefreshAuctionLineup.c:46-71; read s8 */
                                    /*      AuctionSub_UpdateDetailRowHighlight.c:33, WorldMapMiniRuntime.c:1648 */
    u8 flagBytes[6];                /* 0x9c single-bit flags: +0x9c bit 0 WorldMap_HideMenuButtonOnAuctionPhaseMismatch.c:10, */
                                    /*      bits 1-5 Auction_TestMappedAssignmentGroupFlag.c:10-14, WorldMap_ResetAuctions.c:26-30; */
                                    /*      +0x9f bits 3-7, +0xa0 bits 0-7, +0xa1 bits 0-2 Auction_ProcessProgressThresholdEvents.c:97-138; */
                                    /*      +0xa1 bit 3 MenuGraphicsSubScreenMenuRuntime.c:193, :436; +0xa1 bit 4 */
                                    /*      Auction_BeginAuxGraphicsLoad.c:10, Auction_PresentAndStoreBidderResult.c:98 */
                                    /*      +0xa1 bit 5 AuctionSub_RunPendingOutcomeSequence.c:244-245, bit 6 :233-234 */
    u8 unk_a2[2];                   /* 0xa2 */
} SaveAuctionState;
SYSTEM_DATA_ASSERT_SIZE(SaveAuctionState, 0xa4);

/* One queued update of MenuWidget_UpdateEntryMappedFlagsAndBytes (MenuWidget_UpdateEntryMappedFlagsAndBytes.c:28-30). */
typedef struct SavePendingEntryMappingUpdate {
    u16 entryId;                    /* 0x00 */
    u8 mappingSelector;             /* 0x02 */
    u8 setMapping;                  /* 0x03 */
} SavePendingEntryMappingUpdate;
SYSTEM_DATA_ASSERT_SIZE(SavePendingEntryMappingUpdate, 4);

/* Main +0x3390 (MenuWidgetDeferredEntryStateRuntime.c:44, MenuWidget_UpdateEntryMappedFlagsAndBytes.c:14).
 * The two counts and the queue hold work deferred while system table 11 is unloaded. */
typedef struct SaveDeferredEntryState {
    u16 flaggedEntryCount : 13;     /* 0x00 SaveData_UpdateFlaggedEntryCount.c:23, SaveData_GetFlaggedEntryCount.c:6 */
    u16 stateFourEntryResultPending : 1;        /* bit 13 MenuWidget_GetStateFourEntryResultFlag.c:6, MenuWidgetEntryFilteringRuntime.c:370 */
    u16 entryGroupResultProcessingPending : 1;  /* bit 14 MenuWidget_GetEntryGroupResultProcessingPendingFlag.c:6, */
                                                /*      MenuWidgetEntryFilteringRuntime.c:383 */
    u16 entryResultValuesPending : 1;           /* bit 15 MenuWidget_GetPendingEntryResultValuesFlag.c:6, */
                                                /*      MenuWidgetEntryFilteringRuntime.c:385 */
    u8 pendingCalendarAdvanceCount; /* 0x02 MenuWidget_AdvanceAllEntryCalendarStates.c:11; MenuWidgetDeferredEntryStateRuntime.c:73-80 */
    u8 pendingMappingUpdateCount;   /* 0x03 MenuWidget_UpdateEntryMappedFlagsAndBytes.c:24-31; */
                                    /*      MenuWidgetDeferredEntryStateRuntime.c:81-91 */
    SavePendingEntryMappingUpdate pendingMappingUpdates[4]; /* 0x04 MenuWidgetDeferredEntryStateRuntime.c:86 */
} SaveDeferredEntryState;
SYSTEM_DATA_ASSERT_SIZE(SaveDeferredEntryState, 0x14);

/* ------------------------------------------------------------------ */
/* gMainSaveBlock                                                      */
/* ------------------------------------------------------------------ */

typedef struct SaveMainBlock {
    SaveMetadata metadata;          /* 0x0000 */
    Unit roster[UNIT_ROSTER_COUNT]; /* 0x0080 SaveData_GetUnitRosterBase.c:5, UnitRoster_GetArray.c:5 (include/unit.h) */
    Unit backupUnit;                /* 0x1b20 roster + 0x1aa0: UnitRoster_RemoveUnitToBackup.c:31-36, */
                                    /*      UnitRoster_RestoreUnitFromBackup.c:23 */
    SaveInventoryEntry inventory[SAVE_INVENTORY_ENTRY_COUNT]; /* 0x1c3c Inventory_GetEntryArray.c:5 */
    u8 itemListingFlags[0x34];      /* 0x2628 roster + 0x25a8, bit per item id (ItemMenu_GetItemListingFlag.c:8, */
                                    /*      ItemMenu_SetItemListingFlag.c:8; docs/mechanics/bazaar.md) */
    u32 gil;                        /* 0x265c roster + 0x25dc, 0..99999999 (SaveData_AdjustBoundedIntCounter.c:6-15); */
                                    /*      EventScript_QueryCurrency.c:5, ItemMenu_CheckPurchase.c:7 */
    u16 chargeAmount;               /* 0x2660 roster + 0x25e0, 0..9999 (SaveData_AdjustChargeAmountClamped.c:6-15); auction */
                                    /*      chip-purchase balance (AuctionSub_Main.c:52, :73) */
    u8 unk_2662[2];                 /* 0x2662 */
    u8 byteCounters[4];             /* 0x2664 roster + 0x25e4..7, 1..99 (SaveData_AdjustBoundedByteCounter.c via */
                                    /*      SaveData_AdjustByteCounterZero.c:6 ... SaveData_AdjustByteCounterThree.c:6); */
                                    /*      thresholds in ClanPub_AreCappedThresholdsMet.c:8-17 */
    u8 counterAdjustmentRecordId;   /* 0x2668 roster + 0x25e8, < 0x80 (SaveData_SetCounterAdjustmentRecordId.c:9); */
                                    /*      adjustment record index (ItemMenu_GetBuyPrice.c:9) */
    u8 unk_2669[0xb];               /* 0x2669 */
    SaveEventState eventState;      /* 0x2674 */
    u8 flags[SAVE_FLAG_COUNT / 8];  /* 0x2694 bit array (SaveData_GetFlagArray.c:5, SaveData_GetFlag.c:7) */
    u8 byteVariables[SAVE_BYTE_VARIABLE_COUNT]; /* 0x2794 flag array + 0x100 (SaveData_GetByteVariable.c:6, */
                                    /*      SaveData_SetByteVariable.c:6); [0x172] is the current law */
    SaveAuctionState auction;       /* 0x29ec */
    MenuWidgetSavedEntryRecord savedEntryRecords[MENU_WIDGET_SAVED_ENTRY_COUNT]; /* 0x2a90 entry_state.h; */
                                    /*      MenuWidget_GetSavedEntryRecord (MenuWidgetSavedEntryStateRuntime.c:73-74) */
    u8 textContentOrder[0x80];      /* 0x3290 MenuWidget_GetTextContentOrderStorage.c:5-6 */
    u8 messageImageOrder[0x80];     /* 0x3310 MenuWidget_GetMessageImageOrderStorage.c:5-6 */
    SaveDeferredEntryState deferredEntryState; /* 0x3390 */
    u8 unk_33a4[0x5c];              /* 0x33a4 */
} SaveMainBlock;
SYSTEM_DATA_ASSERT_SIZE(SaveMainBlock, SAVE_MAIN_BLOCK_SIZE);

/* ------------------------------------------------------------------ */
/* Secondary block sub-records                                         */
/* ------------------------------------------------------------------ */

/* Secondary +0x0000. Bits 9-14 are s32:1, as most of the earlier file-local
 * views declared them. Every user matches with these types, including the
 * stores in EventScript_ResetSavedSceneRuntimeState.c:18-22 and
 * EventScript_OpStartSceneRuntime.c:28, whose views had them as u32:1. */
typedef struct SaveSecondaryControlFlags {
    u32 savedBattleSlotIndex : 8;   /* bits 0-7 SaveData_UpdateSavedBattleSlotIndexForUnit.c:13, */
                                    /*      SaveData_GetUnitFromSavedBattleSlotIndex.c:7 */
    u32 unitPresentationRecorded : 1; /* bit 8 (0x02129aa1 bit 0): the unit presentation (the Law_Ihan */
                                    /*      law-violation sequence; event op 0x77 reaches it without the Law_Ihan */
                                    /*      files) has been recorded, once per battle (docs/mechanics/law.md:66, */
                                    /*      :148-150, :161; docs/research/laws-quests-judges.md:109-111, :121-125). Set by */
                                    /*      BattleVisual_RecordUnitPresentationSequenceCompletion.c:14-15, which */
                                    /*      returns when it is already set, and by script builtin 0x43 */
                                    /*      (ScriptBuiltin_SetSecondarySaveBitEight.c:13); cleared */
                                    /*      EventScript_ResetSavedSceneRuntimeState.c:18, EventScriptSceneModeSequence.c:103. */
                                    /*      Read BattleVisual_RunUnitPresentationSequence.c:95, */
                                    /*      UnitList_CollectUnitsWithUnsetTilePosition.c:15-16, */
                                    /*      MenuGraphics_RunMirroredUnitPreviewSequence.c:36, EventScript_StartSavedSubDisplaySetup.c:14, */
                                    /*      BattleMenuChoiceRuntime.c:606, UiWindowEntryResultFlowRuntime.c:202 */
    s32 preserveSavedState : 1;     /* bit 9 set over a scene save (SaveMenu_RunSceneSaveSequence.c:52, :74) and */
                                    /*      EventScript_RestartQueueFromSavedSelection.c:27; read EventScript_OpRequestMapUnloadAndWait.c:10-11, */
                                    /*      EventScript_OpStartSceneRuntime.c:26, Unit_RemoveFromBattle.c:35 */
    s32 bit10 : 1;                  /* bit 10 written EventScript_OpStartSceneRuntime.c:28; read Battle_HasUnitPlacementCapacity.c:13, */
                                    /*      EventScript_UpdateTask.c:189, Map_FitViewToMapBounds.c:54 */
    s32 battleStartBannerRequested : 1; /* bit 11 EventScript_ResetSavedSceneRuntimeState.c:19, EventScriptSceneModeSequence.c:158 */
    s32 battleStartTextRequested : 1;   /* bit 12 EventScript_ResetSavedSceneRuntimeState.c:20, */
                                    /*      Scene_RunBattleStartTextSequenceAndWait.c:14, EventScript_StartSavedSubDisplaySetup.c:13 */
    s32 bit13 : 1;                  /* bit 13 EventScript_StartSavedSubDisplaySetup.c:12, EventScriptSceneModeSequence.c:173 */
    s32 bit14 : 1;                  /* bit 14 set EventScript_OpSetSecondarySaveBitFourteen.c:6; read Battle_CountUnitMatches.c:85, */
                                    /*      Battle_GetEntryUnitPlacementLimit.c:21, UnitList_GetSavedSceneFilterMask.c:7 */
    u32 unk_bit15 : 1;              /* bit 15 no reader */
    u32 savedSceneResourceEntryId : 16; /* bits 16-31 EventScript_SetSavedSceneResourceEntryId.c:7, */
                                    /*      EventScript_GetSavedSceneResourceEntryId.c:7 */
} SaveSecondaryControlFlags;
SYSTEM_DATA_ASSERT_SIZE(SaveSecondaryControlFlags, 4);

/* Secondary +0x12dc: 0x18 battle map object tile data records, returned whole by
 * BattleMapObject_GetTileDataRecordPool (BattleMapObject_GetTileDataRecordPool.c:4) and one at a
 * time by BattleMapObject_GetTileData (an entry's +0x0c, BattleMapObject_GetTileData.c:2-3).
 * 0x18 * 4 bytes is the gap to +0x133c; BattleMapObject_TryClearTileData.c:10 clears one as 4 bytes.
 * Group 2 when the creating unit has UNIT_FLAG_ENEMY_SIDE, else group 1
 * (BattleVisual_RunActionListPresentations.c:37-38, BattleMapObject_CreateOrReplaceTileEntry.c:39-45). */
typedef struct SaveMapObjectTileData {
    u32 tileX : 4;                  /* bits 0-3 BattleMapObject_FindFirstEntryAtTile.c:11, BattleMapObject_FindNextEntryAtTile.c:11, */
                                    /*      BattleMapObject_CreateOrReplaceTileEntry.c:46 */
    u32 tileY : 4;                  /* bits 4-7 BattleMapObject_FindFirstEntryAtTile.c:11, BattleMapObject_FindNextEntryAtTile.c:11, */
                                    /*      BattleMapObject_CreateOrReplaceTileEntry.c:47 */
    u32 auxPlaybackSelector : 4;    /* bits 8-11 BattleMapObject_SetAuxPlaybackEnabled.c:12, BattleMapObject_RunTileInteractionEffect.c:32, */
                                    /*      Battle_ProcessQueuedUnitTileInteractions.c:84, BattleMapObject_CreateOrReplaceTileEntry.c:48 */
    u32 groupId : 4;                /* bits 12-15 1 or 2 (BattleMapObject_CreateOrReplaceTileEntry.c:40, :43), 0 (BattleMapObject_CreateFromPackedEntryTable.c:20); */
                                    /*      BattleMapObject_CountActiveEntriesByGroup.c:14-15, BattleMapObject_ReindexGroupEntries.c:14 */
    u32 isAllocated : 1;            /* bit 16 BattleMapObject_AcquireTileDataRecord.c:14-16, */
                                    /*      BattleMapObject_CountAllocatedTileDataRecords.c:17, BattleMapObject_GetActiveTileDataByIndex.c:15 */
    u32 auxPlaybackOverride : 1;    /* bit 17 BattleMapObject_SetAuxPlaybackEnabled.c:22, BattleMapObject_EnableAllTileAuxPlaybackOverrides.c:10, */
                                    /*      BattleVisual_RunActionListPresentations.c:40; read BattleMapObject_IsTileAuxPlaybackAllowed.c:11, */
                                    /*      Battle_IsActorTileAllowedBySearchAndObjects.c:41, Battle_TestAbilityTargetArea.c:83 */
    u32 auxPlaybackOverrideSnapshot : 1; /* bit 18 copy of bit 17 (BattleMapObject_SnapshotTileAuxPlaybackOverrides.c:15), */
                                    /*      copied back EventScript_RestoreBattleUnitsAndMapObjects.c:86 */
    u32 groupIndex : 3;             /* bits 19-21 BattleMapObject_ReindexGroupEntries.c:25, BattleMapObject_CompareGroupEntryIndices.c:8-9, */
                                    /*      BattleMapObject_FindFirstIndexedTileRecordInGroup.c:10 */
    u32 unk_bits22 : 2;             /* bits 22-23 no reader or writer */
    u32 unk_bits24 : 8;             /* bits 24-31 written BattleVisual_RunActionListPresentations.c:41, BattleMapObject_CreateOrReplaceTileEntry.c:51, */
                                    /*      BattleMapObject_CreateFromPackedEntryTable.c:19; read by builtin 0xc05 (BattleMapObject_DispatchScriptBuiltin.c:52) */
} SaveMapObjectTileData;
SYSTEM_DATA_ASSERT_SIZE(SaveMapObjectTileData, 4);

/* Secondary +0x133c: ten 8-byte records, byte 0 the key, 0 = free
 * (EfxAux_FindFreeSavedPlaybackRecord.c:5-13, EfxAux_ClearSavedPlaybackRecordByKey.c:5-16). */
typedef struct SaveEfxPlaybackRecord {
    u8 key;                         /* 0x00 EfxAux_GetSavedPlaybackRecordByIndex.c:7 */
    u8 unk_01[7];                   /* 0x01 */
} SaveEfxPlaybackRecord;
SYSTEM_DATA_ASSERT_SIZE(SaveEfxPlaybackRecord, 8);

/* Secondary +0x138c, returned by SaveData_GetSceneLoadParameters (SaveData_GetSceneLoadParameters.c:4);
 * cleared as 0x14 bytes (SaveData_UpdateSceneLoadParameters.c:32). */
typedef struct SaveSceneLoadParameters {
    u8 entryPaletteVariantSelector;     /* 0x00 SaveData_UpdateSceneLoadParameters.c:26 */
    u8 entryMapEffectResourceId;        /* 0x01 SaveData_UpdateSceneLoadParameters.c:24 */
    u8 unk_02;                          /* 0x02 */
    u8 entryMapEffectSequenceRequest;   /* 0x03 SaveData_UpdateSceneLoadParameters.c:25 */
    u8 paletteVariantSelector;          /* 0x04 EventScript_SetSceneLoadParameters.c:10; +4 is EventScript_GetSceneLoadParameters */
                                        /*      (EventScript_GetSceneLoadParameters.c:7) */
    u8 mapEffectResourceId;             /* 0x05 EventScript_SetSceneLoadParameters.c:8; Unit_CheckAbilityCondition.c:50 */
    u8 worldMapAreaId;                  /* 0x06 EventScript_SetSceneLoadParameters.c:11 */
    u8 mapEffectSequenceRequest;        /* 0x07 EventScript_SetSceneLoadParameters.c:9 */
    u16 entryMapId;                     /* 0x08 SaveData_UpdateSceneLoadParameters.c:21 */
    u16 selectedMapId;                  /* 0x0a EventScript_SetSelectedMapId.c:7, EventScript_GetSelectedMapId.c:7 */
    u8 unitTemplateIndex;               /* 0x0c SaveData_UpdateSceneLoadParameters.c:19; Text_ResolveUnitName.c:10-11. Copied from entry */
                                        /*      definition +0x2b, which the menu code names resultMessageOffset (entry_data.h) */
    u8 unitTypeIndex;                   /* 0x0d SaveData_UpdateSceneLoadParameters.c:20; Text_ResolveUnitName.c:13. From entry +0x2c */
                                        /*      (messageImageId in entry_data.h) */
    u8 midiId;                          /* 0x0e SaveData_UpdateSceneLoadParameters.c:23; EventScript_OpLoadMidi.c:19 */
    u8 streamId;                        /* 0x0f SaveData_UpdateSceneLoadParameters.c:22; EventScript_OpPlayStream.c:10, */
                                        /*      SaveMenu_RunSceneSaveSequence.c:83 */
    u8 sceneUnitCheckMode;              /* 0x10 SaveData_UpdateSceneLoadParameters.c:27; EventScript_ApplySceneUnitCountAndFlagChecks.c:11, */
                                        /*      a switch :18. From entry +0x2d (detailMessageOffset, a message offset in */
                                        /*      MenuWidget_UpdateEntryDetailMessages.c:25): the same bytes are read both ways */
    u8 queuedActionMode;                /* 0x11 one bit of the entry (SaveData_UpdateSceneLoadParameters.c:28); */
                                        /*      Scene_RunMenuTask.c:37, EventScript_ProcessSceneActionWithStatusChecks.c:19-20, */
                                        /*      Obj_RunSceneMenuChoiceList.c:55 */
    u8 selectedMessageRecordIndex;      /* 0x12 cleared SaveData_UpdateSceneLoadParameters.c:29; EventScript_OpSelectMessageRecord.c:5, */
                                        /*      EventScript_ReadSelectedMessageRecord.c:14 */
    u8 unk_13;                          /* 0x13 */
} SaveSceneLoadParameters;
SYSTEM_DATA_ASSERT_SIZE(SaveSceneLoadParameters, 0x14);

/* A save operation packed by SaveData_PackSceneEntryParameters.c:63-78 from
 * MenuEntryDefinition.saveOperations[] (include/entry_data.h MenuEntrySaveOperation a-d). */
typedef struct SaveSceneEntrySaveOperation {
    u32 a : 12;
    u32 b : 10;
    u32 c : 2;
    u32 d : 8;
} SaveSceneEntrySaveOperation;
SYSTEM_DATA_ASSERT_SIZE(SaveSceneEntrySaveOperation, 4);

/* Secondary +0x13a0: the record SaveData_PackSceneEntryParameters fills (0x24 bytes cleared,
 * SaveData_PackSceneEntryParameters.c:23; called SaveData_UpdateSceneLoadParameters.c:30). Also passed
 * to MenuWidget_ApplyEntryGroupResult (EventScript_OpApplyEntryGroupResult.c:15) and
 * UiWindow_CreateEntryUnitGrowthResultsFlowIfAbsent (EventScriptSceneModeSequence.c:191). */
typedef struct SaveSceneEntryParameters {
    u16 entryIds[8];                /* 0x00 0-terminated group member ids (SaveData_PackSceneEntryParameters.c:36-53); */
                                    /*      MenuWidget_PassesMessageIndexSelectionGroupGate.c:14-23 */
    SaveSceneEntrySaveOperation saveOperations[4]; /* 0x10 SaveData_PackSceneEntryParameters.c:63-78 */
    u8 baseGrowthGain;              /* 0x20 SaveData_PackSceneEntryParameters.c:79 */
    u8 entryFlags;                  /* 0x21 bit 0 no result values, bit 1 type 3, bit 2 type 4, bit 3 group with unk_62 */
                                    /*      (SaveData_PackSceneEntryParameters.c:29, :81-91); MenuWidget_PassesMessageIndexSelectionGroupGate.c:13 */
    u8 entryResultBonusSelector;    /* 0x22 kept across the clear (SaveData_PackSceneEntryParameters.c:22-24); */
                                    /*      MenuWidget_SetEntryResultBonusSelector.c:6, MenuWidget_GetEntryResultBonusSelector.c:6 */
    u8 unk_23;                      /* 0x23 */
} SaveSceneEntryParameters;
SYSTEM_DATA_ASSERT_SIZE(SaveSceneEntryParameters, 0x24);

/* Secondary +0x13c4, returned by SaveData_GetTileFlagGridState (SaveData_GetTileFlagGridState.c:4);
 * cleared as 0x108 bytes (SaveData_ClearTileFlagGridUnlessPreserved.c:7). */
typedef struct SaveTileFlagGrid {
    u8 prefixBytes[8];              /* 0x00 index & 7 (SaveData_SetTileFlagGridPrefixByte.c:5, SaveData_GetTileFlagGridPrefixByte.c:5) */
    u8 tileFlags[16][16];           /* 0x08 [y][x] (SaveData_GetTileFlagsAtPosition.c:5-7, SaveData_OrTileFlags.c:5-7) */
} SaveTileFlagGrid;
SYSTEM_DATA_ASSERT_SIZE(SaveTileFlagGrid, 0x108);

/* ------------------------------------------------------------------ */
/* gSecondarySaveBlock                                                 */
/* ------------------------------------------------------------------ */

typedef struct SaveSecondaryBlock {
    SaveSecondaryControlFlags controlFlags; /* 0x0000 */
    BattleSlot battleSlots[BATTLE_SLOT_COUNT]; /* 0x0004 BattleSlot_GetArray.c:4 (include/battle_slot.h) */
    Unit auxiliaryUnits[UNIT_AUXILIARY_POOL_COUNT]; /* 0x0514 Unit_GetAuxiliaryFullRecordPool.c:4 (include/unit.h) */
    u8 compactUnitRecords[UNIT_COMPACT_POOL_COUNT * UNIT_COMPACT_RECORD_SIZE]; /* 0x1264 Unit_GetCompactRecordPool.c:4; */
                                    /*      bytes, not Unit[] (include/unit.h) */
    SaveMapObjectTileData mapObjectTileData[0x18]; /* 0x12dc BattleMapObject_GetTileDataRecordPool.c:4; bit 16 = allocated */
                                    /*      (BattleMapObject_AcquireTileDataRecord.c:14-16) */
    SaveEfxPlaybackRecord efxPlaybackRecords[10]; /* 0x133c EfxAux_GetSavedPlaybackRecordByIndex.c:4-7 */
    SaveSceneLoadParameters sceneLoadParameters; /* 0x138c */
    SaveSceneEntryParameters sceneEntryParameters; /* 0x13a0 */
    SaveTileFlagGrid tileFlagGrid;  /* 0x13c4 */
    u16 lastRecordedUnitCommandAbilityId;     /* 0x14cc ScriptBuiltin_RunUnitCommandLoop.c:400-408; script op 0x6ac */
                                    /*      (ScriptBuiltin_DispatchGameDataOperations.c:1125); cleared */
                                    /*      EventScript_ResetSavedSceneRuntimeState.c:24 */
    u16 previousRecordedUnitCommandAbilityId; /* 0x14ce ScriptBuiltin_RunUnitCommandLoop.c:401; script op 0x6ad */
                                    /*      (ScriptBuiltin_DispatchGameDataOperations.c:1129); cleared */
                                    /*      EventScript_ResetSavedSceneRuntimeState.c:25 */
    u32 mapAnimationStates[0x40];   /* 0x14d0 Map_GetSavedAnimationStateByIndex.c:4-7; bit 19 set on reset */
                                    /*      (Map_ResetSavedAnimationStates.c:8-15) */
    u8 savedUnitIndexBytes[8];      /* 0x15d0 battle slot number + 1, 0 = free (Unit_AppendIndexToSavedByteList.c:14-31, */
                                    /*      UnitList_CollectUnitsInSavedIndexByteList.c:22-38, Unit_ClearSavedIndexByteList.c:5) */
    u8 battleSlotDirections[0x14];  /* 0x15d8 0x12 used (Unit_SetSavedBattleSlotDirection.c:4-6, */
                                    /*      Unit_GetSavedBattleSlotDirection.c:5-7); 0x14 cleared */
                                    /*      (Unit_ResetSavedBattleSlotDirectionStorage.c:5) */
    u8 recordedUnitAssociations[0x14]; /* 0x15ec 0x12 used (SaveData_SetRecordedUnitAssociation.c:5-8, */
                                    /*      SaveData_GetRecordedUnitAssociation.c:5-8); 0x14 cleared */
                                    /*      (SaveData_ClearRecordedUnitAssociationStorage.c:6) */
} SaveSecondaryBlock;
SYSTEM_DATA_ASSERT_SIZE(SaveSecondaryBlock, SAVE_SECONDARY_BLOCK_SIZE);

/*
 * Byte offset of a SaveMainBlock field. No offsetof (no stddef.h) here;
 * the null-pointer form folds to a constant.
 */
#define SAVE_MAIN_BLOCK_OFFSET(field) ((u32)&((SaveMainBlock *)0)->field)

/*
 * SaveData_GetUnitRosterBase() returns &main->roster (main + 0x80). Roster
 * users reach the rest of the block back from it: loads and stores through
 * SAVE_MAIN_BLOCK_FROM_ROSTER(...)->field fold the -0x80 into the offset, but
 * taking a field's address that way emits a separate sub, so address-only
 * users add the field offset to the roster pointer instead
 * (SAVE_ROSTER_FIELD_ADDRESS).
 */
#define SAVE_MAIN_BLOCK_FROM_ROSTER(rosterBase) ((SaveMainBlock *)((rosterBase) - SAVE_MAIN_BLOCK_OFFSET(roster)))
#define SAVE_ROSTER_FIELD_ADDRESS(rosterBase, field) \
    ((rosterBase) - SAVE_MAIN_BLOCK_OFFSET(roster) + SAVE_MAIN_BLOCK_OFFSET(field))

#endif

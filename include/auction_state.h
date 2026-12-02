#ifndef FFTA2_AUCTION_STATE_H
#define FFTA2_AUCTION_STATE_H

#include "system_data.h"
#include "menu_graphics_resource.h"
#include "sprite_resource.h"
#include "sprite_instance.h"

/*
 * Auction screen state (ov004).
 *
 * gAuction (0x0213e0c8, bss) holds three block pointers. The matching
 * readers require this 0x18-byte declaration for their instruction order.
 * AuctionControlState.c supplies the proven 0xc-byte object via a linker
 * alias. The last established field is at +0x08.
 *   +0x00 main graphics  0xb4   Auction_BeginMainGraphicsLoad.c:11-12, freed Auction_ReleaseMainGraphics.c:25-26
 *   +0x04 aux graphics   0x6c   Auction_BeginAuxGraphicsLoad.c:11-12, freed Auction_ReleaseAuxGraphics.c:13-14
 *   +0x08 runtime        0x8ef4 AuctionBidderRuntime.c:623-624
 *
 * AuctionRuntime (word 2) is typed below; its region sizes come from the
 * allocation and from the loops and stacks that bound them.
 *
 * Sources declare gAuction in several ways (the record, a u8 array, a
 * pointer to the main block); the extern stays in each source because the
 * declared type is part of the matched code, as with the getter
 * prototypes in battle_context.h.
 */

#define AUCTION_CONTROL_SIZE 0x18
#define AUCTION_MAIN_GRAPHICS_SIZE 0xb4
#define AUCTION_AUX_GRAPHICS_SIZE 0x6c
#define AUCTION_RUNTIME_SIZE 0x8ef4
#define AUCTION_BLINK_SPRITE_COUNT 4

/* The block gAuction word 0 points to; cleared whole at Auction_BeginMainGraphicsLoad.c:12. */
typedef struct AuctionMainGraphics {
    MenuGraphicsPaletteResource palette;        /* 0x00 file 0x50: Auction_BeginMainGraphicsLoad.c:14-17,33, */
                                                /*      Auction_UploadMainGraphicsAndCreateText.c:15 */
    MenuGraphicsCharacterResource characters;   /* 0x24 file 0x4f: Auction_BeginMainGraphicsLoad.c:18-20,34; */
                                                /*      characterData + 0x6000 Auction_LoadItemIconTileGraphics.c:54 */
    MenuGraphicsTilemapResource bg0Tilemap;     /* 0x48 file 0x53, BG 0: Auction_BeginMainGraphicsLoad.c:21-26,35; */
                                                /*      tilemapData Auction_WriteBidderSlotTilemap.c:17 */
    MenuGraphicsTilemapResource bg2Tilemap;     /* 0x70 file 0x53, BG 2: Auction_BeginMainGraphicsLoad.c:27-32,36; */
                                                /*      Auction_FinishMainGraphicsLoads.c:17 */
    s32 bidderTextObjectIds[6];                 /* 0x98 one per bidder list entry: Auction_UploadMainGraphicsAndCreateText.c:34, */
                                                /*      Auction_ReleaseMainGraphics.c:14; length = gap to the next field */
    s32 recordTextObjectId;                     /* 0xb0 -1 = none: Auction_BeginMainGraphicsLoad.c:13, */
                                                /*      Auction_ReplaceRecordOrItemTextObject.c:16-17,29 */
} AuctionMainGraphics;
SYSTEM_DATA_ASSERT_SIZE(AuctionMainGraphics, AUCTION_MAIN_GRAPHICS_SIZE);

/* A blink sprite (8 bytes): Auction_UpdateBlinkSprites.c:20-28, Auction_FindFreeBlinkSprite.c:12. */
typedef struct AuctionBlinkSprite {
    s8 active;                      /* 0x00 Auction_FindFreeBlinkSprite.c:12, Auction_UpdateBlinkSprites.c:21 */
    u8 drawAttribute;               /* 0x01 Auction_UpdateBlinkSprites.c:23 */
    s8 toggleCounter;               /* 0x02 counts to 0x18: Auction_UpdateBlinkSprites.c:24-26 */
    s8 alternateFrame;              /* 0x03 Auction_UpdateBlinkSprites.c:22,27 */
    s16 firstMetadataIndex;         /* 0x04 Auction_UpdateBlinkSprites.c:22 */
    s16 secondMetadataIndex;        /* 0x06 Auction_UpdateBlinkSprites.c:22 */
} AuctionBlinkSprite;
SYSTEM_DATA_ASSERT_SIZE(AuctionBlinkSprite, 8);

/* The block gAuction word 1 points to; 0 when the saved state's bit skips it (Auction_BeginAuxGraphicsLoad.c:10). */
typedef struct AuctionAuxGraphics {
    MenuGraphicsSpriteResource sprites;         /* 0x00 file 0x52: Auction_BeginAuxGraphicsLoad.c:13-17; */
                                                /*      lists Auction_UpdateBlinkSprites.c:23 */
    MenuGraphicsPaletteResource palette;        /* 0x28 file 0x51: Auction_BeginAuxGraphicsLoad.c:18-22 */
    AuctionBlinkSprite blinkSprites[AUCTION_BLINK_SPRITE_COUNT]; /* 0x4c i < 4: Auction_FindFreeBlinkSprite.c:12-16 */
} AuctionAuxGraphics;
SYSTEM_DATA_ASSERT_SIZE(AuctionAuxGraphics, AUCTION_AUX_GRAPHICS_SIZE);

#define AUCTION_BIDDER_COUNT 6
#define AUCTION_BIDDER_ENTRY_SIZE 0x118
#define AUCTION_PROGRESS_COUNTER_COUNT 10
#define AUCTION_INDICATOR_RECORD_COUNT 0x20

/* A bidder's slot marker motion node (0x10): AuctionBidderRuntime.c:138-151. */
typedef struct AuctionBidderMotionNode {
    s8 active;                      /* 0x00 AuctionBidderRuntime.c:106, :150 */
    u8 unk_01[3];                   /* 0x01 */
    s32 xFixed;                     /* 0x04 fx12 */
    s32 velocityFixed;              /* 0x08 */
    s32 delay;                      /* 0x0c frames left: AuctionBidderRuntime.c:139-140 */
} AuctionBidderMotionNode;
SYSTEM_DATA_ASSERT_SIZE(AuctionBidderMotionNode, 0x10);

/* A bidder entry (0x118), six from runtime +0x114: Auction_InitializeBidderSlots (AuctionBidderRuntime.c:478-487). */
typedef struct AuctionBidderEntry {
    u8 *slotValues[4];              /* 0x00 the bidder's four slot value bytes: AuctionBidderRuntime.c:484-487 */
    s8 active;                      /* 0x10 AuctionBidderRuntime.c:86, :480 */
    s8 selectedSlotIndex;           /* 0x11 4 = none: AuctionBidderRuntime.c:481 */
    s8 settledCount;                /* 0x12 AuctionBidderRuntime.c:100, :151, :483 */
    s8 bidderId;                    /* 0x13 AuctionBidderRuntime.c:482, Auction_FindCurrentBidderIndex.c:13 */
    s8 slotDisabledFlags[4];        /* 0x14 Auction_HandleScriptCommand.c:88 */
    AuctionBidderMotionNode motionNodes[16]; /* 0x18 AuctionBidderRuntime.c:106, :138 */
} AuctionBidderEntry;
SYSTEM_DATA_ASSERT_SIZE(AuctionBidderEntry, AUCTION_BIDDER_ENTRY_SIZE);

/* Bidder order (8 bytes), runtime +0x924: Auction_FindBidderOrderIndex.c:12, Auction_FindBidderOrderTieStart.c:14-19. */
typedef struct AuctionBidderOrderEntry {
    s8 bidderId;                    /* 0x00 Auction_FindBidderOrderIndex.c:12 */
    u8 unk_01[3];                   /* 0x01 */
    s32 sortValue;                  /* 0x04 Auction_FindBidderOrderTieStart.c:14,19 */
} AuctionBidderOrderEntry;
SYSTEM_DATA_ASSERT_SIZE(AuctionBidderOrderEntry, 8);

/* A bidder sprite state (0xc), runtime +0xa10: Auction_UpdateBidderAnimationRequests.c:14-23. */
typedef struct AuctionBidderSpriteState {
    u16 currentAnimationId;         /* 0x00 Auction_CreateBidderSpriteContexts.c:32,47 */
    u16 requestedAnimationId;       /* 0x02 Auction_UpdateBidderAnimationRequests.c:15-22 */
    s8 currentValue;                /* 0x04 Auction_UpdateBidderAnimationRequests.c:22-23, Auction_ResetBidderSpriteStates.c:18 */
    s8 previousValue;               /* 0x05 Auction_UpdateBidderAnimationRequests.c:22-23, Auction_ResetBidderSpriteStates.c:19 */
    u16 unk_06;                     /* 0x06 */
    struct AuctionSpriteContext *contextHandle; /* 0x08 Auction_CreateSpriteContext result (AuctionSpriteRuntime.c:90): */
                                    /*      Auction_CreateBidderSpriteContexts.c:44-45, released Auction_WaitAndReleaseBidderSpriteContexts.c:52-53 */
} AuctionBidderSpriteState;
SYSTEM_DATA_ASSERT_SIZE(AuctionBidderSpriteState, 0xc);

/* A state indicator task record (0x18), 32 from runtime +0xa58: Auction_QueueBidderStateIndicator.c:19-46. */
typedef struct AuctionIndicatorRecord {
    void *task;                     /* 0x00 0 = free; its argument points back here: Auction_QueueBidderStateIndicator.c:40-43 */
    s32 key;                        /* 0x04 Auction_QueueBidderStateIndicator.c:23,37 */
    s32 x;                          /* 0x08 Auction_QueueBidderStateIndicator.c:45 */
    s32 y;                          /* 0x0c Auction_QueueBidderStateIndicator.c:46 */
    u32 unk_10;                     /* 0x10 */
    u32 stopRequested;              /* 0x14 Auction_QueueBidderStateIndicator.c:23,38, Auction_Main.c */
} AuctionIndicatorRecord;
SYSTEM_DATA_ASSERT_SIZE(AuctionIndicatorRecord, 0x18);

/* A progress counter pair (4 bytes), five at runtime +0x9f4; copied whole to and from the save
 * block (Auction_Main.c:120-127, Auction_RunProgressCounterResults.c:181-187). */
typedef struct AuctionProgressCounterPair {
    u16 unk_00;                     /* 0x00 */
    u16 count;                      /* 0x02 clamped to 999: Auction_UpdateRankMatchedBidderRequests.c:62-63 */
} AuctionProgressCounterPair;

/*
 * The block gAuction word 2 points to: 0x8ef4 bytes, allocated and cleared
 * at AuctionBidderRuntime.c:623-624 (Auction_InitializeRuntimeResources).
 * Several readers spell high offsets as two additions (runtime + 0x800 +
 * 0x124 for +0x924, + 0x8d00 + 0x9e for +0x8d9e); that is the matched
 * code's spelling, not another structure.
 */
typedef struct AuctionRuntime {
    void *tasks[8];                 /* 0x0000 Task_Create results: AuctionBidderRuntime.c:626-635; killed at :790-797 */
    u32 unk_0020;                   /* 0x0020 */
    u32 layoutResource;             /* 0x0024 UiLayout_Load: AuctionBidderRuntime.c:59 */
    u32 miniMapLayoutResource;      /* 0x0028 AuctionBidderRuntime.c:714, Auction_HandleAreaAssignmentDisplayMessage.c:30 */
    u32 dslResource;                /* 0x002c UiDsl_SubmitLoadDescriptor: AuctionBidderRuntime.c:721, Auction_HandleProgressCounterListMessage.c:35 */
    u32 foundation4BitTexture;      /* 0x0030 AuctionBidderRuntime.c:711, Auction_DrawProgressThresholdRectPair.c:17 */
    s32 bidderDisplayWindowId;      /* 0x0034 Auction_InitializeBidderDisplaySprites.c:33 */
    s32 blinkIndicatorWindowId;     /* 0x0038 Auction_RunBlinkSpriteMessageSequence.c:25 */
    u32 unk_003c;                   /* 0x003c */
    u32 textures[7];                /* 0x0040 Auction_CreateTextureFromMemory results 0-6: AuctionBidderRuntime.c:686-692; */
                                    /*        [3] Auction_DrawDecimalDigits.c:26, [4] Auction_DrawProgressGauge.c:82, [5] Auction_DrawNextPointIndicationTexture.c:8 */
    struct ScriptVm *scriptVm;      /* 0x005c the auction script VM (include/script_vm.h): AuctionBidderRuntime.c:756-759, freed :306-307, :810-811 */
    s32 progressCounter;            /* 0x0060 Auction_RunBidderStepSequence.c:25, Auction_RunRecordChoiceLoop.c:119 */
    s32 roundLength;                /* 0x0064 AuctionBidderRuntime.c:316 */
    s32 bidderSelectedSlots[AUCTION_BIDDER_COUNT]; /* 0x0068 4 = none, i < 6 reset: Auction_ResetBidderSlotSelections.c:11; */
                                    /*        [0] the player's: Auction_SelectBidderSlot.c:15 */
    s8 bidderState[AUCTION_BIDDER_COUNT];       /* 0x0080 Auction_ConfigureBidderAnimationRequest.c:34, Auction_InitializeBidderCountdowns.c:37 */
    s8 queuedBidderState[AUCTION_BIDDER_COUNT]; /* 0x0086 Auction_InitializeBidderCountdowns.c:38, Auction_ProcessBidderStateAndCountdownTask.c:33 */
    u8 rankEffectPending[AUCTION_BIDDER_COUNT]; /* 0x008c Auction_ConfigureBidderAnimationRequest.c:33, Auction_InitializeBidderCountdowns.c:39 */
    u8 bidderChancePercent[AUCTION_BIDDER_COUNT]; /* 0x0092 Auction_InitializeBidderCountdowns.c:31, Auction_ResetBidderSchedulingState.c:15 */
    s32 countdownReload[AUCTION_BIDDER_COUNT];  /* 0x0098 Auction_ConfigureBidderAnimationRequest.c:35, Auction_InitializeBidderCountdowns.c:32 */
    s32 countdown[AUCTION_BIDDER_COUNT];        /* 0x00b0 Auction_ConfigureBidderAnimationRequest.c:36, Auction_InitializeBidderCountdowns.c:41 */
    s32 savedAreaId;                /* 0x00c8 byte variable 0x16: AuctionBidderRuntime.c:625 */
    s32 progressThresholdCount;     /* 0x00cc AuctionBidderRuntime.c:338, Auction_InitializeBidderCountdowns.c:21 */
    s32 scaledProgressThresholds[8]; /* 0x00d0 AuctionBidderRuntime.c:330 */
    s32 roundTickThresholds[9];     /* 0x00f0 AuctionBidderRuntime.c:349, Auction_InitializeBidderCountdowns.c:24 */
    AuctionBidderEntry bidders[AUCTION_BIDDER_COUNT]; /* 0x0114 AuctionBidderRuntime.c:80, Auction_ApplyPendingBidderCountTransfers.c:15 */
    struct { s32 xFixed; s8 isExtraSlot; u8 unk_05[3]; } renderItems[48]; /* 0x07a4 display render items: AuctionBidderRuntime.c:94-96; length = gap; */
                                    /*        isExtraSlot, set for the extra-slot items (:120), draws textures[1] (:190-195) */
    AuctionBidderOrderEntry bidderOrder[AUCTION_BIDDER_COUNT]; /* 0x0924 Auction_BuildBidderOrderWithRandomTies.c:30 */
    u8 *groupRecords;               /* 0x0954 table 27: AuctionBidderRuntime.c:231 */
    u8 *bidderData;                 /* 0x0958 table 28: AuctionBidderRuntime.c:659, Auction_CreateBidderSpriteContexts.c:39 */
    u8 *progressCounterData;        /* 0x095c table 29: AuctionBidderRuntime.c:660, Auction_HandleProgressCounterListMessage.c:77 */
    u8 *assignmentCountWeights;     /* 0x0960 table 30: AuctionBidderRuntime.c:661 */
    u8 *actionChoiceData;           /* 0x0964 table 31: AuctionBidderRuntime.c:662, Auction_AddConfiguredCountToMatchingBidders.c:11 */
    u8 *assignmentGroupData;        /* 0x0968 table 32: AuctionBidderRuntime.c:663 */
    s8 currentBidderId;             /* 0x096c Auction_RunBidderStepSequence.c:27, Auction_RunRecordChoiceLoop.c:156 */
    s8 progressThresholdIndex;      /* 0x096d AuctionBidderRuntime.c:402, Auction_InitializeBidderCountdowns.c:21 */
    s8 processedThresholdCount;     /* 0x096e Auction_RunBidderStepSequence.c:29, Auction_RunRecordChoiceLoop.c:158 */
    u8 bidderProgressActive;        /* 0x096f Auction_RunBidderStepSequence.c:30 */
    s8 recordChoiceDone;            /* 0x0970 Auction_RunRecordChoiceLoop.c:68 */
    s8 recordChoiceStarted;         /* 0x0971 Auction_RunRecordChoiceLoop.c:66 */
    s8 currentAreaIndex;            /* 0x0972 Auction_RunRecordChoiceLoop.c:74, Auction_ShowRoundOpeningMessage.c:28 */
    s8 areaCount;                   /* 0x0973 Auction_Main.c:137, Auction_RunRecordChoiceLoop.c:74 */
    u32 scriptLimit;                /* 0x0974 compared with a script argument: Auction_HandleScriptCommand.c:91,99 */
    struct { u8 *data; u32 byteCount; } palettes[5]; /* 0x0978 palette file data and size: AuctionBidderRuntime.c:729-738, freed :750-753, :813 */
    s32 unk_09a0;                   /* 0x09a0 AuctionBidderRuntime.c:131, Auction_HandleRoundExitChoiceInput.c:28 */
    s32 gaugeX;                     /* 0x09a4 AuctionBidderRuntime.c:67 */
    u8 areaPaletteBanks[4];         /* 0x09a8 AuctionBidderRuntime.c:745, Auction_HandleAreaAssignmentDisplayMessage.c:67 */
    s32 listedTextObjectIds[16];    /* 0x09ac Auction_Main.c:155, Auction_DestroyListedUiObjects.c:12; length = gap */
    s32 listedTextObjectCount;      /* 0x09ec Auction_DestroyListedUiObjects.c:15, Auction_RunRecordChoiceLoop.c:55 */
    s32 roundExitChoice;            /* 0x09f0 AuctionBidderRuntime.c:152, Auction_BuildBidderOrderWithRandomTies.c:92 */
    AuctionProgressCounterPair progressCounterPairs[5]; /* 0x09f4 Auction_HandleProgressCounterListMessage.c:86, Auction_RunProgressCounterResults.c:181 */
    s8 pendingSlotEffects[AUCTION_BIDDER_COUNT]; /* 0x0a08 Auction_RunPendingBidderSlotEffects.c:35 */
    u8 unk_0a0e[2];                 /* 0x0a0e */
    AuctionBidderSpriteState spriteStates[AUCTION_BIDDER_COUNT]; /* 0x0a10 Auction_CreateBidderSpriteContexts.c:22, Auction_InitializeBidderCountdowns.c:22 */
    AuctionIndicatorRecord indicators[AUCTION_INDICATOR_RECORD_COUNT]; /* 0x0a58 i < 0x20: Auction_QueueBidderStateIndicator.c:19-27 */
    void *effectUpdateTask;         /* 0x0d58 copy of tasks[4]: AuctionBidderRuntime.c:632, Auction_HandleRoundExitChoiceInput.c:29 */
    void *projectionTask;           /* 0x0d5c copy of tasks[3]: AuctionBidderRuntime.c:630, Auction_HandleRoundExitChoiceInput.c:30 */
    s8 counterListActive;           /* 0x0d60 Auction_RunProgressCounterResults.c:68 */
    s8 counterListAdvance;          /* 0x0d61 Auction_RunProgressCounterResults.c:67 */
    s8 counterListTick;             /* 0x0d62 Auction_HandleProgressCounterListMessage.c:81, Auction_RunProgressCounterResults.c:66 */
    s8 detailPanelShown;            /* 0x0d63 Auction_RunProgressCounterResults.c:106 */
    s8 counterActive[AUCTION_PROGRESS_COUNTER_COUNT]; /* 0x0d64 i < 10: Auction_ProcessProgressThresholdEvents.c:61, Auction_RunProgressCounterResults.c:60 */
    s8 counterAnimationStages[AUCTION_PROGRESS_COUNTER_COUNT]; /* 0x0d6e Auction_DrawProgressCounterListItem.c:64, Auction_HandleProgressCounterListMessage.c:229 */
    s8 counterAnimationTicks[AUCTION_PROGRESS_COUNTER_COUNT]; /* 0x0d78 Auction_HandleProgressCounterListMessage.c:226, Auction_RunProgressCounterResults.c:62 */
    u8 unk_0d82[2];                 /* 0x0d82 */
    s32 rankEffectHandle;           /* 0x0d84 Auction_HandleRoundExitChoiceInput.c:51 */
    u8 unk_0d88[4];                 /* 0x0d88 */
    s8 pendingAreaIds[5];           /* 0x0d8c AuctionBidderRuntime.c:676 */
    s8 assignmentAreaIds[5];        /* 0x0d91 AuctionBidderRuntime.c:677, Auction_HandleAreaAssignmentDisplayMessage.c:61 */
    u8 unk_0d96[2];                 /* 0x0d96 */
    u8 effectStack[0x2000];         /* 0x0d98 temporary stack for Auction_CreateAndStartEffect: Auction_RunBidderSlotEffectTask.c:29 */
    u8 unk_2d98[0x6000];            /* 0x2d98 */
    u8 itemIconPaletteIndices[4];   /* 0x8d98 Auction_LoadItemIconTileGraphics.c:46 (the loop allows 5); length = gap */
    s8 recordTextRefreshPending;    /* 0x8d9c set when the next area is shown (Auction_RunRecordChoiceLoop.c:127); the window */
                                    /*      refreshes the record text and clears it (Auction_HandleRecordChoiceLayout4Message.c:26,36-38) */
    s8 detailPanelAvailable;        /* 0x8d9d Auction_ProcessProgressThresholdEvents.c:112, Auction_RunProgressCounterResults.c:80 */
    u16 messageIds[7];              /* 0x8d9e Auction_InitializeMessageIds.c:9-22, Auction_PresentAndStoreBidderResult.c:68-72 */
    u8 hitRects[0x144];             /* 0x8dac HitRects_*: Auction_RegisterInputHitRects.c:31-39, Auction_UnregisterInputHitRects.c:8; */
                                    /*        length = gap to the next field */
    s32 counterRevealFlags;         /* 0x8ef0 Auction_RunProgressCounterResults.c:70 */
} AuctionRuntime;
SYSTEM_DATA_ASSERT_SIZE(AuctionRuntime, AUCTION_RUNTIME_SIZE);


typedef struct AuctionControl {
    AuctionMainGraphics *mainGraphics; /* 0x00 Auction_BeginMainGraphicsLoad.c:11, Auction_QueueMainTilemaps.c:8 */
    AuctionAuxGraphics *auxGraphics; /* 0x04 Auction_BeginAuxGraphicsLoad.c:11, Auction_UpdateBlinkSprites.c:14 */
    struct AuctionRuntime *runtime; /* 0x08 0x8ef4 bytes: AuctionBidderRuntime.c:623, Auction_UnregisterInputHitRects.c:8 */
    u8 readerViewTail[0xc];
} AuctionControl;
SYSTEM_DATA_ASSERT_SIZE(AuctionControl, AUCTION_CONTROL_SIZE);

/*
 * The auction sprite system: one heap block of 0xa4e4 bytes that
 * Auction_CreateSpriteSystem allocates and clears (AuctionSpriteRuntime.c:42-43)
 * and Auction_InitSpriteSystemTask publishes in gAuctionSpriteSystem (:36).
 * It opens with the two regions BattleContext opens with (battle_context.h),
 * but it is not a BattleContext (0xc950 bytes): +0x9db8 is a command pool,
 * not a UnitActorManager. The regions tile the block with no gap:
 *   +0x0000 sprite resource cache  0x3dec       SpriteResource_InitCacheBlocking, AuctionSpriteRuntime.c:24
 *   +0x3dec sprite anim manager    0x5fcc       SpriteAnim_InitManager, AuctionSpriteRuntime.c:25
 *   +0x9db8 commands               0x18 x 0x18  Auction_FindFreeSpriteCommand (AuctionSpriteRuntime.c:142-145)
 *   +0x9ff8 contexts               8 x 0x9c     Auction_FindFreeSpriteContext (AuctionSpriteRuntime.c:81-84)
 *   +0xa4d8 context list, update task, draw task, up to the allocation size
 */

#define AUCTION_SPRITE_SYSTEM_SIZE 0xa4e4
#define AUCTION_SPRITE_COMMAND_SIZE 0x18
#define AUCTION_SPRITE_COMMAND_COUNT 0x18
#define AUCTION_SPRITE_CACHE_ENTRY_SIZE 0x14
#define AUCTION_SPRITE_CONTEXT_SIZE 0x9c
#define AUCTION_SPRITE_CONTEXT_COUNT 8

/* A queued sprite command (0x18), cleared whole at AuctionSpriteRuntime.c:154. */
typedef struct AuctionSpriteCommand {
    struct AuctionSpriteCommand *next; /* 0x00 List_* link (List_Remove.c:4-5): Auction_ProcessSpriteCommandQueue.c:11 */
    struct AuctionSpriteCommand *prev; /* 0x04 List_Remove.c:10,18 */
    u32 inUse;                      /* 0x08 0 = free (AuctionSpriteRuntime.c:142), set :155, */
                                    /*      cleared Auction_ProcessSpriteCommandQueue.c:25, AuctionSpriteRuntime.c:122 */
    u32 commandKind;                /* 0x0c 0 play an animation, 1 wait for it to finish: Auction_ProcessSpriteCommandQueue.c:12-23 */
    u32 flags;                      /* 0x10 bit0 paused, bit1 looping: AuctionSpriteRuntime.c:159-160, */
                                    /*      Auction_ProcessSpriteAnimationCommand.c:25-27 */
    u16 animationId;                /* 0x14 AuctionSpriteRuntime.c:157, Auction_ProcessSpriteAnimationCommand.c:19,34 */
    u16 direction;                  /* 0x16 AuctionSpriteRuntime.c:158, Auction_ProcessSpriteAnimationCommand.c:20-21,43 */
} AuctionSpriteCommand;
SYSTEM_DATA_ASSERT_SIZE(AuctionSpriteCommand, AUCTION_SPRITE_COMMAND_SIZE);

/* A context's cached animation (0x14), cleared whole at Auction_ProcessSpriteAnimationCommand.c:37. */
typedef struct AuctionSpriteCacheEntry {
    struct AuctionSpriteCacheEntry *next; /* 0x00 List_* link: Auction_FindOrRecycleSpriteCacheEntry.c:19-21 */
    struct AuctionSpriteCacheEntry *prev; /* 0x04 List_Remove.c:10,18 */
    u32 inUse;                      /* 0x08 Auction_FindOrRecycleSpriteCacheEntry.c:12,25, Auction_ProcessSpriteAnimationCommand.c:38 */
    u32 animationId;                /* 0x0c the List_FindByKey key (List_FindByKey.c:7,13): Auction_ProcessSpriteAnimationCommand.c:34,40 */
    SpriteAnimation *animation;     /* 0x10 SpriteAnim_Create result: Auction_ProcessSpriteAnimationCommand.c:41; */
                                    /*      released Auction_FindOrRecycleSpriteCacheEntry.c:27 */
} AuctionSpriteCacheEntry;
SYSTEM_DATA_ASSERT_SIZE(AuctionSpriteCacheEntry, AUCTION_SPRITE_CACHE_ENTRY_SIZE);

/* A sprite context (0x9c), cleared whole at AuctionSpriteRuntime.c:93. */
typedef struct AuctionSpriteContext {
    struct AuctionSpriteContext *next; /* 0x00 AuctionSpriteSystem.contextList link: AuctionSpriteRuntime.c:62, */
                                    /*      Auction_ProcessSpriteCommandQueues.c:8 */
    struct AuctionSpriteContext *prev; /* 0x04 List_Remove.c:10,18 */
    s32 useCount;                   /* 0x08 AuctionSpriteRuntime.c:94, :115-116; free when 0 (:81) */
    struct AuctionSpriteContext *self; /* 0x0c the List_FindByKey key slot (List_FindByKey.c:7), set to the context: AuctionSpriteRuntime.c:95 */
    AuctionSpriteCacheEntry entryPool[2]; /* 0x10 i < 2: Auction_FindOrRecycleSpriteCacheEntry.c:12-15 */
    u16 resourceId;                 /* 0x38 AuctionSpriteRuntime.c:102, Auction_ProcessSpriteAnimationCommand.c:41 */
    u16 paletteIndexOffset;         /* 0x3a AuctionSpriteRuntime.c:101, Auction_ProcessSpriteAnimationCommand.c:18,46 */
    SpriteInstance instance;        /* 0x3c AuctionSpriteRuntime.c:96-103, Auction_ProcessSpriteAnimationCommand.c:56-57 */
    AuctionSpriteCommand *commands; /* 0x90 queued commands: AuctionSpriteRuntime.c:118-123, :161, Auction_ProcessSpriteCommandQueue.c:7,26 */
    AuctionSpriteCacheEntry *cachedSprites; /* 0x94 AuctionSpriteRuntime.c:127-131, Auction_FindOrRecycleSpriteCacheEntry.c:16,26 */
    AuctionSpriteCacheEntry *currentSpriteEntry; /* 0x98 the entry drawn: Auction_ProcessSpriteAnimationCommand.c:17-30,51 */
} AuctionSpriteContext;
SYSTEM_DATA_ASSERT_SIZE(AuctionSpriteContext, AUCTION_SPRITE_CONTEXT_SIZE);

typedef struct AuctionSpriteSystem {
    SpriteResourceCache resourceCache; /* 0x0000 AuctionSpriteRuntime.c:24, :68; Auction_UpdateSpriteSystemTask.c:9-10 */
    SpriteAnimManager spriteAnimManager; /* 0x3dec AuctionSpriteRuntime.c:25, :67; Auction_UpdateSpriteSystemTask.c:11, */
                                    /*      Auction_DrawSpriteSystemTask.c:4; */
                                    /*      its managerFlags and callbacks AuctionSpriteRuntime.c:26-31 */
    AuctionSpriteCommand commands[AUCTION_SPRITE_COMMAND_COUNT]; /* 0x9db8 i < 0x18: AuctionSpriteRuntime.c:142-145 */
    AuctionSpriteContext contexts[AUCTION_SPRITE_CONTEXT_COUNT]; /* 0x9ff8 i < 8: AuctionSpriteRuntime.c:81-84 */
    AuctionSpriteContext *contextList; /* 0xa4d8 list head: AuctionSpriteRuntime.c:59, :104, :117, Auction_ProcessSpriteCommandQueues.c:4 */
    u32 *updateTask;                /* 0xa4dc Task_Create result, argument = the system: AuctionSpriteRuntime.c:32,34; */
                                    /*      killed :69, paused and resumed :181-186 */
    u32 *drawTask;                  /* 0xa4e0 AuctionSpriteRuntime.c:33,35; killed :70 */
} AuctionSpriteSystem;
SYSTEM_DATA_ASSERT_SIZE(AuctionSpriteSystem, AUCTION_SPRITE_SYSTEM_SIZE);

#endif

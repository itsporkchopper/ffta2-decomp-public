#ifndef FFTA2_AUCTION_SUB_STATE_H
#define FFTA2_AUCTION_SUB_STATE_H

#include "system_data.h"
#include "menu_graphics_resource.h"

/*
 * Auction sub-screen state (ov005): one heap block of 0x994 bytes that
 * AuctionSub_Initialize allocates and zero-fills into gAuctionSub
 * (0x02138dc0, bss; AuctionSub_Initialize.c:65-66) and AuctionSub_Shutdown
 * frees (AuctionSub_Shutdown.c:84-89).
 *
 * Regions with their own clear: the seven BG resources
 * (AuctionSub_BeginBgResourceLoads.c:13-51), the sprite and OBJ palette
 * resources (AuctionSub_Initialize.c:70-77) and the 0x510-byte choice list
 * at +0x484, which ends the block (AuctionSub_CreateThreeChoiceWindow.c:24,40).
 *
 * Fields carry the file:line of a reader or writer; unk_ fields are bytes
 * no ov005 source names. The gAuctionSub extern stays in each source.
 */

#define AUCTION_SUB_STATE_SIZE 0x994
#define AUCTION_SUB_SPRITE_ENTRY_COUNT 0x30
#define AUCTION_SUB_BIDDER_COUNT_SLOTS 0x21
#define AUCTION_SUB_CHOICE_LIST_SIZE 0x510

/* A queued sub-screen sprite (10 bytes): AuctionSub_QueueSprite.c:7-13, drawn AuctionSub_DrawSpriteEntries.c:20-22. */
typedef struct AuctionSubSpriteEntry {
    s8 active;                      /* 0x00 AuctionSub_FindInactiveSpriteEntry.c:14, AuctionSub_QueueSprite.c:8 */
    u8 priority;                    /* 0x01 AuctionSub_QueueSprite.c:12 */
    s16 x;                          /* 0x02 AuctionSub_QueueSprite.c:9 */
    s16 y;                          /* 0x04 AuctionSub_QueueSprite.c:10 */
    s16 metadataIndex;              /* 0x06 8-byte sprite list index: AuctionSub_QueueSprite.c:11, AuctionSub_DrawSpriteEntries.c:22 */
    s16 groupId;                    /* 0x08 AuctionSub_QueueSprite.c:13, AuctionSub_DeactivateMatchingSprites.c:16 */
} AuctionSubSpriteEntry;
SYSTEM_DATA_ASSERT_SIZE(AuctionSubSpriteEntry, 10);

typedef struct AuctionSubState {
    u8 unk_00[8];                   /* 0x000 */
    s32 bidderCountTarget;          /* 0x008 AuctionSub_AddPresetBidders.c:10, AuctionSub_AddEligibleBiddersByChance.c:53 */
    s32 bidderCountLimit;           /* 0x00c AuctionSub_AddPresetBidders.c:11, AuctionSub_TryAddBidder.c:28 */
    u8 bidderAssignmentCounts[AUCTION_SUB_BIDDER_COUNT_SLOTS]; /* 0x010 by bidder id, 0-0x20 cleared: */
                                    /*       AuctionSub_CountSavedVariableValues.c:15-19,27; AuctionSub_TryAddAssignedBidderByChance.c:21 */
    u8 unk_31[3];                   /* 0x031 */
    void *messageWindowId;          /* 0x034 -1 = none: AuctionSub_Initialize.c:103, AuctionSub_SetWindowText.c:12 */
    u32 layoutResource;             /* 0x038 AuctionSub_Initialize.c:119, AuctionSub_HandleChargeAmountWindowMessage.c:24, */
                                    /*       freed AuctionSub_Shutdown.c:82 */
    void *chargeAmountWindow;       /* 0x03c AuctionSub_PrepareInfoWindowsAndMessage.c:31-32, AuctionSub_Shutdown.c:40-48 */
    void *itemPreviewWindow;        /* 0x040 AuctionSub_PrepareInfoWindowsAndMessage.c:35, AuctionSub_Shutdown.c:51-59 */
    void *availableBalanceWindow;   /* 0x044 AuctionSub_PrepareInfoWindowsAndMessage.c:37-38, AuctionSub_RunActionChoiceList.c:100,117 */
    MenuGraphicsPaletteResource bgPalette; /* 0x048 file 0x50: AuctionSub_BeginBgResourceLoads.c:13-22,52; */
                                    /*       paletteData AuctionSub_CopyIndexedTransferBlock.c:11 */
    MenuGraphicsPaletteResource bgPaletteAlt; /* 0x06c file 0x57: AuctionSub_BeginBgResourceLoads.c:17-24,53 */
    MenuGraphicsCharacterResource bgCharacters; /* 0x090 file 0x4f: AuctionSub_BeginBgResourceLoads.c:25-27,54; */
                                    /*       characterData + 0x6000 AuctionSub_LoadItemPreviewGraphics.c:58 */
    MenuGraphicsTilemapResource bg0Tilemap; /* 0x0b4 file 0x54, BG 0: AuctionSub_BeginBgResourceLoads.c:28-33,55, */
                                    /*       AuctionSub_RebuildDetailDisplay.c:56,209-213 */
    MenuGraphicsTilemapResource bg2Tilemap; /* 0x0dc file 0x55, BG 2 when detailMode is 0: AuctionSub_BeginBgResourceLoads.c:34-39,56, */
                                    /*       AuctionSub_RebuildDetailDisplay.c:57-58 */
    MenuGraphicsTilemapResource bg2DetailTilemap; /* 0x104 file 0x56, BG 2 otherwise: AuctionSub_BeginBgResourceLoads.c:40-45,57, */
                                    /*       AuctionSub_RebuildDetailDisplay.c:59-62 */
    MenuGraphicsTilemapResource bg0TilemapAlt; /* 0x12c file 0x53, BG 0: AuctionSub_BeginBgResourceLoads.c:46-51,58, */
                                    /*       AuctionSub_ReleaseSubBg0Tilemap.c:8 */
    s8 itemIconPaletteIndices[4];   /* 0x154 AuctionSub_LoadItemPreviewGraphics.c:42 (loop allows i < 5), */
                                    /*       AuctionSub_RebuildDetailDisplay.c:175; length = gap to the next field */
    s32 availableBalance;           /* 0x158 copy of the roster's u16 at +0x25e0: AuctionSub_Main.c:52,59,73; */
                                    /*       AuctionSub_ApplyDisplayedValueDeduction.c:13 */
    s32 detailMode;                 /* 0x15c AuctionSub_RebuildDetailDisplay's first argument: AuctionSub_Main.c:47-48, */
                                    /*       AuctionSub_RunPendingOutcomeSequence.c:62-64 */
    MenuGraphicsSpriteResource sprites; /* 0x160 file 0x52: AuctionSub_Initialize.c:69-73, AuctionSub_Shutdown.c:71; */
                                    /*       lists AuctionSub_DrawSpriteEntries.c:22 */
    MenuGraphicsPaletteResource objPalette; /* 0x188 file 0x51: AuctionSub_Initialize.c:74-78, */
                                    /*       AuctionSub_ReleasePaletteAndCharacterResources.c:13 */
    s32 spriteDrawingEnabled;       /* 0x1ac AuctionSub_EnableSpriteDrawing.c:7, AuctionSub_DrawSpriteEntries.c:14 */
    AuctionSubSpriteEntry spriteEntries[AUCTION_SUB_SPRITE_ENTRY_COUNT]; /* 0x1b0 i < 0x30: AuctionSub_ClearSpriteActiveFlags.c:11-14, */
                                    /*       AuctionSub_FindInactiveSpriteEntry.c:14-15 */
    s32 recordedTextObjectIds[16];  /* 0x390 AuctionSub_RebuildDetailDisplay.c:30, AuctionSub_DestroyRecordedTextObjects.c:14,23; */
                                    /*       length = gap to the next field */
    s32 recordedTextObjectCount;    /* 0x3d0 AuctionSub_DestroyRecordedTextObjects.c:17-18,26-27 */
    s8 detailRowMarked[5];          /* 0x3d4 i < 5: AuctionSub_Initialize.c:126-133, AuctionSub_RebuildDetailDisplay.c:181 */
    s8 detailRowHighlighted[5];     /* 0x3d9 AuctionSub_RunPendingOutcomeSequence.c:83,113, AuctionSub_UpdateDetailRowHighlight.c:37 */
    u8 unk_3de[2];                  /* 0x3de */
    s32 barTexture;                 /* 0x3e0 AuctionSub_Initialize.c:98 */
    u8 unk_3e4[4];                  /* 0x3e4 */
    s32 assignmentGroupIndex;       /* 0x3e8 AuctionSub_Initialize.c:104, AuctionSub_SelectInfoMessageId.c:21 */
    u8 unk_3ec[2];                  /* 0x3ec */
    s8 counterWindowState;          /* 0x3ee AuctionSub_RunCounterAndFlagLists.c:30,42, AuctionSub_HandleCounterListMessage.c:71 */
    s8 selectedActionChoice;        /* 0x3ef -1 = none: AuctionSub_RunActionChoiceList.c:31-38, */
                                    /*       AuctionSub_HandleActionChoiceListMessage.c:123-129 */
    u8 unk_3f0[3];                  /* 0x3f0 */
    s8 flagListExitRequested;       /* 0x3f3 AuctionSub_RunCounterAndFlagLists.c:61, AuctionSub_HandleFlagChoiceListMessage.c:73,84 */
    s32 counterLabelVisible;        /* 0x3f4 AuctionSub_RunCounterAndFlagLists.c:31,57,73, AuctionSub_DrawCounterRow.c:29 */
    u8 unk_3f8[4];                  /* 0x3f8 */
    u32 itemPreviewTexture;         /* 0x3fc AuctionSub_LoadItemPreviewGraphics.c:54, AuctionSub_HandleItemPreviewMessage.c:45 */
    u8 itemIconPixels[0x80];        /* 0x400 one 16x16 icon: AuctionSub_LoadItemPreviewGraphics.c:51, */
                                    /*       AuctionSub_HandleItemPreviewMessage.c:46 (0x80 bytes) */
    s32 itemIconPaletteIndex;       /* 0x480 AuctionSub_LoadItemPreviewGraphics.c:55, AuctionSub_HandleItemPreviewMessage.c:47 */
    u8 choiceListData[AUCTION_SUB_CHOICE_LIST_SIZE]; /* 0x484 cleared AuctionSub_CreateThreeChoiceWindow.c:24,40 */
} AuctionSubState;
SYSTEM_DATA_ASSERT_SIZE(AuctionSubState, AUCTION_SUB_STATE_SIZE);

#endif

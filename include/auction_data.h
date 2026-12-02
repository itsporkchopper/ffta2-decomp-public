#ifndef FFTA2_AUCTION_DATA_H
#define FFTA2_AUCTION_DATA_H

#include "system_data.h"

/*
 * Auction records (tables 27-34). Field evidence:
 * docs/formats/system-data.md.
 */

/* Table 27: 32 x 28 bytes. */
typedef struct AuctionGroupRecord {
    u8 unk_00[2];          /* 0x00 */
    u8 typeBytes[4];       /* 0x02 AuctionSub_ComputeTypeByteTotals sums 0x05, 0x04, 0x03, 0x02 */
    u8 assignedBidderId;   /* 0x06 Auction_InitializeAssignedBiddersFromTable */
    u8 unk_07[3];          /* 0x07 */
    u8 detailValues[8];    /* 0x0a AuctionSub_AddDetailValueSprites */
    u8 unk_12[10];         /* 0x12 */
} AuctionGroupRecord;
SYSTEM_DATA_ASSERT_SIZE(AuctionGroupRecord, 28);

/* Table 28: 32 x 48 bytes. */
typedef struct AuctionBidderData {
    u16 minEventState;     /* 0x00 0 = any; else EventScript_GetSavedEventState() >= x */
    u16 requiredFlagOffset; /* 0x02 0 = none; else save flag x + 0x2e0 */
    u8 requiredAreaId;     /* 0x04 0 = none; else WorldMap_IsAreaEntryEnabled(x) */
    u8 chanceByKind[5];    /* 0x05 percent for kinds 2, 5, 9, 10, 0x11 */
    u8 unk_0a[3];          /* 0x0a */
    u8 slotWeights[20];    /* 0x0d */
    u8 unk_21[9];          /* 0x21 */
    u16 exclusionSaveFlagId; /* 0x2a */
    u8 unk_2c[4];          /* 0x2c */
} AuctionBidderData;
SYSTEM_DATA_ASSERT_SIZE(AuctionBidderData, 48);

/* Tables 29 and 30: 4-byte rows (10 and 32 records). */
typedef struct AuctionByteRow {
    u8 values[4];          /* 0x00 */
} AuctionByteRow;
SYSTEM_DATA_ASSERT_SIZE(AuctionByteRow, 4);

/* Table 31: 6 x 4 bytes. Callers skip record 0. */
typedef struct AuctionActionChoiceData {
    u8 unk_00;             /* 0x00 */
    u8 bidderSlot;         /* 0x01 compared with the first bidder slot value */
    u16 threshold;         /* 0x02 compared with gAuctionSub + 0x158 */
} AuctionActionChoiceData;
SYSTEM_DATA_ASSERT_SIZE(AuctionActionChoiceData, 4);

/* Table 32: 8 x 16 bytes. */
typedef struct AuctionAssignmentGroupData {
    u8 areaId;             /* 0x00 */
    u8 requiredAreaId;     /* 0x01 WorldMap_IsAreaEntryEnabled(x) */
    u16 minEventState;     /* 0x02 */
    u16 chargeAmount;      /* 0x04 */
    u8 bidderCountTarget;  /* 0x06 */
    u8 bidderCountLimit;   /* 0x07 */
    u8 linkedAreaIds[5];   /* 0x08 */
    u8 firstRelatedAreaId; /* 0x0d */
    u8 secondRelatedAreaId; /* 0x0e */
    u8 unk_0f;             /* 0x0f */
} AuctionAssignmentGroupData;
SYSTEM_DATA_ASSERT_SIZE(AuctionAssignmentGroupData, 16);

/* AuctionRewardTable.entries[]. */
typedef struct AuctionRewardEntry {
    u16 itemId;            /* 0x00 */
    u16 requiredSaveFlagId; /* 0x02 0 = always offered */
} AuctionRewardEntry;

/* Tables 33 (21 records) and 34 (8 records): 32 bytes. */
typedef struct AuctionRewardTable {
    AuctionRewardEntry entries[8]; /* 0x00 */
} AuctionRewardTable;
SYSTEM_DATA_ASSERT_SIZE(AuctionRewardTable, 32);

AuctionGroupRecord *Auction_GetGroupRecord(s32 idx);
AuctionBidderData *Auction_GetBidderData(s32 idx);
AuctionByteRow *Auction_GetProgressCounterData(s32 idx);
AuctionByteRow *Auction_GetAssignmentCountWeights(s32 idx);
AuctionActionChoiceData *Auction_GetActionChoiceData(s32 idx);
AuctionAssignmentGroupData *Auction_GetAssignmentGroupData(s32 idx);
AuctionRewardTable *Auction_GetAreaRewardData(s32 idx);
AuctionRewardTable *Auction_GetRewardData(s32 idx);

#endif

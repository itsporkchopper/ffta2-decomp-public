#ifndef FFTA2_ENTRY_DATA_H
#define FFTA2_ENTRY_DATA_H

#include "system_data.h"

/*
 * Menu entry records (tables 10, 11, 13-15, 35). Names follow the
 * menu code that reads the tables. Field evidence: docs/formats/system-data.md.
 */

/* Table 10: 512 x 8 bytes. */
typedef struct EntryResourceRecord {
    u16 resourceId;        /* 0x00 */
    u16 unk_02;            /* 0x02 */
    u16 unk_04;      /* 0x04 */
    u16 unk_06;        /* 0x06 */
} EntryResourceRecord;
SYSTEM_DATA_ASSERT_SIZE(EntryResourceRecord, 8);

/* MenuEntryDefinition.saveOperations[]: packed into 12/10/2/8-bit fields by
 * MenuWidget_PackEntryGroupSaveOperations and SaveData_PackSceneEntryParameters. */
typedef struct MenuEntrySaveOperation {
    u16 a;                 /* 0x00 */
    u16 b;                 /* 0x02 */
    u8 c;                  /* 0x04 */
    u8 d;                  /* 0x05 */
} MenuEntrySaveOperation;

/* Table 11: 512 x 100 bytes. */
typedef struct MenuEntryDefinition {
    u8 entryKind;               /* 0x00 */
    u8 groupId;            /* 0x01 */
    u8 unk_02;               /* 0x02 x * scale / 100 */
    struct {               /* 0x03 */
        u8 shownOnGrid : 1;
        u8 bit1 : 1;
        u8 bit2 : 1;
        u8 bit3 : 1;
        u8 bit4 : 1;
        u8 bit5 : 1;
        u8 bit6 : 1;
        u8 bit7 : 1;
    } gridFlags;
    u16 requiredEventState; /* 0x04 0 = none */
    u16 requiredSaveFlagId; /* 0x06 0 = none */
    u16 requiredByteVariableId; /* 0x08 0 = none */
    u8 requiredByteVariableMin; /* 0x0a */
    u8 month;              /* 0x0b calendar month, 0 = any */
    u8 day;                /* 0x0c calendar day, 0 = any */
    u8 countdownStart;     /* 0x0d copied to the saved record counter */
    u16 requiredAbilityId; /* 0x0e 0 = none */
    u8 durationDays;       /* 0x10 */
    u8 unk_11;             /* 0x11 */
    u8 unk_12;             /* 0x12 */
    u8 requiredAmountUnits;                /* 0x13 gil fee / 100 (/ 10 for type 4) */
    u16 requiredItemId0;   /* 0x14 */
    u8 requiredItemCount0; /* 0x16 */
    u8 unk_17;             /* 0x17 */
    u16 requiredItemId1;   /* 0x18 */
    u8 requiredItemCount1; /* 0x1a */
    u8 unk_1b;             /* 0x1b */
    u8 evaluationThresholds[4]; /* 0x1c */
    u8 mappedByteValue;    /* 0x20 byte variable 0xe4 + mapped id */
    u8 locationNodeId;     /* 0x21 world map node; table 8 ranges */
    u16 unk_22;     /* 0x22 */
    u8 unk_24[5];          /* 0x24 */
    u8 indicatorCount;     /* 0x29 */
    u8 dispatchAllowed;    /* 0x2a */
    u8 resultMessageOffset; /* 0x2b */
    u8 messageImageId;     /* 0x2c */
    u8 detailMessageOffset; /* 0x2d message 0x428b + x */
    u8 unk_2e;             /* 0x2e */
    u8 evaluationGroupIds[4]; /* 0x2f 0-1 primary, 2-3 secondary match */
    u8 unk_33;             /* 0x33 */
    MenuEntrySaveOperation saveOperations[4]; /* 0x34 */
    u16 unk_4c;         /* 0x4c */
    u8 unk_4e;           /* 0x4e */
    u8 unk_4f;           /* 0x4f */
    u16 unk_50[4];  /* 0x50 */
    u16 resultSaveFlagId;  /* 0x58 0 = none */
    u8 unk_5a[4];          /* 0x5a */
    u8 baseGrowthGain;     /* 0x5e */
    u8 unk_5f;             /* 0x5f */
    u16 gridOrder;         /* 0x60 */
    u8 unk_62;             /* 0x62 */
    u8 initialDayCountdown; /* 0x63 */
} MenuEntryDefinition;
SYSTEM_DATA_ASSERT_SIZE(MenuEntryDefinition, 100);

/* Table 13: 128 x 12 bytes. */
typedef struct MenuTextContentRecord {
    u16 unk_00;            /* 0x00 */
    u16 setByteVariableId; /* 0x02 0 = none */
    u8 setByteVariableValue; /* 0x04 */
    u8 unk_05;             /* 0x05 */
    u16 requiredEventState; /* 0x06 0 = none */
    u16 requiredByteVariableId; /* 0x08 0 = none */
    u8 requiredByteVariableMin; /* 0x0a */
    u8 category;           /* 0x0b sort key */
} MenuTextContentRecord;
SYSTEM_DATA_ASSERT_SIZE(MenuTextContentRecord, 12);

/* Table 14: 128 x 16 bytes. */
typedef struct MenuMessageImageRecord {
    u16 requiredSaveFlagId; /* 0x00 0 = none */
    u16 unk_02;            /* 0x02 */
    u8 category;           /* 0x04 sort key; 4 = filtered kind */
    struct {               /* 0x05 */
        u8 choice0 : 1;
        u8 choice1 : 1;
        u8 choice2 : 1;
        u8 choice3 : 1;
        u8 choice4 : 1;
        u8 choice5 : 1;
        u8 keepsDoneState : 1;
        u8 unk_7 : 1;
    } flags;
    u16 requiredEventState; /* 0x06 0 = none */
    u16 requiredByteVariableId; /* 0x08 0 = none */
    u8 requiredByteVariableMin; /* 0x0a */
    u8 month;              /* 0x0b 0 = any */
    u8 day;                /* 0x0c 0 = any */
    u8 unk_0d[3];          /* 0x0d */
} MenuMessageImageRecord;
SYSTEM_DATA_ASSERT_SIZE(MenuMessageImageRecord, 16);

/* Table 15: 512 x 4 bytes. */
typedef struct EntryGridCellRecord {
    u8 column;             /* 0x00 0xff = not placed */
    u8 row;                /* 0x01 0xff = not placed */
    struct {               /* 0x02 one bit per neighbour direction */
        u8 n0 : 1;
        u8 n1 : 1;
        u8 n2 : 1;
        u8 n3 : 1;
        u8 n4 : 1;
        u8 n5 : 1;
        u8 n6 : 1;
        u8 n7 : 1;
    } neighbors;
    u8 unk_03;             /* 0x03 */
} EntryGridCellRecord;
SYSTEM_DATA_ASSERT_SIZE(EntryGridCellRecord, 4);

/* Table 35: 65 x 4 bytes. */
typedef struct MessageIndexRecord {
    u16 selectionRestriction; /* 0x00 nonzero = restricted */
    u16 requiredSaveFlagId; /* 0x02 0 = none */
} MessageIndexRecord;
SYSTEM_DATA_ASSERT_SIZE(MessageIndexRecord, 4);

EntryResourceRecord *SystemData_GetEntryResourceRecord(s32 idx);
MenuEntryDefinition *SystemData_GetMenuEntryDefinition(s32 idx);
MenuTextContentRecord *SystemData_GetMenuTextContentRecord(s32 idx);
MenuMessageImageRecord *SystemData_GetMenuMessageImageRecord(s32 idx);
EntryGridCellRecord *SystemData_GetEntryGridCellRecord(s32 idx);
MessageIndexRecord *SystemData_GetMessageIndexRecord(s32 idx);

#endif

#ifndef FFTA2_ABILITY_DATA_H
#define FFTA2_ABILITY_DATA_H

#include "system_data.h"

/*
 * Ability records. Ability ids share one space: 0-821 active (tables 4
 * and 5), 822-850 reaction (table 6), 851-890 passive (table 7).
 * Field evidence: docs/formats/system-data.md.
 */

/* AbilityDataRecord.unk_02, ItemDataRecord.unk_04. */
enum ElementKind {
    ELEMENT_00 = 0,
    ELEMENT_01 = 1,
    ELEMENT_02 = 2,
    ELEMENT_03 = 3,
    ELEMENT_04 = 4,
    ELEMENT_05 = 5,
    ELEMENT_06 = 6,
    ELEMENT_07 = 7,
    ELEMENT_08 = 8
};

/* AbilityDataRecord.areaKind. */
enum AbilityAreaKind {
    ABILITY_AREA_00 = 0x00,
    ABILITY_AREA_01 = 0x01,
    ABILITY_AREA_02 = 0x02,
    ABILITY_AREA_03 = 0x03,
    ABILITY_AREA_04 = 0x04,
    ABILITY_AREA_05 = 0x05,
    ABILITY_AREA_06 = 0x06,
    ABILITY_AREA_07 = 0x07,
    ABILITY_AREA_08 = 0x08,
    ABILITY_AREA_09 = 0x09,
    ABILITY_AREA_0A = 0x0a,
    ABILITY_AREA_0B = 0x0b,
    ABILITY_AREA_0C = 0x0c,
    ABILITY_AREA_0D = 0x0d,
    ABILITY_AREA_0E = 0x0e,
    ABILITY_AREA_0F = 0x0f,
    ABILITY_AREA_10 = 0x10,
    ABILITY_AREA_11 = 0x11,
    ABILITY_AREA_12 = 0x12,
    ABILITY_AREA_13 = 0x13
};

/* AbilityDataRecord.unk_0f. */
enum AbilityMenuKind {
    ABILITY_MENU_00 = 0x0,
    ABILITY_MENU_01 = 0x1,
    ABILITY_MENU_02 = 0x2,
    ABILITY_MENU_03 = 0x3,
    ABILITY_MENU_04 = 0x4,
    ABILITY_MENU_05 = 0x5,
    ABILITY_MENU_06 = 0x6,
    ABILITY_MENU_07 = 0x7,
    ABILITY_MENU_08 = 0x8,
    ABILITY_MENU_09 = 0x9,
    ABILITY_MENU_0A = 0xa
};

/* AbilityDataRecord.effects[]. */
/* Each byte indexes a function table in Battle_CalculateAbilityEffectResults. */
typedef struct AbilityEffectEntry {
    u8 eligibility;        /* 0x00 target eligibility */
    u8 operation;          /* 0x01 */
    u8 hitChance;          /* 0x02 */
    u8 effectValue;        /* 0x03 */
} AbilityEffectEntry;

/* AbilityDataRecord.learning[]. */
typedef struct AbilityLearnSlot {
    u8 unk_00;               /* 0x00 */
    u8 unk_01;            /* 0x01 */
} AbilityLearnSlot;

/* Table 4: 822 x 52 bytes, active ability ids 0-821. */
typedef struct AbilityDataRecord {
    u16 helpMessageId;     /* 0x00 */
    u8 unk_02;            /* 0x02 enum ElementKind */
    u8 baseCost;           /* 0x03 MP cost */
    u8 unk_04;             /* 0x04 */
    u8 unk_05;             /* 0x05 */
    u16 unk_06;             /* 0x06 */
    u16 equipmentRequirement; /* 0x08 */
    u8 conditionCode;      /* 0x0a */
    u8 areaKind;           /* 0x0b enum AbilityAreaKind */
    u8 rangeTiles;         /* 0x0c */
    u8 unk_0d;             /* 0x0d */
    u8 unk_0e;   /* 0x0e */
    u8 unk_0f;        /* 0x0f enum AbilityMenuKind */
    AbilityEffectEntry effects[4]; /* 0x10 */
    union {                /* 0x20 */
        u32 word;
        struct {
            u32 flag00 : 1;      /* bit 0 */
            u32 flag01 : 1;            /* bit 1 */
            u32 flag02 : 1;       /* bit 2 */
            u32 flag03 : 1;             /* bit 3 */
            u32 flag04 : 1;  /* bit 4 */
            u32 flag05 : 1;            /* bit 5 */
            u32 flag06 : 1;      /* bit 6 */
            u32 flag07 : 1;            /* bit 7 */
            u32 flag08 : 1; /* bit 8 */
            u32 flag09 : 1;         /* bit 9 */
            u32 flag10 : 1;             /* bit 10 */
            u32 appliesTemporaryPositionOverrides : 1; /* bit 11 Battle_ApplyTemporaryUnitPositionOverrides */
            u32 flag12 : 1;      /* bit 12 */
            u32 flag13 : 1;             /* bit 13 */
            u32 flag14 : 1;      /* bit 14 */
            u32 flag15 : 1;  /* bit 15 */
            u32 flag16 : 1;          /* bit 16 */
            u32 flag17 : 1;             /* bit 17 */
            u32 flag18 : 1;            /* bit 18 */
            u32 flag19 : 1;     /* bit 19 */
            u32 flag20 : 1;           /* bit 20 */
            u32 flag21 : 1; /* bit 21 */
            u32 flag22 : 1;                 /* bit 22 */
            u32 unk_23 : 1;                 /* bit 23 */
            u32 unk_24 : 1;                 /* bit 24 Ability_PassesAiFilterModeOne */
            u32 unk_25 : 1;                 /* bit 25 Ability_PassesAiFilterModeThree */
            u32 unk_26 : 1;                 /* bit 26 Ability_PassesAiFilterModeFour */
            u32 unk_27 : 1;                 /* bit 27 Ability_UsesNegatedTargetValueForAiSelfEvaluation */
            u32 unk_28 : 1;                 /* bit 28 */
            u32 unk_29 : 1;                 /* bit 29 */
            u32 unk_30 : 1;                 /* bit 30 */
            u32 unk_31 : 1;                 /* bit 31 */
        } bits;
    } flags;
    AbilityLearnSlot learning[6]; /* 0x24 */
    u8 unk_30;             /* 0x30 */
    u8 unk_31;             /* 0x31 */
    u16 unk_32;  /* 0x32 */
} AbilityDataRecord;
SYSTEM_DATA_ASSERT_SIZE(AbilityDataRecord, 52);

/* Table 5: 822 x 24 bytes, active ability ids 0-821. */
typedef struct AbilityVisualEntry {
    u16 magicResourceId;   /* 0x00 0 = none */
    u8 magicResourceVariant; /* 0x02 */
    u8 effectStartCue;     /* 0x03 animation event id, 0xff = none */
    u16 weaponAnimationOperation; /* 0x04 0xffff, 0xfffd special */
    u8 primaryStageCue;    /* 0x06 animation event id; 0xfe, 0xff special */
    u8 primaryStageDelay;  /* 0x07 frames */
    u8 secondaryPauseCue;  /* 0x08 */
    u8 secondaryPauseDelay; /* 0x09 */
    u8 tertiaryPauseCue;   /* 0x0a */
    u8 tertiaryPauseDelay; /* 0x0b */
    u16 resultAnimationId; /* 0x0c */
    u16 reactionAnimationId; /* 0x0e */
    u8 unk_10[4];          /* 0x10 */
    u16 scriptId;          /* 0x14 battle script resource id */
    u8 unk_16_0 : 1;       /* 0x16 bit 0 */
    u8 unk_16_1 : 1;       /* 0x16 bit 1 */
    u8 unk_16_2 : 1;       /* 0x16 bit 2 */
    u8 unk_16_3 : 1;       /* 0x16 bit 3: actor instance request flag 1 */
    u8 hasItemEffect : 1;  /* 0x16 bit 4 */
    u8 suppressesItemEffectCue : 1; /* 0x16 bit 5 */
    u8 unk_16_6 : 1;       /* 0x16 bit 6: actor instance request flag 8 */
    u8 unk_16_7 : 1;       /* 0x16 bit 7 */
    u8 unk_17;             /* 0x17 */
} AbilityVisualEntry;
SYSTEM_DATA_ASSERT_SIZE(AbilityVisualEntry, 24);

/* Tables 6 (reaction ids 822-850) and 7 (passive ids 851-890): 4 bytes. */
typedef struct SPAbilityEntry {
    u8 learnLimit;              /* 0x00 learning limit (Unit_ResolveAbilityProgressIndex) */
    u8 progressIndex;      /* 0x01 */
    u16 unk_02;            /* 0x02 */
} SPAbilityEntry;
SYSTEM_DATA_ASSERT_SIZE(SPAbilityEntry, 4);

/* Table 2: 96 x 12 bytes. */
typedef struct AbilityGroupData {
    u16 firstEntryIndex;   /* 0x00 index into table 3 */
    u16 lastEntryIndex;    /* 0x02 */
    u8 groupMaskBytes[6];       /* 0x04 with 0x0a-0x0b copied as a 64-bit unit group mask */
    u8 sortOrder;          /* 0x0a row sort key */
    u8 unk_0b;             /* 0x0b */
} AbilityGroupData;
SYSTEM_DATA_ASSERT_SIZE(AbilityGroupData, 12);

/* Table 3: 722 x 12 bytes. */
typedef struct AbilityEntryData {
    u16 abilityId;         /* 0x00 */
    u16 castAnimationId;   /* 0x02 */
    u8 unk_04[5];          /* 0x04 */
    u8 learnLimit;              /* 0x09 learning limit (Unit_ResolveAbilityProgressIndex) */
    u8 unk_0a;             /* 0x0a */
    u8 unk_0b;             /* 0x0b */
} AbilityEntryData;
SYSTEM_DATA_ASSERT_SIZE(AbilityEntryData, 12);

/* Table 20: 209 x 20 bytes of bit arrays.
 * Records 0-179 by index, 180-208 by reaction ability id - 642. */
typedef struct SystemDataBitRecord {
    u8 bits[20];           /* 0x00 */
} SystemDataBitRecord;
SYSTEM_DATA_ASSERT_SIZE(SystemDataBitRecord, 20);

AbilityDataRecord *AbilityData_GetRecord(s32 abilityId);
AbilityVisualEntry *SystemData_GetAbilityVisualEntry(s32 abilityId);
SPAbilityEntry *SystemData_GetRAbilityEntry(s32 abilityId);
SPAbilityEntry *SystemData_GetPAbilityEntry(s32 abilityId);
AbilityGroupData *AbilityGroup_GetData(s32 idx);
AbilityEntryData *AbilityEntry_GetData(s32 idx);
SystemDataBitRecord *SystemData_GetClampedTable20Record(s32 idx);
SystemDataBitRecord *SystemData_GetIndexedTwoBitRecord(s32 idx);
SystemDataBitRecord *SystemData_GetReactionAbilityFlagConstraints(s32 abilityId);

#endif

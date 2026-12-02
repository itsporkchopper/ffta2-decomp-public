#ifndef FFTA2_UNIT_DATA_H
#define FFTA2_UNIT_DATA_H

#include "system_data.h"

/*
 * Unit records (tables 0, 1, 19, 21, 36, 37, 44). UnitData_GetProperty
 * reads most of tables 0 and 1 by property id. Field evidence:
 * docs/formats/system-data.md.
 */

/* Table 0: 114 x 28 bytes. */
typedef struct UnitTemplateData {
    u8 unk_00;       /* 0x00 property 0xb5 */
    u8 unk_01;             /* 0x01 property 0x59 */
    u16 unk_02;        /* 0x02 property 0x4f, 0x51 */
    u16 unk_04;   /* 0x04 property 0x50, 0x52 */
    u16 unk_06;          /* 0x06 property 0x53 */
    u16 unk_08;       /* 0x08 property 0x54 */
    u16 unk_0a;     /* 0x0a property 0x55 */
    u16 unk_0c;  /* 0x0c property 0x56 */
    u8 unk_0e;            /* 0x0e property 0x57 */
    u8 unk_0f;       /* 0x0f property 0x58 */
    u16 nameMessageId;     /* 0x10 */
    u8 unitType;           /* 0x12 table 1 index */
    u8 unk_13;              /* 0x13 property 0x7d */
    u16 labelMessageIdOverride; /* 0x14 */
    u16 helpContentKeyOverride; /* 0x16 */
    u8 unk_18;        /* 0x18 property 0xb3 */
    u8 unk_19;   /* 0x19 property 0xb4 */
    u8 unk_1a;             /* 0x1a */
    u8 unk_1b;             /* 0x1b */
} UnitTemplateData;
SYSTEM_DATA_ASSERT_SIZE(UnitTemplateData, 28);

/* Table 1: 163 x 72 bytes. Bytes 0x0c-0x41 are
 * properties 0x57-0x8e and 0xb3-0xb5 of UnitData_GetProperty. */
typedef struct UnitTypeData {
    u16 unk_00;        /* 0x00 */
    u16 unk_02;   /* 0x02 */
    u16 unk_04;          /* 0x04 */
    u16 unk_06;       /* 0x06 */
    u16 unk_08;     /* 0x08 */
    u16 unk_0a;  /* 0x0a */
    u8 unk_0c;            /* 0x0c */
    u8 unk_0d;       /* 0x0d */
    u8 unk_0e;               /* 0x0e */
    u8 unk_0f;           /* 0x0f */
    u8 unk_10;      /* 0x10 */
    u8 unk_11;               /* 0x11 */
    u8 unk_12;               /* 0x12 */
    u8 unk_13;             /* 0x13 */
    u8 unk_14;           /* 0x14 */
    u8 unk_15;             /* 0x15 */
    u8 unk_16;           /* 0x16 */
    u8 unk_17;          /* 0x17 */
    u8 unk_18;        /* 0x18 */
    u8 unk_19;         /* 0x19 */
    u8 unk_1a;       /* 0x1a */
    u8 unk_1b;        /* 0x1b */
    u8 unk_1c;      /* 0x1c */
    u8 unk_1d;         /* 0x1d */
    u8 unk_1e;       /* 0x1e */
    u8 unk_1f;     /* 0x1f */
    u8 unk_20;   /* 0x20 */
    u8 elementResistance[8]; /* 0x21 */
    u8 unk_29;            /* 0x29 */
    u8 unk_2a;             /* 0x2a */
    u8 unk_2b;             /* 0x2b */
    u8 unk_2c;             /* 0x2c */
    u8 unk_2d;         /* 0x2d */
    u8 abilityGroupId;     /* 0x2e table 2 index */
    u8 unk_2f;             /* 0x2f */
    u8 unk_30;       /* 0x30 */
    u8 unk_31;             /* 0x31 */
    u8 unk_32;             /* 0x32 */
    u8 unk_33;             /* 0x33 */
    u8 unk_34;             /* 0x34 */
    s8 unk_35[6];          /* 0x35 read signed */
    u8 unk_3b;             /* 0x3b */
    u8 unk_3c;             /* 0x3c */
    u8 unk_3d;             /* 0x3d */
    u8 unk_3e;             /* 0x3e */
    u8 unk_3f;        /* 0x3f */
    u8 unk_40;   /* 0x40 */
    u8 requirementIndex;   /* 0x41 property 0x87: table 19 index */
    u8 typeFlags;      /* 0x42 bit flags */
    u8 equipMask[5];      /* 0x43 bit flags */
} UnitTypeData;
SYSTEM_DATA_ASSERT_SIZE(UnitTypeData, 72);

/* Table 19: 66 x 12 bytes. */
typedef struct UnitTypeRequirementRecord {
    u16 prerequisiteSaveFlagIndex; /* 0x00 */
    u8 sortOrder;          /* 0x02 */
    u8 unitType;           /* 0x03 table 1 index */
    u8 firstAllowedTemplateId;  /* 0x04 table 0 index */
    u8 secondAllowedTemplateId; /* 0x05 table 0 index */
    u8 firstAbilityGroupId;     /* 0x06 table 2 index */
    u8 firstGroupCountThreshold; /* 0x07 */
    u8 secondAbilityGroupId;    /* 0x08 */
    u8 secondGroupCountThreshold; /* 0x09 */
    u8 unk_0a;     /* 0x0a */
    u8 unk_0b; /* 0x0b */
} UnitTypeRequirementRecord;
SYSTEM_DATA_ASSERT_SIZE(UnitTypeRequirementRecord, 12);

/* Table 21: 73 x 8 bytes, one per unit flag bit. */
typedef struct UnitFlagRecord {
    u8 unk_00;             /* 0x00 */
    u8 paletteEffectMode;  /* 0x01 */
    u16 spriteResourceOverride; /* 0x02 */
    u16 animationId;       /* 0x04 < 0xff: flag-driven animation */
    u8 renderMode;         /* 0x06 low 7 bits; bit 7 is a separate flag */
    u8 counterIndex;       /* 0x07 0xff = none */
} UnitFlagRecord;
SYSTEM_DATA_ASSERT_SIZE(UnitFlagRecord, 8);

/* Table 36: 58 x 4 bytes. */
typedef struct JobLabelUnitTypes {
    u8 unitTypes[4];       /* 0x00 table 1 indexes */
} JobLabelUnitTypes;
SYSTEM_DATA_ASSERT_SIZE(JobLabelUnitTypes, 4);

/* Table 37: 195 x 4 bytes. */
typedef struct UnitEvaluationComparisonRow {
    u8 values[4];          /* 0x00 */
} UnitEvaluationComparisonRow;
SYSTEM_DATA_ASSERT_SIZE(UnitEvaluationComparisonRow, 4);

/* Table 44: 27 x 16 bytes. */
typedef struct CharaMakeChoiceResultData {
    u8 key;                /* 0x00 choice digits a*100 + b*10 + c */
    u8 counterTwoDelta;    /* 0x01 */
    u8 counterThreeDelta;  /* 0x02 */
    u8 counterZeroDelta;   /* 0x03 */
    u8 counterOneDelta;    /* 0x04 */
    u8 unk_05;             /* 0x05 */
    u16 saveFlagIds[5];    /* 0x06 */
} CharaMakeChoiceResultData;
SYSTEM_DATA_ASSERT_SIZE(CharaMakeChoiceResultData, 16);

UnitTemplateData *UnitTemplate_GetData(s32 idx);
UnitTypeData *UnitType_GetData(s32 idx);
UnitTypeRequirementRecord *SystemData_GetUnitTypeRequirementRecord(s32 idx);
UnitFlagRecord *SystemData_GetUnitFlagRecord(s32 idx);
JobLabelUnitTypes *JobLabel_GetUnitTypes(s32 idx);
UnitEvaluationComparisonRow *SystemData_GetUnitEvaluationComparisonRow(s32 idx);
CharaMakeChoiceResultData *CharaMake_GetChoiceResultData(s32 idx);

#endif

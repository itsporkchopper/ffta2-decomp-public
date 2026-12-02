#ifndef FFTA2_BATTLE_SLOT_H
#define FFTA2_BATTLE_SLOT_H

#include "system_data.h"

/*
 * The battle slot: per-battle state of a unit. BattleSlot_GetArray holds
 * 18 of them (src/main/BattleSlot_FindFreeRecord.c), BattleSlot_ClearRecord
 * clears one (0x48 bytes), and a unit's slot is Unit.battleSlot (property
 * 0x01). BattleSlot_GetProperty (property ids 0x2c-0x4a) reads it.
 * "property N" below is the
 * BattleSlot_GetProperty id that returns the field.
 *
 * Getter prototypes stay in each source: their parameter and return types
 * differ from file to file and are part of the matched code.
 */

#define BATTLE_SLOT_SIZE 0x48
#define BATTLE_SLOT_COUNT 18

struct Unit;

typedef struct BattleSlot {
    struct Unit *unit;              /* 0x00 property 0x4a; 0 = free slot */
    u16 unk_04;                     /* 0x04 property 0x2c: current HP or a save flag id */
    u16 unk_06;                     /* 0x06 property 0x2d */
    u8 tileX;                       /* 0x08 property 0x2e */
    u8 tileY;                       /* 0x09 property 0x2f */
    u8 facingDirection;             /* 0x0a property 0x30 */
    u8 turnStartCount;              /* 0x0b property 0x31 */
    u8 slotPercent;                 /* 0x0c property 0x35 */
    u8 replacementChance;           /* 0x0d property 0x36 */
    u8 replacementStockRecordId;    /* 0x0e property 0x37 */
    u8 derivedMovementCostLimit;    /* 0x0f property 0x34: derived move */
    s16 derivedReadinessIncrement;  /* 0x10 property 0x33: derived speed */
    s16 readiness;                  /* 0x12 property 0x32 */
    u32 flags;                      /* 0x14 property 0x38; bits 16+ hold Unit_EncodeStorageReference */
                                    /* bit (ability - 0x289) for abilities 0x289-0x295; 0x8000 equipment recovery used */
    u16 aiProgramIndex;             /* 0x18 property 0x39 */
    u8 visibilityFlags;             /* 0x1a property 0x3a */
    u8 unk_1b;                      /* 0x1b */
    u8 entryGrowthBonusBase;        /* 0x1c property 0x3b */
    u8 eventTemplateIndexPlusOne;   /* 0x1d property 0x3f: 0 = none */
    u8 summaryRow4Flag;             /* 0x1e property 0x3c */
    u8 summaryItemRowsFlag;         /* 0x1f property 0x3d: rows 0-3 */
    u8 summaryRow5Flag;             /* 0x20 property 0x3e */
    u8 firstRelationPartner;        /* 0x21 property 0x42: 1-based slot number */
    u8 secondRelationPartner;       /* 0x22 property 0x43: 1-based slot number */
    u8 reciprocalFlagRelationPartner; /* 0x23 property 0x44: 1-based slot number */
    u8 statusCounters[0x18];        /* 0x24 address property 0x40: UnitFlagRecord.counterIndex; */
                                    /* length = gap to the next field, not a proven bound */
    u8 recordedOutcomeBytes[8];     /* 0x3c address property 0x41: Unit_GetRecordedBattleOutcomeByte; */
                                    /* length = gap to the next field, not a proven bound; */
                                    /* [1], [2] AI program override arguments, [3] Unit_Record* flag bits */
    u8 derivedMovementMode;             /* 0x44 property 0x48; address 0x45 = movement profile */
    u8 derivedProperty49;        /* 0x45 property 0x49 */
    s8 derivedStepHeightLimit;      /* 0x46 property 0x46: derived jump */
    s8 derivedStepHeightLimitPlusOne; /* 0x47 property 0x47 */
} BattleSlot;
SYSTEM_DATA_ASSERT_SIZE(BattleSlot, BATTLE_SLOT_SIZE);

#endif

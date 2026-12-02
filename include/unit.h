#ifndef FFTA2_UNIT_H
#define FFTA2_UNIT_H

#include "system_data.h"

/*
 * The unit record. Unit_GetProperty (property ids 0x00-0x29) reads it.
 * "property N" below is the Unit_GetProperty id that returns the field.
 *
 * Pools of full records (stride 0x11c, src/main/Unit_EncodeStorageReference.c):
 * UnitRoster_GetArray (24 records), Unit_GetAuxiliaryFullRecordPool (12).
 * Unit_GetCompactRecordPool holds 6 compact records of 0x14 bytes: only the
 * fields before mvpValue exist there, flags has UNIT_FLAG_COMPACT_RECORD set
 * (src/main/Unit_InitRecord.c clears 0x14 bytes for it) and Unit_GetProperty
 * returns 0 for ids above 0x0d. Walk that pool in bytes, not as Unit[].
 *
 * Getter prototypes stay in each source: their parameter and return types
 * differ from file to file and are part of the matched code.
 */

#define UNIT_RECORD_SIZE 0x11c
#define UNIT_COMPACT_RECORD_SIZE 0x14
#define UNIT_ROSTER_COUNT 24
#define UNIT_AUXILIARY_POOL_COUNT 12
#define UNIT_COMPACT_POOL_COUNT 6

/* flags (property 0x08) bits whose effect the code proves. */
#define UNIT_FLAG_ENEMY_SIDE 0x01 /* enemy sprite, foe test */
#define UNIT_FLAG_GUEST 0x04 /* not in the party level average */
#define UNIT_FLAG_COMPACT_RECORD 0x40

struct BattleSlot;

typedef struct Unit {
    struct BattleSlot *battleSlot;  /* 0x00 property 0x01; 0 outside battle */
    u8 battleSlotNumber;            /* 0x04 property 0x02: 1-based, 0 = none */
    u8 templateId;                  /* 0x05 property 0x04: table 0 index, 0 = generic */
    u8 unitType;                    /* 0x06 property 0x06: table 1 index, 0 = empty record */
    u8 race;                        /* 0x07 property 0x05 */
    u8 assignedSelector;            /* 0x08 property 0x03: Unit_ResolveSelector id */
    u8 assignedNumber;              /* 0x09 property 0x07: roster number */
    u16 flags;                      /* 0x0a property 0x08 */
    u16 nameMessageAndFlag;         /* 0x0c property 0x09: message id | 0x8000 for a set name */
    u8 primaryAbilityGroupId;       /* 0x0e property 0x0a: table 2 index */
    u8 secondaryAbilityGroupId;     /* 0x0f property 0x0b: table 2 index */
    u16 labelMessageId;             /* 0x10 property 0x0c */
    u16 helpContentKey;             /* 0x12 property 0x0d */
    /* end of a compact record */
    u8 mvpValue;                    /* 0x14 property 0x10 */
    u8 unk_15;                      /* 0x15 */
    u8 unk_16;                      /* 0x16 */
    u8 unk_17;                      /* 0x17 */
    u16 assignedEntryId;            /* 0x18 property 0x12: 0 = none */
    u8 level;                       /* 0x1a property 0x0e: 1-99 */
    u8 experience;                  /* 0x1b property 0x0f: 0-99 */
    u8 readinessIncrement;          /* 0x1c property 0x11: speed */
    u8 elementAffinity[9];          /* 0x1d properties 0x14-0x1c, address 0x13 */
    u8 unk_26;                      /* 0x26 */
    u8 unk_27;                      /* 0x27 */
    u32 flagBits[3];                /* 0x28 address property 0x27: Unit_TestFlag bit k */
    u16 currentPrimaryResource;     /* 0x34 property 0x1d: HP */
    u16 maximumPrimaryResource;     /* 0x36 property 0x1e */
    u16 currentSecondaryResource;   /* 0x38 property 0x1f: MP */
    u16 maximumSecondaryResource;   /* 0x3a property 0x20 */
    u16 attack;                     /* 0x3c property 0x21 */
    u16 defense;                    /* 0x3e property 0x22 */
    u16 magick;                     /* 0x40 property 0x23 */
    u16 resistance;                 /* 0x42 property 0x24 */
    u16 equippedItemIds[5];         /* 0x44 address property 0x25 */
    u16 equippedRAbilityId;         /* 0x4e property 0x28, address 0x26 */
    u16 equippedPAbilityId;         /* 0x50 property 0x29 */
    u8 abilityProgress[0xc8];        /* 0x52 Unit_GetAbilityProgressPointer index < 0xc8 */
    u8 unk_11a;                     /* 0x11a */
    u8 unk_11b;                     /* 0x11b */
} Unit;
SYSTEM_DATA_ASSERT_SIZE(Unit, UNIT_RECORD_SIZE);

#endif

#ifndef FFTA2_BATTLE_MENU_CHOICE_H
#define FFTA2_BATTLE_MENU_CHOICE_H

#include "ui_object.h"
#include "obj_window.h"

/*
 * The battle menu choice host: the UI object that shows one battle command
 * list (root commands, ability groups, abilities, items, values, units) in an
 * Obj list window and publishes the chosen command. File references are
 * src/main/ files unless the path says otherwise.
 *
 * BattleMenuChoiceHost (0x7e8): BattleMenu_CreateChoiceHost creates it with
 * UiObj_Create(0, 0x7e8, BattleMenu_HandleChoiceHostMessage, ...)
 * (BattleMenuChoiceRuntime.c:1397, spelled sizeof(BattleMenuChoiceHost) there;
 * the ROM passes 0x7e8); that is above the 0xc0 pool slot, so it
 * comes from heap 3 (UiObj_Create.c:16, :23), and UiObj_InitRecord zero-fills
 * the 0x7e8 bytes (UiObj_InitRecord.c:16). helpTransitionState at 0x7e4 is the last
 * field (BattleMenuChoiceRuntime.c:1206). The init message stores it in
 * gBattleMenuChoiceHost (BattleMenuChoiceRuntime.c:1193). The builder for the current choice type
 * (gBattleMenuChoiceBuilders, BattleMenuChoiceBuilders.c:3-17) fills the
 * row data and the list window's creation parameters
 * (BattleMenuChoiceRuntime.c:681).
 *
 * BattleMenuChoiceConfiguration (0x14) is the host's init parameters
 * (BattleMenuChoiceRuntime.c:1191-1223), the configuration of the next host (+0x598, created when the
 * host is destroyed, BattleMenuChoiceRuntime.c:1375) and gBattleMenuChoiceConfiguration (cleared as
 * 0x14 bytes, BattleMenuChoiceRuntime.c:52). BattleMenuChoiceResult (0x10) is the host's result and
 * gBattleMenuChoiceResult (cleared as 0x10 bytes, BattleMenuChoiceRuntime.c:1212, :1409;
 * the first is spelled sizeof(BattleMenuChoiceResult)).
 *
 * Fields carry the file:line of a reader or writer (BattleMenuChoiceRuntime.c
 * unless another file is named); unk_ fields have no proven meaning.
 */

#define BATTLE_MENU_CHOICE_HOST_SIZE 0x7e8
#define BATTLE_MENU_CHOICE_CONFIGURATION_SIZE 0x14
#define BATTLE_MENU_CHOICE_RESULT_SIZE 0x10
#define BATTLE_MENU_ABILITY_CHOICE_ROW_SIZE 8
#define BATTLE_MENU_CHOICE_ABILITY_ROW_COUNT 0x40   /* Unit_BuildAbilityRows capacity (BattleMenuChoiceRuntime.c:311, :317) */
#define BATTLE_MENU_CHOICE_ITEM_ID_COUNT 0x80       /* Unit_BuildAvailableItemList capacity (BattleMenuChoiceRuntime.c:424) */
#define BATTLE_MENU_CHOICE_DISABLED_BITS_SIZE 0x10


/*
 * The host's init parameters, the next host's configuration and
 * gBattleMenuChoiceConfiguration. The struct copies and the word view are
 * part of the matched code (BattleMenuChoiceRuntime.c:1396, :1417, :759).
 */
typedef union BattleMenuChoiceConfiguration {
    u32 words[5];
    struct {
        u32 battleSlot;             /* 0x00 BattleMenuChoiceRuntime.c:1194; BattleMenuChoiceRuntime.c:761 */
        u32 choiceControlFlags;     /* 0x04 BattleMenuChoiceHost.choiceControlFlags (BattleMenuChoiceRuntime.c:1198); BattleMenuChoiceRuntime.c:762 */
        u32 choiceArgument;         /* 0x08 BattleMenuChoiceHost.choiceArgument (BattleMenuChoiceRuntime.c:1199); BattleMenuChoiceRuntime.c:763, :805-808 */
        u16 secondaryResourceBudget; /* 0x0c BattleMenuChoiceRuntime.c:1210; BattleMenuChoiceRuntime.c:1215 */
        u16 primaryResourceBudget;  /* 0x0e BattleMenuChoiceRuntime.c:1211; BattleMenuChoiceRuntime.c:1216 */
        u32 choiceTypeIndex : 6;    /* 0x10 bits 0-5 BattleMenuChoiceRuntime.c:1197, :1220; BattleMenuChoiceRuntime.c:760 */
        u32 resetChoiceState : 1;   /* bit 6 BattleMenuChoiceRuntime.c:1217; cleared in copies (BattleMenuChoiceRuntime.c:1418) */
        u32 openSoundEnabled : 1;   /* bit 7 the list window's open sound is suppressed without it (BattleMenuChoiceRuntime.c:1225, :682) */
        u32 rememberedChoiceValue : 8; /* bits 8-15 BattleMenuChoiceRuntime.c:1220-1221; BattleMenuChoiceRuntime.c:1363 */
        u32 rememberedChoiceDisplayRow : 8; /* bits 16-23 BattleMenuChoiceRuntime.c:1222; BattleMenuChoiceRuntime.c:1364 */
        u32 targetTileX : 4;        /* bits 24-27 BattleMenuChoiceRuntime.c:1203 */
        u32 targetTileY : 4;        /* bits 28-31 BattleMenuChoiceRuntime.c:1204 */
    };
} BattleMenuChoiceConfiguration;
SYSTEM_DATA_ASSERT_SIZE(BattleMenuChoiceConfiguration, BATTLE_MENU_CHOICE_CONFIGURATION_SIZE);

/* The chosen command (BattleMenu_ProcessChoiceConfirmation, BattleMenuChoiceRuntime.c:750-926). */
typedef union BattleMenuChoiceResult {
    u32 words[4];
    struct {
        u32 resultCode;             /* 0x00 an ability id or a 0x1000000x code (BattleMenuChoiceRuntime.c:770-776, :829, :963) */
        u32 resultArgument;         /* 0x04 BattleMenuChoiceRuntime.c:767, :777, :830 */
        u8 choiceCode;              /* 0x08 the ability's unk_0f or a choice-type code (BattleMenuChoiceRuntime.c:831-834, :863) */
        u8 unk_09[3];               /* 0x09 */
        u32 selectionValue;         /* 0x0c BattleMenuChoiceRuntime.c:882, :905; gBattleMenuChoiceResult (BattleMenuChoiceRuntime.c:1143) */
    };
} BattleMenuChoiceResult;
SYSTEM_DATA_ASSERT_SIZE(BattleMenuChoiceResult, BATTLE_MENU_CHOICE_RESULT_SIZE);

/* One row written by Unit_BuildAbilityRows (Unit_BuildAbilityRows.c:110-117). */
typedef struct BattleMenuAbilityChoiceRow {
    u16 abilityId;                  /* 0x00 Unit_BuildAbilityRows.c:110; BattleMenuChoiceRuntime.c:338, :817 */
    u16 abilityEntryIndex;          /* 0x02 Unit_BuildAbilityRows.c:111; BattleMenuChoiceRuntime.c:830, :842 */
    u8 costOrItemCount : 8;         /* 0x04 a bitfield, as the writer and readers extract it; Unit_BuildAbilityRows.c:112; BattleMenuChoiceRuntime.c:345, :352 */
    u8 hasBaseCost : 1;             /* 0x05 Unit_BuildAbilityRows.c:113; BattleMenuChoiceRuntime.c:352 */
    u8 abilityFlag09 : 1;           /*      Unit_BuildAbilityRows.c:115; read with unit flag 0x1c (BattleMenuChoiceRuntime.c:299, :356) */
    u8 showCostOrItemCount : 1;     /*      Unit_BuildAbilityRows.c:114; BattleMenuChoiceRuntime.c:340 */
    u8 checksBattleSlotAbilityMask : 1; /*  equipment requirement 0x87 (Unit_BuildAbilityRows.c:116); BattleMenuChoiceRuntime.c:357-359 */
    u8 disabled : 1;                /*      Unit_BuildAbilityRows.c:117; BattleMenuChoiceRuntime.c:352 */
    u8 nonItemAbility : 1;          /*      0 for item abilities, else 1 (Unit_BuildAbilityRows.c:94, :104, :118) */
    u8 unk_05_6 : 2;
    u8 unk_06[2];                   /* 0x06 */
} BattleMenuAbilityChoiceRow;
SYSTEM_DATA_ASSERT_SIZE(BattleMenuAbilityChoiceRow, BATTLE_MENU_ABILITY_CHOICE_ROW_SIZE);

typedef struct BattleMenuChoiceHost {
    UiObj object;                   /* 0x000 ui_object.h; dispatchSuppressed set after the destroy request (BattleMenuChoiceRuntime.c:1367) */
    u32 unit;                       /* 0x07c BattleSlot_GetProperty(battleSlot, 0x4a) (BattleMenuChoiceRuntime.c:1196); swapped BattleMenuChoiceRuntime.c:625-630 */
    u32 battleSlot;                 /* 0x080 BattleMenuChoiceRuntime.c:1195; BattleMenuChoiceRuntime.c:109, :359 */
    s32 choiceWindowId;             /* 0x084 Obj_CreateListWindow (BattleMenuChoiceRuntime.c:707); -1 at init (BattleMenuChoiceRuntime.c:1205); Obj_DestroyById (BattleMenuChoiceRuntime.c:1357) */
    ObjListWindowRowData rowData;   /* 0x088 cleared and filled for each list (BattleMenuChoiceRuntime.c:657-663, :687); obj_window.h */
    BattleMenuChoiceConfiguration nextChoiceConfiguration; /* 0x598 BattleMenuChoiceRuntime.c:1213-1216, :759-763; BattleMenu_CreateChoiceHost (BattleMenuChoiceRuntime.c:1375) */
    u32 choiceControlFlags;         /* 0x5ac BattleMenuChoiceRuntime.c:1198. Bit 0 clear disables two root choices */
                                    /*       (BattleMenuChoiceRuntime.c:137, :148) and refuses the root exit (BattleMenuChoiceRuntime.c:1295); */
                                    /*       bit 1 (BattleMenuChoiceRuntime.c:143, :154); bit 2 set lets cancel close the host (BattleMenuChoiceRuntime.c:950) */
    u32 choiceArgument;             /* 0x5b0 BattleMenuChoiceRuntime.c:1199; the ability group (BattleMenuChoiceRuntime.c:316), item category (BattleMenuChoiceRuntime.c:424), alternate unit (BattleMenuChoiceRuntime.c:626) */
    BattleMenuChoiceResult choiceResult; /* 0x5b4 cleared BattleMenuChoiceRuntime.c:1212; published BattleMenuChoiceRuntime.c:1224, :1361 */
    union {                         /* 0x5c4 the rows the builder collected */
        BattleMenuAbilityChoiceRow abilityRows[BATTLE_MENU_CHOICE_ABILITY_ROW_COUNT]; /* BattleMenuChoiceRuntime.c:311, :317; BattleMenuChoiceRuntime.c:337, :816 */
        u16 itemIds[BATTLE_MENU_CHOICE_ITEM_ID_COUNT]; /* Unit_BuildAvailableItemList (BattleMenuChoiceRuntime.c:424); BattleMenuChoiceRuntime.c:429, :862 */
        u32 values[BATTLE_MENU_CHOICE_ABILITY_ROW_COUNT * 2]; /* BattleMenuChoiceRuntime.c:539 (powers of ten); BattleMenuChoiceRuntime.c:882 */
        u32 units[BATTLE_MENU_CHOICE_ABILITY_ROW_COUNT * 2];  /* UnitList_CollectUnits, at most 0xc (BattleMenuChoiceRuntime.c:589); BattleMenuChoiceRuntime.c:596, :901, :1143 */
    } rows;
    u8 disabledChoiceBits[BATTLE_MENU_CHOICE_DISABLED_BITS_SIZE]; /* 0x7c4 bit array (BattleMenuChoiceRuntime.c:1214; BattleMenu_DisableEntry.c:5; BattleMenuChoiceRuntime.c:711) */
    u8 pendingMessageGroupIds[3];   /* 0x7d4 0xff = none (BattleMenuChoiceRuntime.c:1208-1209, :1235-1237); BattleMenuChoiceRuntime.c:217-225; BattleMenuChoiceRuntime.c:1261-1264 */
    u8 unk_7d7;                     /* 0x7d7 */
    u16 cachedHelpMessageId;        /* 0x7d8 0xffff at init (BattleMenuChoiceRuntime.c:1207); BattleMenuChoiceRuntime.c:1111, :1122, :1129 */
    u16 secondaryResourceBudget;    /* 0x7da BattleMenuChoiceRuntime.c:1210; BattleMenuChoiceRuntime.c:301; Unit_GetProperty(unit, 0x1f) (BattleMenuChoiceRuntime.c:627) */
    u16 primaryResourceBudget;      /* 0x7dc BattleMenuChoiceRuntime.c:1211; BattleMenuChoiceRuntime.c:329; Unit_GetProperty(unit, 0x1d) (BattleMenuChoiceRuntime.c:628) */
    u16 choiceCount;                /* 0x7de the builder's result (BattleMenuChoiceRuntime.c:684); BattleMenuChoiceRuntime.c:1306, :1332 */
    union {
        u32 controlWord;            /* 0x7e0 */
        struct {
            u32 rowCount : 8;       /* bits 0-7 rows collected at 0x5c4 (BattleMenuChoiceRuntime.c:311, :394, :424, :589); BattleMenuChoiceRuntime.c:366, :438, :613 */
            u32 choiceTypeIndex : 7; /* bits 8-14 the builder index (BattleMenuChoiceRuntime.c:681); BattleMenuChoiceRuntime.c:1197; BattleMenuChoiceRuntime.c:754 */
            u32 choiceInputActive : 1; /* bit 15 BattleMenuChoiceRuntime.c:1201, :1354; BattleMenuChoiceRuntime.c:1278 */
            u32 tileChoiceCode : 4; /* bits 16-19 BattleMenuChoiceRuntime.c:120, :127; BattleMenuChoiceRuntime.c:777, :1038 */
            u32 targetTileX : 4;    /* bits 20-23 BattleMenuChoiceRuntime.c:1203; BattleMenuChoiceRuntime.c:604 */
            u32 targetTileY : 4;    /* bits 24-27 BattleMenuChoiceRuntime.c:1204; BattleMenuChoiceRuntime.c:604 */
            u32 publishChoiceResultOnClose : 1; /* bit 28 BattleMenuChoiceRuntime.c:1200; BattleMenuChoiceRuntime.c:1360 */
            u32 tilePrefixChoiceMode : 1; /* bit 29 BattleMenuChoiceRuntime.c:129; BattleMenuChoiceRuntime.c:776, :1038 */
            u32 recreateHostOnDestroy : 1; /* bit 30 BattleMenuChoiceRuntime.c:1202; BattleMenuChoiceRuntime.c:1374 */
            u32 copySelectedUnitToChoiceResult : 1; /* bit 31 BattleMenuChoiceRuntime.c:587; BattleMenuChoiceRuntime.c:1142 */
        };
    };
    union {
        u32 helpWord;               /* 0x7e4 */
        struct {
            u32 helpTransitionState : 8; /* bits 0-7 0 at init (BattleMenuChoiceRuntime.c:1206); BattleMenu_ToggleOrUpdateHelpWindow result (BattleMenuChoiceRuntime.c:1253); BattleMenuChoiceRuntime.c:1267-1269 */
            u32 unk_7e4_8 : 24;     /* bits 8-31 */
        };
    };
} BattleMenuChoiceHost;
SYSTEM_DATA_ASSERT_SIZE(BattleMenuChoiceHost, BATTLE_MENU_CHOICE_HOST_SIZE);

#endif

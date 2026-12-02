#ifndef FFTA2_BATTLE_CONTEXT_H
#define FFTA2_BATTLE_CONTEXT_H

#include "system_data.h"
#include "sprite_resource.h"
#include "unit_actor.h"

/*
 * The battle context: one heap block of 0xc950 bytes that
 * Battle_CreateContext allocates, zero-fills and publishes in
 * gBattleControl.battleContext (src/main/BattleContextRuntime.c:166-167,
 * :213); Battle_GetContext returns it (src/main/Battle_GetContext.c:5) and
 * Battle_DestroyContext tears it down (BattleContextRuntime.c:216-244).
 *
 * The block is a run of regions, each with its own init or clear size:
 *   +0x0000 sprite resource cache  0x3dec  SpriteResource_InitCache.c:6 (sprite_resource.h)
 *   +0x3dec sprite anim manager    0x5fcc  SpriteAnim_InitManager.c:10 (sprite_resource.h)
 *   +0x9db8 unit actor manager     0x26b4  UnitActorManager_Init.c:13 (unit_actor.h)
 *   +0xc46c calc runtime           0x88    BattleCalc_Release.c:24
 *   +0xc4f4 action commands        0x90    Battle_ResetActionCommands.c:5
 *   +0xc584 draw view and camera   0x5c    camera curve 0x4c (CameraCurve.c:4-9)
 *   +0xc5e0 arrow cards            0x148   Battle_ClearArrowFrameAndInstances.c:9
 *   +0xc728 map object manager     0x1e4   BattleMapObject_ClearManagerState.c:5
 *   +0xc90c scalars                0x44    up to the allocation size
 * Every boundary is the end of the previous region's fill; the regions tile
 * the block with no gap.
 *
 * The context-level code often splits an offset into two additions
 * (ctx + 0x1b8 + 0x9c00 for +0x9db8, ctx + 0x6c + 0xc400 for +0xc46c,
 * ctx + 0xc000 + 0x90c for +0xc90c): that is how the matched code spells
 * the address, not a second structure.
 *
 * Fields carry the file:line of a reader or writer; unk_ fields are bytes
 * no context-level source names. Getter prototypes (Battle_GetContext's
 * return type) stay in each source, as with unit.h.
 */

#define BATTLE_CONTEXT_SIZE 0xc950
#define BATTLE_CONTROL_SIZE 0x14
#define BATTLE_CALC_RUNTIME_SIZE 0x88
#define BATTLE_SCRIPT_RUNTIME_SIZE 0x10
#define BATTLE_ACTION_COMMAND_SIZE 0x24
#define BATTLE_ACTION_COMMAND_COUNT 4
#define BATTLE_CAMERA_CURVE_SIZE 0x4c
#define BATTLE_ARROW_CARD_SIZE 0xa
#define BATTLE_ARROW_CARD_COUNT 0x20
#define BATTLE_ARROW_CARDS_SIZE 0x148
#define BATTLE_MAP_OBJECT_MANAGER_SIZE 0x1e4

/* BattleContext.battleFlags (+0xc930) bits the code names. */
#define BATTLE_FLAG_UNIT_SELECTION_ENABLED 0x1   /* Battle_SetUnitSelectionEnabled.c:6-10 */
#define BATTLE_FLAG_CURSOR_HEIGHT_WINDOW 0x2     /* Battle_EnableCursorHeightWindow.c:5, Battle_DisableCursorHeightWindow.c:7 */
#define BATTLE_FLAG_MOVEMENT_TILE_INTERACTION 0x4 /* Battle_SetMovementTileInteractionResult.c:6-8 */
#define BATTLE_FLAG_SCRIPT_RETURNED_NONZERO 0x8  /* ScriptBuiltin_HasRecordedNonzeroBattleScriptReturn.c:10; docs/mechanics/law.md */
#define BATTLE_FLAG_SELECTION_CHANGE_PENDING 0x10 /* set Battle_SelectUnitCommand.c:85, read and cleared Battle_UpdateRuntimeTask.c:64,71 */
#define BATTLE_FLAG_PENDING_CURRENT_UNIT_SET 0x20 /* Battle_SetCurrentUnit.c:6, Battle_HasPendingCurrentUnitSet.c:5 */
#define BATTLE_FLAG_CURRENT_UNIT_SET_MARKER 0x40 /* Battle_SetCurrentUnit.c:6, Battle_ClearCurrentUnitSetMarker.c:5 */
#define BATTLE_FLAG_BIT29 0x20000000 /* set ScriptBuiltin_RunUnitCommandLoop.c:214, read BattleCalc_DispatchNative.c:88; meaning unproven */
#define BATTLE_FLAG_BIT30 0x40000000 /* set ScriptBuiltin_RunUnitCommandLoop.c:142, read Battle_CalculateAbilityEffectResults.c:202; meaning unproven */

struct BattleContext;

/*
 * gBattleControl (0x02129a74, bss): the control block around the context
 * pointer. 0x14 = gap to the next symbol (gBattleActorResourceRefreshTask
 * 0x02129a88), not a proven bound. Every reader and writer is one of the
 * 11 relocations to the symbol (config/usa/arm9/relocs.txt).
 */
typedef struct BattleControl {
    struct BattleContext *battleContext; /* 0x00 BattleContextRuntime.c:190; 0 outside battle */
    u8 flags;                       /* 0x04 bit0 creation gate released, bit1 XL shadow requested */
                                    /*      (Battle_ReleaseContextCreationGate.c:6, BattleContextRuntime.c:179-184) */
    u8 unk_05[3];                   /* 0x05 */
    u32 actorPaletteEffectWaitCount; /* 0x08 read Battle_IsActorPaletteEffectWaitGateClear.c:5; */
                                    /*      the only writer is the clear at BattleContextRuntime.c:162 */
    u32 auxiliaryGraphicsLoaded;    /* 0x0c BattleContextRuntime.c:195-213 */
    u16 preferredItemId;            /* 0x10 Battle_ResolveActionSequence.c:106, Battle_CompareResultStepsByPreferredItem.c:11 */
    u8 unk_12[2];                   /* 0x12 */
} BattleControl;
SYSTEM_DATA_ASSERT_SIZE(BattleControl, BATTLE_CONTROL_SIZE);

/*
 * The task object a context-level task runs in: Battle_CreateContext stores
 * the running task at +0xc90c (BattleContextRuntime.c:189) and the code
 * waits frames through yield (BattleContextRuntime.c:181, :212). +0x08 is
 * the task argument (BattleCalc_AcquireRuntime.c:20, BattleCalc_LoadResourcesTask.c:4).
 */
typedef struct BattleTask {
    u8 unk_00[8];                   /* 0x00 */
    void *argument;                 /* 0x08 */
    void (*yield)(s32 frames);      /* 0x0c */
} BattleTask;

/*
 * +0x28 of the calc runtime: a battle script runtime (the low000 law
 * program, docs/mechanics/law.md). BattleScript_StartRuntimeLoad clears it
 * (BattleScript_StartRuntimeLoad.c:10), BattleScript_ReleaseRuntime frees it.
 */
typedef struct BattleScriptRuntime {
    struct ScriptVm *vm;            /* 0x00 include/script_vm.h: BattleScript_ReleaseRuntime.c:12-14 */
    u32 programIndex;               /* 0x04 BattleScript_StartRuntimeLoad.c:10 */
    BattleTask *loadTask;           /* 0x08 BattleScript_StartRuntimeLoad.c:11, BattleScript_ReleaseRuntime.c:12 */
    s32 appliedAbilityCost;         /* 0x0c context +0xc4a0: Battle_ApplyAbilityResourceCost.c:24,37 */
} BattleScriptRuntime;
SYSTEM_DATA_ASSERT_SIZE(BattleScriptRuntime, BATTLE_SCRIPT_RUNTIME_SIZE);

typedef struct BattleCalcProgram {
    u32 fileEntry;                  /* 0x00 closed by BattleCalc_Release.c:18 */
    void *program;                  /* 0x04 freed BattleCalc_Release.c:19; BattleCalc_LoadResourcesTask.c:15, BattleCalc_CallFunction.c:11 */
} BattleCalcProgram;

/*
 * +0xc46c: calc runtime, the SpCalc programs and their VM
 * (docs/research/spcalc.md). BattleCalc_AcquireRuntime and
 * BattleCalc_Release count users; Release clears all 0x88 bytes when the
 * count reaches 0 (BattleCalc_Release.c:12-24).
 */
typedef struct BattleCalcRuntime {
    BattleCalcProgram programs[5];  /* 0x00 BattleCalc_LoadResourcesTask.c:15-18 */
    BattleScriptRuntime lawRuntime; /* 0x28 context +0xc494: BattleCalc_AcquireRuntime.c:22, BattleCalc_Release.c:23 */
    void *vm;                       /* 0x38 context +0xc4a4: BattleCalc_AcquireRuntime.c:16, ScriptBuiltin_RunUnitCommandLoop.c:423 */
    void *effectResults;            /* 0x3c context +0xc4a8: 0x2c-byte records, Battle_CalculateAbilityEffectResults.c:142, */
                                    /*      BattleCalc_DispatchNative.c:63 */
    s16 effectResultCount;          /* 0x40 context +0xc4ac: Battle_CalculateAbilityEffectResults.c:143,450-452 */
    u16 effectResultMask;           /* 0x42 context +0xc4ae: Battle_CalculateAbilityEffectResults.c:141,363 */
    u16 flags;                      /* 0x44 context +0xc4b0: bit0 loading (set BattleCalc_AcquireRuntime.c:12, cleared */
                                    /*      BattleCalc_LoadResourcesTask.c:19), bit1 programs loaded (:20, BattleCalc_IsRuntimeReady.c:6), */
                                    /*      bits 2-5 Battle_ConfigureAbilityCalculationFlags.c:6-8 (bit2: Battle_ApplyAbilityResourceCost.c:17) */
    s8 userCount;                   /* 0x46 BattleCalc_AcquireRuntime.c:13, BattleCalc_Release.c:12 */
    s8 abilityEffectIndex;          /* 0x47 context +0xc4b3: Battle_CalculateAbilityEffectResults.c:171, BattleCalc_DispatchNative.c:43 */
    u8 unitFlagRemovalBits[0xc];    /* 0x48 context +0xc4b4: ScriptBuiltin_DispatchGameDataOperations.c:651, */
                                    /*      BattleMapObject_ProcessUnitTileInteractions.c:136 */
    u8 unitFlagAdditionBits[0xc];   /* 0x54 context +0xc4c0: ScriptBuiltin_DispatchGameDataOperations.c:650, */
                                    /*      BattleMapObject_ProcessUnitTileInteractions.c:136 */
    u32 stateSlots[8];              /* 0x60 SpCalc native 0x11/0x12 (BattleCalc_DispatchNative.c:28,39); */
                                    /*      cleared for program 2 (BattleCalc_CallFunction.c:10) */
    u32 selectionArgument;          /* 0x80 context +0xc4ec: ScriptBuiltin_RunUnitCommandLoop.c:282, BattleCalc_DispatchNative.c:82 */
    u32 nativeState4;               /* 0x84 context +0xc4f0: SpCalc native 0x11 case 4 (BattleCalc_DispatchNative.c:31), */
                                    /*      Battle_ResolveActionResults.c:343 */
} BattleCalcRuntime;
SYSTEM_DATA_ASSERT_SIZE(BattleCalcRuntime, BATTLE_CALC_RUNTIME_SIZE);

/*
 * +0xc4f4: four queued action commands; the queue at +0xc92c links the
 * used ones (Battle_AppendActionCommand.c:5, Battle_RemoveFirstActionCommand.c:5-8); flags bit0 is cleared on removal (:7).
 */
typedef struct BattleActionCommand {
    struct BattleActionCommand *next; /* 0x00 List_* link: Battle_QueueAiAbilityAction.c:96 */
    u8 unk_04[0xc];                 /* 0x04 */
    u32 selectionResult;            /* 0x10 Battle_QueueAiUnitTurn.c:12, Battle_SelectUnitCommand.c:6 */
    u16 listedAbilityValue;         /* 0x14 Battle_SelectUnitCommand.c:6 */
    u16 abilityId;                  /* 0x16 Battle_SelectUnitCommand.c:6 */
    u8 targetTileX;                 /* 0x18 Battle_RunUnitMovementSelection.c:94, Battle_RequestAiUnitMoveOrTurn.c:4 */
    u8 targetTileY;                 /* 0x19 */
    u8 requestedDirection;          /* 0x1a Battle_QueueAiUnitTurn.c:10, Battle_RunUnitDirectionSelection.c:77 */
    u8 flags;                       /* 0x1b bit0 in use: Battle_FindFreeActionCommand.c:8, Battle_QueueAiUnitTurn.c:9 */
    u32 selectionArgument;          /* 0x1c Battle_SelectUnitCommand.c:6 */
    u8 selectionKind;               /* 0x20 Battle_SelectUnitCommand.c:6 */
    u8 unk_21[3];                   /* 0x21 */
} BattleActionCommand;
SYSTEM_DATA_ASSERT_SIZE(BattleActionCommand, BATTLE_ACTION_COMMAND_SIZE);

/* +0xc5e0: projected arrow cards in BattleContext. */
typedef struct BattleArrowCard {
    u8 frameId;                     /* 0x00 orientation index: BattleVisual_AppendProjectedArrowCard.c:34 */
    u8 alpha;                       /* 0x01 BattleVisual_AppendProjectedArrowCard.c:30,32 */
    u16 rotation;                   /* 0x02 BattleVisual_AppendProjectedArrowCard.c:27 */
    union {
        s16 projectedPosition[3];
        struct { s16 drawX, drawY, drawZ; };
    };                              /* 0x04 BattleVisual_AppendProjectedArrowCard.c:15,19-21 */
} BattleArrowCard;
SYSTEM_DATA_ASSERT_SIZE(BattleArrowCard, BATTLE_ARROW_CARD_SIZE);

typedef struct BattleArrowCards {
    u16 frameLoaded;                /* 0x00 Battle_ClearArrowFrameAndInstances.c:7, BattleVisual_ReleaseArrowFrame.c:10 */
    u16 cardCount;                  /* 0x02 <= 0x20: BattleVisual_AppendProjectedArrowCard.c:10, Battle_ClearArrowCardInstances.c:7 */
    s32 *frame;                     /* 0x04 sprite frame runtime: BattleVisual_ReleaseArrowFrame.c:8-10, Battle_DrawTask.c:16 */
    BattleArrowCard cards[BATTLE_ARROW_CARD_COUNT]; /* 0x08 */
} BattleArrowCards;
SYSTEM_DATA_ASSERT_SIZE(BattleArrowCards, BATTLE_ARROW_CARDS_SIZE);

void Battle_AppendProjectedArrowCard(s32 worldX, s32 worldHeight, s32 worldZ,
    u32 alpha, u16 rotation, u32 orientationIndex);
void BattleVisual_AppendProjectedArrowCard(BattleArrowCards *arrowCards,
    s32 worldX, s32 worldHeight, s32 worldZ, u32 alpha, u16 rotation, u8 orientationIndex);
void BattleVisual_DecayArrowCardInstances(BattleArrowCards *arrowCards);
void BattleVisual_DrawArrowCardInstances(BattleArrowCards *arrowCards);

typedef struct BattleRandomState {
    u32 state;                      /* 0x00 seeded from 0x027ffc3c, BattleContextRuntime.c:168 */
    u32 multiplier;                 /* 0x04 0x5d588b65, BattleContextRuntime.c:169 */
    u32 increment;                  /* 0x08 0x269ec3, BattleContextRuntime.c:170; Battle_NextRandomU16.c:8 */
} BattleRandomState;

typedef struct BattleContext {
    SpriteResourceCache spriteResourceCache; /* 0x0000 BattleContextRuntime.c:175, :235 */
    SpriteAnimManager spriteAnimManager; /* 0x3dec BattleContextRuntime.c:176, :234 */
    UnitActorManager actorManager;  /* 0x9db8 BattleContextRuntime.c:177, :233 */
    BattleCalcRuntime calcRuntime;  /* 0xc46c BattleContextRuntime.c:237, BattleCalc_CallFunction callers */
    BattleActionCommand actionCommands[BATTLE_ACTION_COMMAND_COUNT]; /* 0xc4f4 Battle_FindFreeActionCommand.c:8-9 */
    u32 drawViewOffsetX;            /* 0xc584 Battle_SetDrawViewOffset.c:6 */
    u32 drawViewOffsetY;            /* 0xc588 Battle_SetDrawViewOffset.c:7 */
    u32 drawViewRollAngleIndex;     /* 0xc58c Battle_SetDrawViewRoll.c:6 */
    u32 unk_c590;                   /* 0xc590 */
    u8 cameraCurve[BATTLE_CAMERA_CURVE_SIZE]; /* 0xc594 CameraCurve (CameraCurve.c:4-9): Battle_StartThreePointCameraMove.c:9, */
                                    /*      Battle_UpdateRuntimeTask.c:32 */
    BattleArrowCards arrowCards;    /* 0xc5e0 Battle_ClearArrowFrameAndInstances.c:7-9, Battle_AppendProjectedArrowCard.c:6 */
    u8 mapObjectManager[BATTLE_MAP_OBJECT_MANAGER_SIZE]; /* 0xc728 BattleMapObject_* family: BattleContextRuntime.c:186, */
                                    /*      BattleMapObject_DispatchScriptBuiltin.c:55 */
    BattleTask *task;               /* 0xc90c the battle script task: BattleContextRuntime.c:189, ScriptBuiltin_WaitForTextPanelInactive.c:11 */
    struct ScriptVm *battleScriptVm; /* 0xc910 include/script_vm.h: BattleContextRuntime.c:87, :304 */
    s32 readinessSubtractedUnit;    /* 0xc914 written ScriptBuiltin_SubtractUnitReadiness.c:17, passed Battle_UpdateRuntimeTask.c:67 */
    u32 currentUnit;                /* 0xc918 Battle_GetContextUnit.c:7, Battle_RebuildUnitOrderList.c:10 */
    u32 currentActionList;          /* 0xc91c BattleContextRuntime.c:228-229, Battle_CreateAndResolveUnitAbilityActionList.c:23 */
    void *directionCursor;          /* 0xc920 Battle_RunUnitDirectionSelection.c:58,146, Battle_DrawTask.c:15 */
    u8 *displayRuntime;             /* 0xc924 0x6ec bytes: BattleVisual_EnsureDisplayRuntime.c:9-12 */
    u32 unk_c928;                   /* 0xc928 */
    BattleActionCommand *actionCommandQueue; /* 0xc92c Battle_AppendActionCommand.c:5, Battle_ResetActionCommands.c:6 */
    u32 battleFlags;                /* 0xc930 BATTLE_FLAG_* */
    u16 unk_c934;                   /* 0xc934 1 skips drawing: Battle_DrawTask.c:13; no writer found */
    u8 cameraMoveState;             /* 0xc936 1 three-point, 2 four-point move: Battle_StartThreePointCameraMove.c:8, */
                                    /*      Battle_StartFourPointCameraMove.c:8, Battle_GetCameraMoveState.c:7 */
    u8 selectedWeaponIndex;         /* 0xc937 Unit_GetNthWeapon index: ScriptBuiltin_DispatchGameDataOperations.c:1036 */
    s16 cursorHeight;               /* 0xc938 Battle_UpdateRuntimeTask.c:39 */
    s16 shownCursorHeight;          /* 0xc93a Battle_UpdateRuntimeTask.c:46,50 */
    s8 runtimeActivityCount;        /* 0xc93c BattleScript_StartRuntimeLoad.c:10, BattleScript_ReleaseRuntime.c:19, */
                                    /*      BattleContextRuntime.c:296,308 */
    s8 presentationDepth;           /* 0xc93d BattleVisual_BeginPresentationContext.c:32-33 */
    u16 tilesMovedThisTurn;         /* 0xc93e Battle_RunUnitMovementSelection.c:156-160, ScriptBuiltin_ClearUnitBattleScriptExtraArgument.c:6 */
    s32 *entrySlotWorkBuffer;       /* 0xc940 two arrays of 6 unit words: Battle_ReplaceWorkingEntrySlotUnits.c:35-64, */
                                    /*      ScriptBuiltin_FreeEntrySlotWorkBuffer.c:7-9, BattleContextRuntime.c:220-222 */
    BattleRandomState random;       /* 0xc944 Battle_NextRandomU16.c:8; docs/research/rng.md */
} BattleContext;
SYSTEM_DATA_ASSERT_SIZE(BattleContext, BATTLE_CONTEXT_SIZE);

#endif

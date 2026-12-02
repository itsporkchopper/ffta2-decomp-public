#ifndef FFTA2_BATTLE_ACTION_H
#define FFTA2_BATTLE_ACTION_H

#include "types.h"
#include "assert_size.h"
#include "battle_arrow_curve.h"

/*
 * Battle action results and AI action candidates. None of these is a
 * region of the battle context (battle_context.h): each is its own heap
 * block or a block inside the unit AI runtime, so they live here.
 *
 * Action results are a three-level tree of List_* nodes (next +0x00,
 * prev +0x04: List_Append.c:3-21, List_Remove.c:3-24):
 *   BattleActionList    0x20  Battle_CreateActionList.c:8-9 (alloc, fill);
 *                             BattleContext.currentActionList holds one
 *   BattleActionResult  0x48  Battle_AppendActionResultNode.c:10-11, linked
 *                             from BattleActionList.actionResults
 *   BattleUnitResult    0x17c Battle_AppendUnitResultNode.c:10-11, linked
 *                             from one of the action result's three lists
 *                             (Battle_AppendUnitResultNode.c:12-21)
 * Battle_GetPrimaryActionUnitList returns BattleActionResult.primaryUnitResults
 * (Battle_GetPrimaryActionUnitList.c:3), Battle_GetAlternateActionUnitList
 * reactionUnitResults (Battle_GetAlternateActionUnitList.c:3),
 * Battle_GetNextActionUnitEntry a unit result's next (Battle_GetNextActionUnitEntry.c:3).
 *
 * AI action candidates: Battle_GetCurrentAiActionList returns the unit AI
 * runtime + 0x20e8 + selector * 0x6c08 (Battle_GetCurrentAiActionList.c:5),
 * one AiActionList, cleared whole at Battle_SelectPairedAiAbilitiesAndPositions.c:99.
 * The runtime itself (UnitAiRuntime, below) is here rather than in a header
 * of its own because it embeds AiActionList[2].
 *
 * Fields carry the file:line of a reader or writer; unk_ fields are bytes
 * no source names. Getter prototypes stay in each source, as with unit.h.
 */

#define BATTLE_ACTION_LIST_SIZE 0x20
#define BATTLE_ACTION_DESCRIPTOR_SIZE 0x1c
#define BATTLE_ACTION_RESULT_SIZE 0x48
#define BATTLE_UNIT_RESULT_SIZE 0x17c
#define BATTLE_UNIT_RESULT_STEP_SIZE 0x38
#define BATTLE_UNIT_RESULT_STEP_COUNT 5
#define BATTLE_UNIT_RESULT_VALUE_SIZE 4
#define BATTLE_UNIT_RESULT_VALUE_COUNT 4
#define AI_ACTION_CANDIDATE_SIZE 0x48
#define AI_ACTION_CANDIDATE_COUNT 0x180
#define AI_ACTION_LIST_SIZE 0x6c08

struct BattleActionResult;
struct BattleUnitResult;
struct ScriptVm;

typedef struct BattleActionList {
    u8 unk_00[0x10];                /* 0x00 */
    u32 presentationUnit;           /* 0x10 BattleVisual_PresentActionListAndUnitMessages.c:30-47; written ScriptBuiltin_RunUnitCommandLoop.c:481 */
    struct BattleActionResult *actionResults; /* 0x14 list head: Battle_GetActionResultList.c:3, */
                                    /*      Battle_AppendActionResultNode.c:12-13, Battle_ReleaseActionList.c:10-13 */
    void *notifications;            /* 0x18 list head: Battle_AppendResultNotifications.c:30, Battle_ReleaseActionList.c:15-20 */
    u16 initialAbilityId;           /* 0x1c Battle_ResolveActionSequence.c:61, BattleVisual_PresentActionListAndUnitMessages.c:29 */
    u8 unk_1e[2];                   /* 0x1e */
} BattleActionList;
SYSTEM_DATA_ASSERT_SIZE(BattleActionList, BATTLE_ACTION_LIST_SIZE);

/*
 * The action descriptor Battle_ResolveActionResults copies into the action
 * result (Battle_ResolveActionResults.c:186). 0x1c: the descriptor's zero
 * fill at Battle_CreateAndResolveUnitAbilityActionList.c:13, and the
 * action result's next field starts 0x1c after it (+0x2c).
 */
typedef struct BattleActionDescriptor {
    u8 targetTileX;                 /* 0x00 Battle_CreateAndResolveUnitAbilityActionList.c:15, Battle_ResolveActionResults.c:221 */
    u8 targetTileY;                 /* 0x01 Battle_CreateAndResolveUnitAbilityActionList.c:16, Battle_ResolveActionResults.c:222 */
    u16 unk_02_bit0 : 1;            /* 0x02 bit 0 */
    u16 reflectionDisabled : 1;     /*      bit 1 Battle_CreateAndResolveUnitAbilityActionList.c:20, Battle_ResolveActionResults.c:416 */
    u16 unk_02_bit2 : 1;            /*      bit 2 */
    u16 commandId : 5;              /*      bits 3-7 Battle_ResolveActionSequence.c:85, Battle_ResolveActionResults.c:223-229; */
                                    /*      the spa%4.4d script variant when 1-4: BattleVisual_PrepareAndPlayActionAnimations.c:119-121 */
    u16 eligibilityOverride : 1;    /*      bit 8 allowFailedEligibility and the eligibility overrides (Battle_ResolveActionResults.c:450, */
                                    /*      :472, :596, :615); initialEligibilityAndHitChanceOverride (Battle_ResolveSelfAbilityEffects.c:52, :66) */
    u16 tileDisplacementRequested : 1; /*   bit 9 Battle_ResolveActionResults.c:493 */
    u16 reusePreviousActionTargets : 1; /*  bit 10 Battle_ResolveActionResults.c:250 */
    u16 unk_02_bit11 : 1;           /*      bit 11 */
    u16 equippedWeaponsCleared : 1; /*      bit 12 Battle_ResolveActionResults.c:180 */
    u16 unk_02_bit13 : 1;           /*      bit 13 */
    u16 forceEffectValueFunction2 : 1; /*   bit 14 Battle_ResolveActionResults.c:470, :613 */
    u16 unk_02_bit15 : 1;           /*      bit 15 */
    u32 placementUnitOverride;      /* 0x04 Battle_ResolveActionResults.c:860-862, :920 */
    u32 actingUnitOverride;         /* 0x08 Battle_ResolveActionResults.c:187-192 */
    u32 abilityId;                  /* 0x0c Battle_CreateAndResolveUnitAbilityActionList.c:17, Battle_ResolveActionResults.c:183 */
    u32 abilityArgument;            /* 0x10 Battle_CreateAndResolveUnitAbilityActionList.c:18, Battle_ResolveActionResults.c:245; */
                                    /*      an ability entry index from Battle_ResolveQueuedUnitSelfEffects.c:67; passed as an */
                                    /*      ability id to AbilityEntry_GetData and UnitActor_PrepareAbilityAnimation */
                                    /*      (BattleVisual_PrepareAndPlayActionAnimations.c:158, :167, :173) */
    u8 selectionKind;               /* 0x14 Battle_ResolveActionResults.c:215-218 */
    u8 unk_15[3];                   /* 0x15 */
    u32 selectionArgument;          /* 0x18 read as u16 and u32: Battle_ResolveActionResults.c:216, :218 */
} BattleActionDescriptor;
SYSTEM_DATA_ASSERT_SIZE(BattleActionDescriptor, BATTLE_ACTION_DESCRIPTOR_SIZE);

typedef struct BattleActionResult {
    struct BattleActionResult *next; /* 0x00 List_* link: Battle_ResolveActionSequence.c:77 */
    struct BattleActionResult *prev; /* 0x04 List_* link */
    u8 unk_08[4];                   /* 0x08 */
    u32 listIndex;                  /* 0x0c list length before the append: Battle_AppendActionResultNode.c:12 */
    BattleActionDescriptor descriptor; /* 0x10 Battle_ResolveActionResults.c:186, :244-248 */
    u16 actionResultFlags;          /* 0x2c Battle_ResolveActionResults.c:179-185, :354 */
    u16 primaryWeaponId;            /* 0x2e Battle_ResolveActionResults.c:199, Battle_ResolveActionSequence.c:106 */
    u16 reactionAbilityId;          /* 0x30 Battle_ResolveActionResults.c:178 */
    u16 actorStateAnimationId;      /* 0x32 Battle_ResolveActionResults.c:201 */
    u8 facingDirection;             /* 0x34 Battle_ResolveActionResults.c:225-238, :758 */
    u8 actionPresentationMode;      /* 0x35 Battle_ResolveActionResults.c:226, Battle_ResolveActionSequence.c:105 */
    u16 replacementAbilityId;       /* 0x36 with actionResultFlags 0x10, Battle_SelectRandomReplacementAbilityId's result */
                                    /*      (Battle_ResolveActionResults.c:353-355), then the visual ability */
                                    /*      (BattleVisual_PrepareAndPlayActionAnimations.c:77); without the flag also */
                                    /*      effectValue | calc runtime nativeState4 << 8 (Battle_ResolveActionResults.c:343), read in */
                                    /*      presentation mode 0xb as a tile entry kind and high byte (BattleVisual_RunActionListPresentations.c:38-41) */
    u32 actingUnit;                 /* 0x38 Battle_ResolveActionResults.c:188, :192 */
    struct BattleUnitResult *primaryUnitResults;    /* 0x3c Battle_AppendUnitResultNode.c:19-20, Battle_ReleaseActionResultNode.c:13-16 */
    struct BattleUnitResult *selfEffectUnitResults; /* 0x40 Battle_AppendUnitResultNode.c:13-14, Battle_ReleaseActionResultNode.c:8-11 */
    struct BattleUnitResult *reactionUnitResults;   /* 0x44 Battle_AppendUnitResultNode.c:16-17, Battle_ReleaseActionResultNode.c:18-21 */
} BattleActionResult;
SYSTEM_DATA_ASSERT_SIZE(BattleActionResult, BATTLE_ACTION_RESULT_SIZE);

/*
 * One value a presentation step shows (BattleResult_BuildUnitPresentation.c:87-101);
 * four fill the step's +0x0c..+0x1c, up to the bit sets
 * (BattleResult_BuildUnitPresentation.c:123-124), 4 bytes each.
 */
typedef struct BattleUnitResultValue {
    u8 valueChannel;                /* 0x00 BattleResult_BuildUnitPresentation.c:90-92 */
    u8 valueOperation;              /* 0x01 BattleResult_BuildUnitPresentation.c:88-89, :96-98 */
    s16 valueMagnitude;             /* 0x02 BattleResult_BuildUnitPresentation.c:87, :101 */
} BattleUnitResultValue;
SYSTEM_DATA_ASSERT_SIZE(BattleUnitResultValue, BATTLE_UNIT_RESULT_VALUE_SIZE);

/*
 * A unit result's presentation step, 0x38: the MATH_QSort record size at
 * Battle_ResolveActionSequence.c:110 and the i * 0x38 loops
 * (BattleResult_HasNonemptyUnitPresentations.c:9,
 * Battle_MoveUnitDisplacementMarkToFinalStep.c:13-19). The values fill
 * +0x0c up to the bit sets at +0x1c (copied 0xc bytes each:
 * BattleResult_BuildUnitPresentation.c:123-124).
 */
typedef struct BattleUnitResultStep {
    u32 outcomeFlags;               /* 0x00 BattleResult_BuildUnitPresentation.c:66 */
    u16 presentationFlags;          /* 0x04 BattleResult_BuildUnitPresentation.c:79-121, BattleVisual_PresentUnitActionStep.c:118-129 */
    u16 weaponId;                   /* 0x06 Battle_ResolveActionResults.c:520, :767 */
    union {
        u16 valueCountAndFlags;     /* 0x08 whole: BattleResult_BuildUnitPresentation.c:69, :110 */
        struct {
            u16 valueCount : 8;     /*      bits 0-7 values in use: BattleResult_BuildUnitPresentation.c:113, */
                                    /*      BattleResult_SumPresentationValueChanges.c:31, Battle_TryDisplaceUnitAndApplyHeightChangeEffects.c:99 */
            u16 unk_08_bits8 : 8;
        };
    };
    u16 presentationAnimationId;    /* 0x0a BattleResult_BuildUnitPresentation.c:65, BattleResult_SetAllPresentationAnimationIds.c:8 */
    BattleUnitResultValue values[BATTLE_UNIT_RESULT_VALUE_COUNT]; /* 0x0c */
    u32 unitFlagRemovalBits[3];     /* 0x1c from the effect result's +0x10 (BattleResult_BuildUnitPresentation.c:124, :136), */
                                    /*      which holds unitFlagRemovalBits (Battle_ProcessQueuedUnitTileInteractions.c:91) */
    u32 unitFlagAdditionBits[3];    /* 0x28 from the effect result's +0x1c (BattleResult_BuildUnitPresentation.c:123, :129), */
                                    /*      which holds unitFlagAdditionBits (Battle_ProcessQueuedUnitTileInteractions.c:90) */
    u8 resultTileX;                 /* 0x34 written for steps[4] (unit result +0x174): Battle_ResolveActionResults.c:544, */
                                    /*      :562, :820; read BattleScriptNative_GetActionUnitResultTileCoordinates.c:14 */
    u8 resultTileY;                 /* 0x35 unit result +0x175: Battle_ResolveActionResults.c:545, :560, :818 */
    u8 unk_36[2];                   /* 0x36 */
} BattleUnitResultStep;
SYSTEM_DATA_ASSERT_SIZE(BattleUnitResultStep, BATTLE_UNIT_RESULT_STEP_SIZE);

/*
 * Five steps at +0x60: 0x60 + 5 * 0x38 = 0x178 of the 0x17c block (six do
 * not fit), and steps[4] is copied whole at Battle_ResolveActionSequence.c:99.
 * +0x1c..0x60 is the item arc workspace, stored as 17 words
 * (Battle_ResolveActionResults.c:503, :759) or as two swapped 0x10-byte
 * halves (:766-767); the arrow code reads words 0 and 2 of each half as
 * float world X and Z. State-change results write a u16 drop item id at
 * +0x1c instead (Battle_ResolveQueuedStateChangeResultsAndDrops.c:82, :92;
 * read BattleVisual_RunUnitHideAndDropEffects.c:92).
 */
typedef struct BattleUnitResult {
    struct BattleUnitResult *next;  /* 0x00 List_* link: Battle_GetNextActionUnitEntry.c:3 */
    struct BattleUnitResult *prev;  /* 0x04 List_* link */
    u8 unk_08[4];                   /* 0x08 */
    u32 listIndex;                  /* 0x0c list length before the append: Battle_AppendUnitResultNode.c:13-19 */
    u32 unit;                       /* 0x10 Battle_ResolveActionResults.c:504, :760 */
    u32 positionOverrideOriginalUnit; /* 0x14 Battle_ResolveActionResults.c:505; BattleVisual_CreateActorRenderCopies.c:35-39 */
    u16 stateAnimationId;           /* 0x18 Battle_ResolveActionResults.c:647-649; state-change results store the */
                                    /*      state change kind | 0x80 here (Battle_ResolveQueuedStateChangeResultsAndDrops.c:81, */
                                    /*      read BattleVisual_RunUnitHideAndDropEffects.c:59-69); tile interaction results the map */
                                    /*      object's aux playback selector (Battle_ProcessQueuedUnitTileInteractions.c:84, */
                                    /*      BattleVisual_PlayUnitListEffectsAndClearFootprintObjects.c:56) */
    u8 presentationCount : 4;       /* 0x1a steps in use: Battle_ResolveActionResults.c:507-528, Battle_ResolveActionSequence.c:95-98 */
    u8 deferredGroupStart : 1;      /*      bit 4 set Battle_DeferSuccessorsOfMarkedUnitResults.c:29; Battle_ResolveResultNodeIterationUnit.c:9, :12 */
    u8 unk_1a_bits5 : 3;
    u8 facingDirection : 4;         /* 0x1b Battle_ResolveActionResults.c:510, :686, :758 */
    u8 itemArcActive : 1;           /*      bit 4 Battle_ResolveActionResults.c:506 */
    u8 relocationDestinationPresent : 1; /* bit 5 Battle_ResolveActionResults.c:543, :558 */
    u8 reflectionRequested : 1;     /*      bit 6 Battle_ResolveActionResults.c:502, Battle_DeferSuccessorsOfMarkedUnitResults.c:20 */
    u8 sameUnitSelfEffectRequested : 1; /*  bit 7 Battle_ResolveQueuedStateChangeResultsAndDrops.c:83-84, BattleVisual_RunUnitHideAndDropEffects.c:52-56 */
    union {
        BattleTileArcResult itemArc; /* 0x1c through 0x5f */
        u16 dropItemId;             /* 0x1c state-change results: Battle_ResolveQueuedStateChangeResultsAndDrops.c:82, :92; */
                                    /*      BattleVisual_RunUnitHideAndDropEffects.c:92 */
    };
    BattleUnitResultStep steps[BATTLE_UNIT_RESULT_STEP_COUNT]; /* 0x60 */
    u8 targetTileX;                 /* 0x178 Battle_ResolveActionResults.c:508 */
    u8 targetTileY;                 /* 0x179 Battle_ResolveActionResults.c:509 */
    u8 unk_17a[2];                  /* 0x17a */
} BattleUnitResult;
SYSTEM_DATA_ASSERT_SIZE(BattleUnitResult, BATTLE_UNIT_RESULT_SIZE);

/*
 * An AI action candidate, 0x48: the zero fill and the array stride at
 * Battle_BuildAiActionCandidatesForUnits.c:124-125; linked into the list
 * with List_Prepend (:121, :246).
 */
typedef struct AiActionCandidate {
    struct AiActionCandidate *next; /* 0x00 List_* link: Battle_GetAiActionCandidateByIndex.c:12 */
    struct AiActionCandidate *prev; /* 0x04 List_* link */
    u8 unk_08[8];                   /* 0x08 */
    u32 targetUnit;                 /* 0x10 Battle_ReadAiActionCandidate.c:10, Battle_PromoteAiActionCandidatesForUnit.c:12 */
    s32 score;                      /* 0x14 Battle_NormalizeAiActionCandidateScores.c:10-13, Battle_GetMaxAiActionScoreOrZero.c:12 */
    u32 evaluatedOutcomeFlags;      /* 0x18 Battle_BuildAiActionCandidatesForUnits.c:227 */
    u32 baselineOutcomeFlags;       /* 0x1c Battle_BuildAiActionCandidatesForUnits.c:160, :163 */
    u32 candidateFlags;             /* 0x20 Battle_ReadAiActionCandidate.c:12, Battle_BuildAiActionCandidatesForUnits.c:244 */
    u16 abilityId;                  /* 0x24 Battle_ReadAiActionCandidate.c:11 */
    s16 averageHitChance;           /* 0x26 Battle_BuildAiActionCandidatesForUnits.c:167, Battle_ScoreAndSortAiActionCandidates.c:112 */
    s16 targetPrimaryValueEstimate; /* 0x28 Battle_BuildAiActionCandidatesForUnits.c:190-191 */
    s16 targetSecondaryValueEstimate; /* 0x2a Battle_BuildAiActionCandidatesForUnits.c:217-218 */
    s16 selfPrimaryValueEstimate;   /* 0x2c Battle_BuildAiActionCandidatesForUnits.c:234, Battle_ScoreAndSortAiActionCandidates.c:159 */
    s16 selfSecondaryValueEstimate; /* 0x2e Battle_BuildAiActionCandidatesForUnits.c:234 */
    u32 unitFlagAdditionMask[3];    /* 0x30 OR of the effect results' unit flag addition bits (result +0x1c, */
                                    /*      Battle_CalculateAbilityEffectResults.c:424): Battle_AccumulateAiEvaluationMasks.c:15 */
    u32 unitFlagRemovalMask[3];     /* 0x3c OR of the effect results' unit flag removal bits (result +0x10, */
                                    /*      Battle_CalculateAbilityEffectResults.c:425): Battle_AccumulateAiEvaluationMasks.c:22 */
} AiActionCandidate;
SYSTEM_DATA_ASSERT_SIZE(AiActionCandidate, AI_ACTION_CANDIDATE_SIZE);

/*
 * 0x6c08 = 8 + 0x180 * 0x48: the header and 0x180 candidate records;
 * Battle_ScoreAndSortAiActionCandidates.c:24 sorts up to 384 (0x180) pointers.
 */
typedef struct AiActionList {
    AiActionCandidate *head;        /* 0x00 linked candidates: Battle_BuildAiActionCandidatesForUnits.c:88-90, :121 */
    s16 linkedCandidateCount;       /* 0x04 Battle_BuildAiActionCandidatesForUnits.c:297 */
    s16 candidateRecordCount;       /* 0x06 records used: Battle_BuildAiActionCandidatesForUnits.c:124, :248 */
    AiActionCandidate candidates[AI_ACTION_CANDIDATE_COUNT]; /* 0x08 Battle_BuildAiActionCandidatesForUnits.c:124, :272 */
} AiActionList;
SYSTEM_DATA_ASSERT_SIZE(AiActionList, AI_ACTION_LIST_SIZE);

/* ------------------------------------------------------------------ */
/* Unit AI runtime                                                     */
/* ------------------------------------------------------------------ */

#define UNIT_AI_RUNTIME_SIZE 0x11010          /* with one grid cell; see UnitAiRuntime */
#define UNIT_AI_RUNTIME_FIXED_SIZE 0x1100c    /* up to gridCells */
#define UNIT_AI_FILTERED_UNIT_COUNT 18        /* the 0x12-entry unit table scan: UnitList_BuildFilteredSortedBattleUnits.c:58 */
#define UNIT_AI_BANK_COUNT 2                  /* workingListBank is masked to 0-1: Battle_ToggleAiWorkingListBank.c:6 */
#define UNIT_AI_TILE_INDEX_CAPACITY 0x400
#define UNIT_AI_TILE_INDEX_LIST_SIZE 0x802
#define UNIT_AI_TILE_INDEX_LIST_COUNT 2       /* 0x80 + 2 * 0x802 = 0x1084, the candidate count */
#define UNIT_AI_POSITION_CANDIDATE_SIZE 8
#define UNIT_AI_POSITION_CANDIDATE_COUNT 0x200 /* Battle_AllocateAiPositionCandidate.c:6 */
#define UNIT_AI_PAIRED_ABILITY_SIZE 8
#define UNIT_AI_PAIRED_ABILITY_COUNT 12       /* 0x2088..0x20e8; positionResults[12] at Battle_SelectPairedAiAbilitiesAndPositions.c:39 */
#define UNIT_AI_ABILITY_RECORD_SIZE 0x1c      /* Battle_BuildAiAbilityEvaluationRecords.c:50, Battle_PrependUnmarkedAiAbilityEntries.c:12 */
#define UNIT_AI_ABILITY_RECORD_COUNT 0x20     /* record capacity passed at BattleUnitAiRuntime.c:489, Battle_SelectPairedAiAbilitiesAndPositions.c:100 */
#define UNIT_AI_ABILITY_LIST_SIZE 0x388       /* stride at Battle_GetCurrentAiAbilityList.c:5 */
#define UNIT_AI_TILE_WORKSPACE_SIZE 0x1000    /* 0x10008 up to controlFlags */
#define UNIT_AI_GRID_CELL_SIZE 4              /* cell stride << 2: BattleUnitAiRuntime.c:80 */

/* UnitAiRuntime.controlFlags (+0x11008): the controlFlags argument of
 * Battle_InitializeUnitAiRuntime (BattleUnitAiRuntime.c:178), also passed to
 * the AI script entry (:497). */
#define UNIT_AI_CONTROL_TARGET_TILE 0x1 /* cleared for unit flag 0x20 (BattleUnitAiRuntime.c:190); required for a target tile result: */
                                        /* Battle_SelectAiAbilityTargetPosition.c:40, :51, :67, Battle_SelectAiMapObjectFreeAbilityPosition.c:66 */
#define UNIT_AI_CONTROL_MOVEMENT 0x2    /* cleared for safe unit flags 0x1f/0x46 (BattleUnitAiRuntime.c:191-192); required for an origin or */
                                        /* destination tile: Battle_FindAiDestinationByUnitDistance.c:27, Battle_SelectAiAbilityTargetPosition.c:61; */
                                        /* the paired search runs with TARGET_TILE only (Battle_SelectPairedAiAbilitiesAndPositions.c:88) */
#define UNIT_AI_CONTROL_BIT3 0x8        /* set from Battle_HasFilteredUnitWithTable20Record204Flag (BattleUnitAiRuntime.c:193); no reader found */

/*
 * A tile index list: tile indices y * gridWidthTiles + x and a count at
 * +0x800 (Battle_FindAiDestinationByUnitDistance.c:29, :48;
 * Array_SortGridIndicesByMode.c:38-49). 0x802 is the stride at
 * Battle_GetAiTargetTileIndexList.c:4.
 */
typedef struct UnitAiTileIndexList {
    u16 tileIndices[UNIT_AI_TILE_INDEX_CAPACITY]; /* 0x000 Array_SortGridIndicesByMode.c:45, Array_GetSortedGridCoordinates.c:8 */
    u16 tileCount;                  /* 0x800 Array_SortGridIndicesByMode.c:49, Battle_FindUnoccupiedAiAbilityTile.c:27, :39 */
} UnitAiTileIndexList;
SYSTEM_DATA_ASSERT_SIZE(UnitAiTileIndexList, UNIT_AI_TILE_INDEX_LIST_SIZE);

/*
 * A position candidate, from Battle_AllocateAiPositionCandidate
 * (Battle_AllocateAiPositionCandidate.c:5-10); sorted 8 bytes at a time
 * (Battle_SortAiPositionCandidates.c:11). Bytes 4-7 start as a copy of the
 * origin tile's grid cell (Battle_BuildAiAbilityPositionCandidates.c:117-118).
 */
typedef struct UnitAiPositionCandidate {
    u8 originTileX;                 /* 0x00 Battle_BuildAiPlacementPositionCandidates.c:44; the unit's tile in */
                                    /*      Battle_SelectAiAbilityTargetPosition.c:33, :45 */
    u8 originTileY;                 /* 0x01 Battle_BuildAiPlacementPositionCandidates.c:45 */
    u8 targetTileX;                 /* 0x02 Battle_BuildAiAbilityPositionCandidates.c:121, Battle_SelectAiAbilityTargetPosition.c:41 */
    u8 targetTileY;                 /* 0x03 Battle_BuildAiAbilityPositionCandidates.c:122 */
    u8 primaryInfluence;            /* 0x04 cell byte 0; sort modes 0, 1, 4, 5 (Battle_CompareAiTileCandidatesByMode.c:10-36) */
    u8 secondaryInfluence;          /* 0x05 cell byte 1; sort modes 2-5 (Battle_CompareAiTileCandidatesByMode.c:18-36) */
    u8 score;                       /* 0x06 footprint score (Battle_BuildAiAbilityPositionCandidates.c:119) or 0xff - primary */
                                    /*      influence (Battle_BuildAiPlacementPositionCandidates.c:48); sort modes 6, 7 */
                                    /*      (Battle_CompareAiTileCandidatesByMode.c:40-45) */
    u8 randomKey;                   /* 0x07 Rand_NextU32: Battle_BuildAiPlacementPositionCandidates.c:43, Battle_BuildAiAbilityPositionCandidates.c:120 */
} UnitAiPositionCandidate;
SYSTEM_DATA_ASSERT_SIZE(UnitAiPositionCandidate, UNIT_AI_POSITION_CANDIDATE_SIZE);

/* A unit and ability gathered for the paired search (Battle_SelectPairedAiAbilitiesAndPositions.c:44-49). */
typedef struct UnitAiPairedAbility {
    u32 unit;                       /* 0x00 the candidate's target unit: Battle_SelectPairedAiAbilitiesAndPositions.c:48, :101-103 */
    u16 abilityId;                  /* 0x04 Battle_SelectPairedAiAbilitiesAndPositions.c:49, :120 */
    u16 unk_06;                     /* 0x06 */
} UnitAiPairedAbility;
SYSTEM_DATA_ASSERT_SIZE(UnitAiPairedAbility, UNIT_AI_PAIRED_ABILITY_SIZE);

/*
 * An ability evaluation record, 0x1c, written by
 * Battle_BuildAiAbilityEvaluationRecords (Battle_BuildAiAbilityEvaluationRecords.c:50-57)
 * and linked with List_Prepend when unmarked (Battle_PrependUnmarkedAiAbilityEntries.c:12-13).
 */
typedef struct UnitAiAbilityRecord {
    struct UnitAiAbilityRecord *next; /* 0x00 List_* link: Battle_BuildFilteredAiAbilityList.c:36 */
    struct UnitAiAbilityRecord *prev; /* 0x04 List_* link */
    s32 shuffleKey;                 /* 0x08 Rand_NextU16: Battle_RandomizeAndSortAiAbilityRecordsForLimit.c:16 */
    u32 key;                        /* 0x0c List_FindByKey key (List_FindByKey.c:13) = the ability id: */
                                    /*      Battle_BuildAiAbilityEvaluationRecords.c:52, ScriptBuiltin_RemoveAiAbilityByKey.c:16 */
    u16 abilityId;                  /* 0x10 Battle_BuildAiAbilityEvaluationRecords.c:51, BattleUnitAiRuntime.c:425, Battle_GetListedAiAbilityValue.c:22 */
    u16 listedAbilityValue;         /* 0x12 Battle_GetListedAiAbilityValue.c:22, queued at Battle_QueueAiAbilityAction.c:43 */
    u32 unk_14;                     /* 0x14 copied with abilityId from the ability row (Battle_BuildAiAbilityEvaluationRecords.c:51) */
    u8 rangeEstimate;               /* 0x18 Battle_BuildAiAbilityEvaluationRecords.c:56, BattleUnitAiRuntime.c:444 */
    u8 listExclusionMark;           /* 0x19 nonzero: not linked (Battle_PrependUnmarkedAiAbilityEntries.c:12); set */
                                    /*      Battle_BuildAiAbilityEvaluationRecords.c:57, BattleUnitAiRuntime.c:445, :473 */
    u8 distanceExclusionMark;       /* 0x1a BattleUnitAiRuntime.c:446, :454 */
    u8 unk_1b;                      /* 0x1b */
} UnitAiAbilityRecord;
SYSTEM_DATA_ASSERT_SIZE(UnitAiAbilityRecord, UNIT_AI_ABILITY_RECORD_SIZE);

/* 0x388 = 8 + 0x20 * 0x1c; Battle_GetCurrentAiAbilityList returns one (Battle_GetCurrentAiAbilityList.c:5). */
typedef struct UnitAiAbilityList {
    UnitAiAbilityRecord *head;      /* 0x00 linked records: Battle_PrependUnmarkedAiAbilityEntries.c:13, Battle_GetListedAiAbility.c:7 */
    s16 linkedAbilityCount;         /* 0x04 List_Count: Battle_PrependUnmarkedAiAbilityEntries.c:18, ScriptBuiltin_CountAiAbilities.c:10 */
    s16 abilityRecordCount;         /* 0x06 records used: BattleUnitAiRuntime.c:489-490, Battle_SelectPairedAiAbilitiesAndPositions.c:100 */
    UnitAiAbilityRecord records[UNIT_AI_ABILITY_RECORD_COUNT]; /* 0x08 BattleUnitAiRuntime.c:489, Battle_GetListedAiAbilityValue.c:21 */
} UnitAiAbilityList;
SYSTEM_DATA_ASSERT_SIZE(UnitAiAbilityList, UNIT_AI_ABILITY_LIST_SIZE);

/*
 * One map tile's AI cell, Battle_GetAiGridCellRecord's result
 * (BattleUnitAiRuntime.c:78-81). The sort comparators read the cells
 * from the runtime + 0x1100c (Array_CompareGridIndicesByRandomKey.c:7).
 */
typedef struct UnitAiGridCell {
    u8 primaryInfluence;            /* 0x00 opposing units, swapped by unit flags 0x1d/0x1e (BattleUnitAiRuntime.c:314-321, :336-339); */
                                    /*      Battle_QueryAiGridCell.c:8, */
                                    /*      Array_CompareGridIndicesByPrimaryInfluenceDescending.c:10 */
    u8 secondaryInfluence;          /* 0x01 BattleUnitAiRuntime.c:341-343, Battle_QueryAiGridCell.c:10, */
                                    /*      Array_CompareGridIndicesBySecondaryInfluenceDescending.c:10 */
    u8 targetTileScore;             /* 0x02 Battle_BuildScoredAiTargetTileList.c:57, :118; Battle_QueryAiGridCell.c:15, */
                                    /*      Array_CompareGridIndicesByEvaluationDescending.c:13 */
    u8 randomKey;                   /* 0x03 Rand_NextU32 per cell (BattleUnitAiRuntime.c:186), Array_CompareGridIndicesByRandomKey.c:9 */
} UnitAiGridCell;
SYSTEM_DATA_ASSERT_SIZE(UnitAiGridCell, UNIT_AI_GRID_CELL_SIZE);

typedef struct UnitAiProgramLoad {
    s32 fileHandle;                 /* 0x00 BattleUnitAiRuntime.c:90-103, closed :263 */
    s32 buffer;                     /* 0x04 BattleUnitAiRuntime.c:97-105, freed :264 */
} UnitAiProgramLoad;

/*
 * The unit AI runtime: one heap block per AI turn. Battle_InitializeUnitAiRuntime
 * allocates and zero-fills 0x11000 + 0x10 + (width * height - 1) * 4 bytes
 * (BattleUnitAiRuntime.c:170-174), that is 0x1100c + 4 per map tile: a fixed
 * part and one UnitAiGridCell per tile. sizeof (0x11010, one cell) plus
 * (cells - 1) * 4 is that size, so UNIT_AI_RUNTIME_SIZE is proven only for
 * a one-tile map; the block is variable-length.
 *
 * Storage: gBattleCurrentUnitAiRuntime (bss 0x02131168, 8 bytes up to
 * gBattleUnitAiScriptWorkerQueueHandleStorage 0x02131170) holds the current
 * runtime at +0 and the one being initialized at +4 (BattleUnitAiRuntime.c:173,
 * :249-250, :273-278), declared below. It is not a battle context field.
 *
 * Battle_ReleaseUnitAiRuntime frees it (BattleUnitAiRuntime.c:262-271).
 */
typedef struct UnitAiRuntime {
    u32 actingUnit;                 /* 0x00 BattleUnitAiRuntime.c:175; rewritten by ScriptBuiltin_SetAiWorkingUnit.c:10 and */
                                    /*      the paired search (Battle_SelectPairedAiAbilitiesAndPositions.c:101) */
    u8 sourceTileX;                 /* 0x04 slot property 0x2e: BattleUnitAiRuntime.c:179; ScriptBuiltin_SetAiWorkingUnit.c:11, */
                                    /*      ScriptBuiltin_SetAiWorkingTileCoordinates.c:9, Battle_SelectPairedAiAbilitiesAndPositions.c:102 */
    u8 sourceTileY;                 /* 0x05 slot property 0x2f: BattleUnitAiRuntime.c:180; ScriptBuiltin_SetAiWorkingUnit.c:12 */
    u16 scoreRollScale;             /* 0x06 percent: BattleUnitAiRuntime.c:232, Battle_RollScaledAiActionScore.c:6 */
    u8 gridWidthTiles;              /* 0x08 BattleUnitAiRuntime.c:176, :80 */
    u8 gridHeightTiles;             /* 0x09 BattleUnitAiRuntime.c:177, :351 */
    union {
        u16 scriptFlags;            /* 0x0a whole: BattleUnitAiRuntime.c:284, :485, :508-509; */
                                    /*      Battle_BuildFilteredAiAbilityList.c:37, Battle_QueueAiAbilityAction.c:62, :67 */
        struct {
            u16 scriptWorkerStarted : 1;            /* bit 0 BattleUnitAiRuntime.c:485, :509 */
            u16 scriptWorkerComplete : 1;           /* bit 1 BattleUnitAiRuntime.c:289, :284, :508 */
            u16 secondAbilitySelectionEnabled : 1;  /* bit 2 ScriptBuiltin_SetAiSecondAbilitySelectionEnabled.c:10-12; */
                                                    /*      queues selection kind 9 (Battle_QueueAiAbilityAction.c:62-63) */
            u16 referenceComparisonCommandMode : 1; /* bit 3 ScriptBuiltin_SetAiReferenceComparisonCommandModeEnabled.c:10-12, */
                                                    /*      Battle_QueueAiAbilityAction.c:67 */
            u16 pairedAbilitySelection : 1;         /* bit 4 set ScriptBuiltin_SelectPairedAiAbilitiesAndPositions.c:20; */
                                                    /*      Battle_BuildFilteredAiAbilityList.c:37, Battle_BuildAiActionCandidatesForUnits.c:298 */
            u16 unk_0a_bits5 : 11;
        };
    };
    UnitAiProgramLoad programLoad;  /* 0x0c BattleUnitAiRuntime.c:236, :263-264 */
    void *unk_14;                   /* 0x14 freed by BattleUnitAiRuntime.c:267; no writer found */
    void *scriptProgram;            /* 0x18 BattleUnitAiRuntime.c:236, :266, :496 */
    void *scriptWorkerStack;        /* 0x1c 0x1700 bytes: BattleUnitAiRuntime.c:246-247, :268, :294 */
    struct ScriptVm *scriptVm;      /* 0x20 include/script_vm.h: BattleUnitAiRuntime.c:240, :265, :495-499 */
    union {                         /* 0x24 sort parameter, by sorter */
        u32 meanPrimaryResource;    /* 0x24 unit sort mode 3: UnitList_BuildFilteredSortedBattleUnits.c:60, :66, :76; */
                                    /*      read as s32 UnitSort_CompareAsEqualForMeanPrimaryResourceMode.c:13 */
        struct {
            u8 primarySortMode;     /* 0x24 Battle_SortAiPositionCandidates.c:9, Battle_CompareAiTileCandidatesByPrimaryMode.c:7 */
            u8 secondarySortMode;   /* 0x25 Battle_SortAiPositionCandidates.c:10, Battle_CompareAiTileCandidatesBySecondaryMode.c:7 */
        };
        struct {
            u8 distanceOriginTileX; /* 0x24 the source tile for grid sort modes 8, 9 (Array_SortGridIndicesByMode.c:51-52) or a */
                                    /*      target tile (Battle_FindReachableDestinationNearTile.c:16); */
                                    /*      Array_CompareGridIndicesByDistanceAscending.c:24, Array_CompareGridIndicesByManhattanDistance.c:28 */
            u8 distanceOriginTileY; /* 0x25 Array_SortGridIndicesByMode.c:53, Battle_FindReachableDestinationNearTile.c:17 */
        };
    };
    u32 filteredUnits[UNIT_AI_FILTERED_UNIT_COUNT]; /* 0x28 UnitList_BuildFilteredSortedBattleUnits.c:53, :81; */
                                    /*      UnitList_GetFilteredBattleUnitAtIndex.c:6, ScriptBuiltin_SelectAiAbilityTargetPosition.c:39 */
    s16 filteredUnitCount;          /* 0x70 UnitList_BuildFilteredSortedBattleUnits.c:86, UnitList_GetFilteredBattleUnitAtIndex.c:6 */
    u16 workingListBank;            /* 0x72 0 or 1: Battle_ToggleAiWorkingListBank.c:5-6; selects actionLists and abilityLists */
                                    /*      (Battle_GetCurrentAiActionList.c:5, Battle_GetCurrentAiAbilityList.c:5) */
    s32 tileListLevel;              /* 0x74 Battle_PushAiTileListLevel.c:5, Battle_PopAiTileListLevel.c:5; selects */
                                    /*      tileIndexLists (Battle_GetAiTargetTileIndexList.c:4) */
    u16 abilityEvaluationFlags;     /* 0x78 Battle_BuildUnitAiAbilityEvaluationRecords' u16 output (BattleUnitAiRuntime.c:489, */
                                    /*      Battle_BuildUnitAiAbilityEvaluationRecords.c:9, :16); Battle_GetAiAbilityEvaluationFlags.c:4 */
    u16 pairedAbilityCount;         /* 0x7a Battle_SelectPairedAiAbilitiesAndPositions.c:41, :46, :67 */
    u16 abilityCostBudget;          /* 0x7c unit property 0x1f (MP): BattleUnitAiRuntime.c:493; spent Battle_QueueAiAbilityAction.c:34-36; */
                                    /*      Battle_BuildFilteredAiAbilityList.c:27 */
    u16 programIndex;               /* 0x7e Battle_ResolveUnitAiProgramIndex's result: BattleUnitAiRuntime.c:235, :388, :404 */
    UnitAiTileIndexList tileIndexLists[UNIT_AI_TILE_INDEX_LIST_COUNT]; /* 0x80 Battle_GetAiTargetTileIndexList.c:4, */
                                    /*      Battle_FindReachableDestinationNearTile.c:18 */
    s32 positionCandidateCount;     /* 0x1084 Battle_AllocateAiPositionCandidate.c:5-9 (as u32), Battle_GetAiPositionCandidate.c:5 */
    UnitAiPositionCandidate positionCandidates[UNIT_AI_POSITION_CANDIDATE_COUNT]; /* 0x1088 Battle_AllocateAiPositionCandidate.c:10, */
                                    /*      Battle_SortAiPositionCandidates.c:11 */
    UnitAiPairedAbility pairedAbilities[UNIT_AI_PAIRED_ABILITY_COUNT]; /* 0x2088 Battle_SelectPairedAiAbilitiesAndPositions.c:47, :63, :92 */
    AiActionList actionLists[UNIT_AI_BANK_COUNT]; /* 0x20e8 stride sizeof(AiActionList): Battle_GetCurrentAiActionList.c:5 */
    UnitAiAbilityList abilityLists[UNIT_AI_BANK_COUNT]; /* 0xf8f8 Battle_GetCurrentAiAbilityList.c:5, Battle_GetListedAiAbilityValue.c:16 */
    u8 tileWorkspace[UNIT_AI_TILE_WORKSPACE_SIZE]; /* 0x10008 tile pairs; callers split it at +0x800 (0x10808: */
                                    /*      Battle_BuildAiAbilityOriginTileList.c:35-36, Battle_BuildAiAbilityCandidatesForUnitTarget.c:56-57), */
                                    /*      +0xc00 (Battle_BuildAiAbilityPositionCandidates.c:73-89) and +capacity * 2 */
                                    /*      (Battle_CollectAiAbilityTilesForUnitFootprint.c:22) */
    u32 controlFlags;               /* 0x11008 UNIT_AI_CONTROL_*: BattleUnitAiRuntime.c:178, :190-193; */
                                    /*      saved and restored Battle_SelectPairedAiAbilitiesAndPositions.c:68, :139 */
    UnitAiGridCell gridCells[1];    /* 0x1100c gridWidthTiles * gridHeightTiles cells, row-major (BattleUnitAiRuntime.c:80, :186) */
} UnitAiRuntime;
SYSTEM_DATA_ASSERT_SIZE(UnitAiRuntime, UNIT_AI_RUNTIME_SIZE);

/*
 * [0] the current runtime, [1] the one being initialized. Every access goes
 * through 0x02131168: relocs.txt has no load of 0x0213116c, so the +4 slot
 * is reached as base + 4 (BattleUnitAiRuntime.c:173, :249-250, :273-278).
 */
extern UnitAiRuntime *gBattleCurrentUnitAiRuntime[2];

#endif

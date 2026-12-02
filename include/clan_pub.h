#ifndef FFTA2_CLAN_PUB_H
#define FFTA2_CLAN_PUB_H

#include "menu_widget_kinds.h"

/*
 * The ov007 clan pub window and the records it keeps. Its entry header
 * (kind 0x17, ClanPubEntryHeader) is in menu_widget_kinds.h. File
 * references are src/ov007/ files unless the path says otherwise.
 *
 * ClanPubWindow (0x2e0): ClanPub_Create allocates it with
 * UiObj_Create(0, 0x2e0, ClanPub_HandleMessage, args) (ClanPubWindow.c:417);
 * that is above the 0xc0 pool slot, so it comes from heap 3
 * (src/main/UiObj_Create.c:16, :23), and UiObj_InitRecord zero-fills the
 * 0x2e0 bytes (src/main/UiObj_InitRecord.c:16). It is UiObj-based, not a
 * MenuWidgetObject: +0x7c is its state byte (ClanPub_SetState.c:206) and its
 * flag word is at +0xa8. sharedSubDisplayDrawTask at 0x2dc is the last field
 * (ClanPubWindow.c:347). The init message stores it in gClanPubWindow
 * (ClanPubWindow.c:348).
 *
 * The window's children (+0x2c0..+0x2cc) are widgets of other kinds, kept as
 * the u32 handles the matched code uses:
 *   entryHeader        kind 0x17 ClanPub_CreateEntryHeader (ClanPub_SetState.c:165)
 *   compositeMenu      kind 4    MenuWidget_CreateCompositeMenu (ClanPub_SetState.c:82;
 *                                0x104 bytes, MenuWidget_CreateCompositeMenu.c:22;
 *                                kind MenuWidget_HandleCompositeMenuMessage.c:55)
 *   contentLists       kind 6    ClanPub_CreatePresetContentLists (ClanPub_SetState.c:100)
 *                                -> MenuWidget_CreatePresetContentLists (ClanPub_CreatePresetContentLists.c:5)
 *                                -> UiObj_Create(0, 0x408, MenuWidget_HandleContentListsMessage, ...)
 *                                (MenuWidget_CreatePresetContentLists.c:29; kind
 *                                MenuWidget_HandleContentListsMessage.c:128). Both wrappers are
 *                                declared void; in the ROM the first is a tail call and the second
 *                                returns with UiObj_Create's r0 untouched (match.py asm of both).
 *   messageRequestHost kind 0x18 MenuWidget_CreateMessageRequestHost (ClanPubWindow.c:228;
 *                                0x8c bytes MenuWidget_CreateMessageRequestHost.c:14;
 *                                kind MenuWidget_HandleMessageRequestHostMessage.c:18)
 *   messageRequest (+0x2d0) is a UiWindow message request, not a widget
 *   (UiWindow_CreateMessageRequest, ClanPub_SetState.c:148; ClanPubWindow.c:119-123).
 *
 * The window keeps a working entry (0x20 at +0xac) and four entry records
 * (0x7c each at +0xcc; 0x1f0 = 4 * 0x7c is cleared and copied whole,
 * ClanPubWindow.c:330, :334, :441). ClanPubSnapshot (0x218, ClanPub_CopySnapshot
 * ClanPubWindow.c:437-441) is not a window sub-record: its first 8 bytes are
 * the selected entry index (from +0x83) and bit 4 of the flag word, and its
 * last 0x210 bytes are the window's +0xac..+0x2bc (working entry, entries),
 * copied in two calls. The init message copies them back (ClanPubWindow.c:331-339).
 *
 * Existing records: prefix +3 (indicatorCount) and +5 (firstSlotEvaluationCode)
 * are packed into the saved entry byte MenuWidgetSavedEntryRecord.evaluationSummary
 * (include/entry_state.h:38-40, ClanPub_ApplyEntryEvaluationResults.c:26-28), and
 * ClanPubEntryEvaluation.thresholds are compared with SaveMainBlock.byteCounters
 * (include/save_data.h:196-198, ClanPub_AreCappedThresholdsMet.c:8-17). Neither
 * header has a clan pub window, entry or snapshot record.
 *
 * Fields carry the file:line of a writer and a reader; unk_ fields have no
 * proven meaning. Flag words are s32 bitfields, as their readers use them.
 */

#define CLAN_PUB_WINDOW_SIZE 0x2e0
#define CLAN_PUB_ENTRY_COUNT 4                 /* 0x1f0 / 0x7c (ClanPubWindow.c:330) */
#define CLAN_PUB_ENTRY_SIZE 0x7c               /* stride ClanPubWindow.c:643, ClanPub_UpdateEntries.c:16 */
#define CLAN_PUB_ENTRY_PREFIX_SIZE 0x20        /* ClanPub_InitializeEntryPrefix.c:13 */
#define CLAN_PUB_SLOT_COUNT 6                  /* ClanPub_SetEntrySlots.c:28, :40 */
#define CLAN_PUB_SLOT_EVALUATION_SIZE 0xc      /* stride ClanPub_BuildEntrySlotEvaluations.c:65 */
#define CLAN_PUB_ENTRY_EVALUATION_SIZE 0x54    /* ClanPub_BuildEntrySlotEvaluations.c:42, ClanPub_UpdateEntryEvaluation.c:25 */
#define CLAN_PUB_ENTRY_EVALUATION_SUMMARY_SIZE 6 /* ClanPub_UpdateEntryEvaluation.c:30, ClanPub_BuildEntryEvaluationSummary.c:38 */

/*
 * An entry's first 0x20 bytes: the window's working entry and the head of each
 * entry record. ClanPub_CopyEntryPrefixes copies them into the entry previews
 * (ClanPubWindow.c:468), the same 0x20-byte layout as MenuWidgetContentPreviewEntry
 * (menu_widget_kinds.h).
 */
typedef struct ClanPubEntryPrefix {
    u16 entryId;                    /* 0x00 ClanPub_InitializeEntryPrefix.c:14; ClanPub_SetEntrySlots.c:20, */
                                    /*      ClanPub_ApplyEntrySlotAssociations.c:15 */
    u8 messageOffset;               /* 0x02 MenuWidget_GetEntryMessageOffset (ClanPub_InitializeEntryPrefix.c:15); */
                                    /*      entry header message (ClanPub_SetState.c:165) */
    u8 indicatorCount;              /* 0x03 entry definition indicatorCount (ClanPub_InitializeEntryPrefix.c:16); */
                                    /*      ClanPubWindow.c:561, ClanPub_ApplyEntryEvaluationResults.c:26 */
    u8 nonzeroSlotCount;            /* 0x04 ClanPub_SetEntrySlots.c:23, :33; ClanPub_GetAdjustedRosterCount.c:18, */
                                    /*      ClanPub_CopyEntrySlots.c:38 */
    u8 firstSlotEvaluationCode;     /* 0x05 slot 0's evaluation code (ClanPub_UpdateEntryEvaluation.c:28); */
                                    /*      ClanPub_ApplyEntryEvaluationResults.c:27 */
    u8 unk_06[2];                   /* 0x06 */
    u32 slotUnits[CLAN_PUB_SLOT_COUNT]; /* 0x08 ClanPub_SetEntrySlots.c:24, :31; ClanPub_CopyEntrySlots.c:33, */
                                    /*      lead slot ClanPub_RequestSelectedEntryUnitSelection.c:13-15 */
} ClanPubEntryPrefix;
SYSTEM_DATA_ASSERT_SIZE(ClanPubEntryPrefix, CLAN_PUB_ENTRY_PREFIX_SIZE);

/* One slot of ClanPubEntryEvaluation (ClanPub_BuildEntrySlotEvaluations.c:44-114). */
typedef struct ClanPubSlotEvaluation {
    u32 unit;                       /* 0x00 ClanPub_BuildEntrySlotEvaluations.c:44, :66; ClanPub_BuildEntryEvaluationSummary.c:59 */
    u32 leadEvaluationRatio;        /* 0x04 slot 0 only (ClanPub_BuildEntrySlotEvaluations.c:47) */
    u8 evaluationValue;             /* 0x08 ClanPub_BuildEntrySlotEvaluations.c:46, :71; :58, :88, :114; */
                                    /*      ClanPub_AreSlotThresholdsMet.c:9 */
    u8 leadComparisonByte;          /* 0x09 slot 0 only (ClanPub_BuildEntrySlotEvaluations.c:48); :76 */
    u8 memberComparisonByte;        /* 0x0a slots 1-5 (ClanPub_BuildEntrySlotEvaluations.c:70); :76 */
    u8 evaluationCode;              /* 0x0b 0-3 (ClanPub_BuildEntrySlotEvaluations.c:52-56, :72, :86, :112); weight index */
                                    /*      :58, :114, ClanPub_BuildEntryEvaluationSummary.c:63; ClanPubWindow.c:603 */
} ClanPubSlotEvaluation;
SYSTEM_DATA_ASSERT_SIZE(ClanPubSlotEvaluation, CLAN_PUB_SLOT_EVALUATION_SIZE);

/* ClanPub_BuildEntrySlotEvaluations' output (0x54 cleared, ClanPub_BuildEntrySlotEvaluations.c:42);
 * also a stack scratch in ClanPub_CopySlotEvaluationCodes (ClanPubWindow.c:592). */
typedef struct ClanPubEntryEvaluation {
    ClanPubSlotEvaluation slots[CLAN_PUB_SLOT_COUNT]; /* 0x00 */
    u8 contributorCount;            /* 0x48 ClanPub_BuildEntrySlotEvaluations.c:121; ClanPub_BuildEntryEvaluationSummary.c:61, :70 */
    u8 indicatorCount;              /* 0x49 entry definition indicatorCount (ClanPub_BuildEntrySlotEvaluations.c:122); */
                                    /*      ClanPub_BuildEntryEvaluationSummary.c:61 */
    u16 averageValue;               /* 0x4a ClanPub_BuildEntrySlotEvaluations.c:126; ClanPub_BuildEntryEvaluationSummary.c:39 */
    u16 thresholds[4];              /* 0x4c ClanPub_BuildEntryEvaluationThresholds.c:9-12 (ClanPub_BuildEntrySlotEvaluations.c:43); */
                                    /*      ClanPub_BuildEntrySlotEvaluations.c:49, ClanPub_BuildEntryEvaluationSummary.c:39 */
} ClanPubEntryEvaluation;
SYSTEM_DATA_ASSERT_SIZE(ClanPubEntryEvaluation, CLAN_PUB_ENTRY_EVALUATION_SIZE);

/* ClanPub_BuildEntryEvaluationSummary's output (6 bytes cleared, ClanPub_BuildEntryEvaluationSummary.c:38). */
typedef struct ClanPubEntryEvaluationSummary {
    u16 score;                      /* 0x00 ClanPub_BuildEntryEvaluationSummary.c:70-72; :77 */
    u8 thresholdResult;             /* 0x02 2 thresholds met, else 4 (ClanPub_BuildEntryEvaluationSummary.c:39); :83 */
    u8 rankResult;                  /* 0x03 0, or 2 / 4 against the rank threshold (ClanPub_BuildEntryEvaluationSummary.c:74-81); :85-100 */
    u8 resultCode;                  /* 0x04 ClanPub_BuildEntryEvaluationSummary.c:83-105; ClanPub_ApplyEntryEvaluationResults.c:28 */
    u8 unk_05;                      /* 0x05 */
} ClanPubEntryEvaluationSummary;
SYSTEM_DATA_ASSERT_SIZE(ClanPubEntryEvaluationSummary, CLAN_PUB_ENTRY_EVALUATION_SUMMARY_SIZE);

/* ClanPubWindow.entries[i] (stride 0x7c from +0xcc). */
typedef struct ClanPubEntry {
    ClanPubEntryPrefix prefix;      /* 0x00 ClanPub_InitializeEntryPrefix (ClanPub_UpdateEntries.c:16) */
    ClanPubEntryEvaluation evaluation; /* 0x20 ClanPub_UpdateEntryEvaluation.c:24-27 */
    ClanPubEntryEvaluationSummary evaluationSummary; /* 0x74 ClanPub_UpdateEntryEvaluation.c:30, :36; */
                                    /*      ClanPub_ApplyEntryEvaluationResults.c:28 (+0x78) */
    u8 unk_7a[2];                   /* 0x7a */
} ClanPubEntry;
SYSTEM_DATA_ASSERT_SIZE(ClanPubEntry, CLAN_PUB_ENTRY_SIZE);

/* ClanPubWindow +0xa8 */
typedef struct ClanPubWindowFlags {
    s32 entryDataPairLoadsStarted : 1; /* bit 0 ClanPub_PrepareSelectedEntryResourceLoads.c:17; ClanPubWindow.c:171, :385-387 */
    s32 alternateCloseResult : 1;   /* bit 1 ClanPubWindow.c:62; :188, :429 */
    s32 closed : 1;                 /* bit 2 ClanPubWindow.c:382; :426, :452 */
    s32 unitSelectionRetryPending : 1; /* bit 3 the lead unit request failed (ClanPub_RequestSelectedEntryUnitSelection.c:15-16); */
                                    /*       retried ClanPubWindow.c:364-366; cleared ClanPub_HandleUnitScrollInput.c:25 */
    s32 entryHeaderStage : 1;       /* bit 4 set with the entry header (ClanPub_SetState.c:165-166), cleared with the */
                                    /*       content lists (ClanPub_SetState.c:100-101); restored ClanPubWindow.c:335; */
                                    /*       saved :439; read :56 */
    s32 noRosterUnits : 1;          /* bit 5 set when ClanPub_GetAdjustedRosterCount(window, -1) is 0 (ClanPub_SetState.c:83-86); */
                                    /*       read: unit scroll input is ignored (ClanPub_HandleUnitScrollInput.c:9) and the */
                                    /*       unit strip's scrolling is left as it is (ClanPub_UpdateUnitStripScrollingEnabled.c:8); */
                                    /*       state 2 sets scene mode 0xc only when clear (ClanPubWindow.c:53-55); message kind 1 */
                                    /*       waits out delayCounter when set (:195-199); state 14 with a scene mode waits */
                                    /*       while clear (:250-254). The matched code called it scrollInputBlocked. */
    s32 evaluationConfirmed : 1;    /* bit 6 set after a 0 choice on event 1 (ClanPubWindow.c:131-132); applies the */
                                    /*       evaluation results ClanPubWindow.c:126-127; ClanPub_SetState.c:122 */
    s32 refreshWorkingEntryPending : 1; /* bit 7 ClanPubWindow.c:337; :569-572; ClanPub_SetState.c:162 */
    s32 entrySlotAssociationsApplied : 1; /* bit 8 set by ClanPub_ApplyCurrentEntrySlotAssociations (ClanPubWindow.c:508-509); */
                                    /*       ClanPubWindow.c:166 */
    s32 unk_a8_9 : 23;              /* bits 9-31 */
} ClanPubWindowFlags;

typedef struct ClanPubWindow {
    UiObj object;                   /* 0x00 ui_object.h */
    u8 state;                       /* 0x7c 1 at init (ClanPubWindow.c:341), ClanPub_SetState.c:206; ClanPubWindow.c:48, :518, :530, :544 */
    u8 pendingMessageKind;          /* 0x7d 1-3 (ClanPubWindow.c:70, :75, :182); :193, :238, ClanPub_SetState.c:177 */
    u8 eventKind;                   /* 0x7e content selection event kind (ClanPubWindow.c:90); :124, :153, ClanPub_SetState.c:120 */
    u8 delayCounter;                /* 0x7f ClanPubWindow.c:133, ClanPub_SetState.c:180; counted down ClanPubWindow.c:150-151, :209-210 */
    u16 entryId;                    /* 0x80 ClanPub_Create's first argument (ClanPubWindow.c:318), the flow's selected entry id */
                                    /*      (src/main/MenuWidgetCompositeListFlowRuntime.c:927); ClanPub_SetState.c:81, :124, */
                                    /*      ClanPub_ApplyEntryEvaluationResults.c:20; compared ClanPubWindow.c:462 */
    u8 entryCount;                  /* 0x82 entryGroup.entryCount (ClanPub_UpdateEntries.c:10); ClanPub_GetSelectedEntry.c:8 */
    u8 selectedEntryIndex;          /* 0x83 ClanPubWindow.c:98, :332, ClanPub_SetState.c:95-97; ClanPub_GetSelectedEntry.c:8-11 */
    u8 adjustedRosterCount;         /* 0x84 ClanPub_SetState.c:83; :84 */
    u8 unk_85[3];                   /* 0x85 */
    MenuWidgetEntryGroupSummary entryGroup; /* 0x88 MenuWidget_BuildEntryGroupSummary (ClanPubWindow.c:352) */
    s32 messageChoiceResult;        /* 0xa4 (s16) message 16 operand (ClanPubWindow.c:376), -1 on message 17 (:379); :131, :139 */
    union {
        u32 flagsWord;              /* 0xa8 cleared at init (ClanPubWindow.c:317) */
        ClanPubWindowFlags flags;
    };
    ClanPubEntryPrefix workingEntry; /* 0xac ClanPubWindow.c:329, :333, :571, ClanPub_SetState.c:163; */
                                    /*      ClanPub_SetEntrySlots.c:16, ClanPub_CopyEntrySlots.c:19 (entry index -1) */
    ClanPubEntry entries[CLAN_PUB_ENTRY_COUNT]; /* 0xcc ClanPubWindow.c:330, :334; ClanPub_GetSelectedEntry.c:11 */
    u32 requestedUnit;              /* 0x2bc ClanPub_RequestSelectedEntryUnitSelection.c:14; ClanPubWindow.c:365 */
    u32 entryHeader;                /* 0x2c0 kind 0x17, ClanPub_SetState.c:165; ClanPubWindow.c:176, :186 */
    u32 compositeMenu;              /* 0x2c4 kind 4, ClanPub_SetState.c:82; ClanPubWindow.c:50, :260 */
    u32 contentLists;               /* 0x2c8 kind 6, ClanPub_SetState.c:100; ClanPubWindow.c:66, :160 */
    u32 messageRequestHost;         /* 0x2cc kind 0x18, ClanPubWindow.c:228; :233 */
    u32 messageRequest;             /* 0x2d0 UiWindow message request (ClanPub_SetState.c:148); ClanPubWindow.c:116-123 */
    u32 resourceLoadHandle;         /* 0x2d4 ResourceLoad_Start (ClanPubWindow.c:340); :389, :494 */
    u32 subDisplayTransitionTask;   /* 0x2d8 Task_Create (ClanPubWindow.c:346); :391-393 */
    u32 sharedSubDisplayDrawTask;   /* 0x2dc Task_Create (ClanPubWindow.c:347); :395-397 */
} ClanPubWindow;
SYSTEM_DATA_ASSERT_SIZE(ClanPubWindow, CLAN_PUB_WINDOW_SIZE);

/* What ClanPub_CopySnapshot writes (ClanPubWindow.c:437-441) and the init message reads back (:331-339). */
typedef struct ClanPubSnapshot {
    u8 selectedEntryIndex;          /* 0x00 ClanPubWindow.c:438; :332 */
    u8 unk_01[3];                   /* 0x01 */
    s32 entryHeaderStage;           /* 0x04 flags.entryHeaderStage sign-extended (ClanPubWindow.c:439); :335 */
    ClanPubEntryPrefix workingEntry; /* 0x08 ClanPubWindow.c:440; :333 */
    ClanPubEntry entries[CLAN_PUB_ENTRY_COUNT]; /* 0x28 ClanPubWindow.c:441; :334 */
} ClanPubSnapshot;
SYSTEM_DATA_ASSERT_SIZE(ClanPubSnapshot, MENU_WIDGET_CLAN_PUB_SNAPSHOT_SIZE);


#endif

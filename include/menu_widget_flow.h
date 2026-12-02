#ifndef FFTA2_MENU_WIDGET_FLOW_H
#define FFTA2_MENU_WIDGET_FLOW_H

#include "ui_object.h"
#include "menu_widget_grid.h"

/*
 * The timed-entry flow: the main-module window that walks the menu entry
 * choice, list selection, composite menu and requirement-message states, its
 * shared flow data, and the records both hand to the ov007 widgets. File
 * references are src/main/ files unless the path says otherwise.
 *
 * MenuWidgetTimedEntryFlowWindow (0xe4): MenuWidget_CreateTimedEntryFlowIfAbsent
 * creates it with UiObj_Create(0, 0xe4, MenuWidget_HandleTimedEntryFlowMessage,
 * 0) (MenuWidgetTimedEntryFlowRuntime.c:845, spelled
 * sizeof(MenuWidgetTimedEntryFlowWindow) there; the ROM passes 0xe4); that is above the 0xc0 pool slot, so it comes from heap 3
 * (UiObj_Create.c:16, :23), and UiObj_InitRecord zero-fills the 0xe4 bytes
 * (UiObj_InitRecord.c:16). The init message stores it in
 * gMenuWidgetTimedEntryFlowState.window (MenuWidgetTimedEntryFlowRuntime.c:783); resourceLoadGroup at 0xe0
 * is the last field (MenuWidgetTimedEntryFlowRuntime.c:777).
 *
 * MenuWidgetTimedEntryFlowData (0x67c): MenuWidget_RunHostListOverlayTask
 * allocates it with Mem_AllocFromHeap(0, 0x67c, 5, 1), zero-fills 0x67c bytes
 * and copies a 0xc-byte template over its head (MenuWidgetTimedEntryFlowRuntime.c:909-911,
 * spelled sizeof(MenuWidgetTimedEntryFlowData) and
 * MENU_WIDGET_TIMED_ENTRY_FLOW_DATA_TEMPLATE_SIZE there); it lives in
 * gMenuWidgetTimedEntryFlowState.data until the overlay task frees it
 * (MenuWidgetTimedEntryFlowRuntime.c:934).
 *
 * The sub-records are filled by ov007 code and have their own size proofs:
 * MenuWidgetPackedChoiceTable (0x20, MenuWidget_BuildPackedChoiceAvailabilityList),
 * MenuWidgetEntryGroupDisplayData (0x20, MenuWidget_BuildEntryGroupDisplayData),
 * MenuWidgetListSelectionWorkspace (0x428, the list selection host) and
 * MenuWidgetListSelectionSnapshot (0x1e, MenuWidget_CopyListSelectionSnapshot).
 *
 * The grid content flow (MenuWidgetCompositeListFlowRuntime.c) is the
 * sibling flow with the same sub-records. MenuWidgetGridContentFlowController
 * (0xa8): MenuWidget_CreateGridContentFlowIfAbsent creates it with
 * UiObj_Create(0, 0xa8, MenuWidget_HandleGridContentFlowMessage, 0)
 * (MenuWidgetCompositeListFlowRuntime.c:793, spelled
 * sizeof(MenuWidgetGridContentFlowController) there; the ROM passes 0xa8),
 * zero-filled by UiObj_InitRecord
 * (UiObj_InitRecord.c:16); resourceLoadRequest at 0xa4 is its last field
 * (MenuWidgetCompositeListFlowRuntime.c:739). MenuWidgetGridContentFlowModel
 * (0x688): MenuWidget_RunCompositeListOverlayTask allocates it with
 * Mem_AllocFromHeap(0, 0x688, 5, 1), zero-fills 0x688 bytes and copies a
 * 10-byte template over its head (MenuWidgetCompositeListFlowRuntime.c:864-866,
 * spelled sizeof(MenuWidgetGridContentFlowModel) and
 * MENU_WIDGET_GRID_CONTENT_FLOW_MODEL_TEMPLATE_SIZE there).
 * It keeps the list selection workspace at +0xc and the snapshot at +0x436
 * as the timed-entry flow data does
 * (MenuWidgetCompositeListFlowRuntime.c:278, :511), and the entry grid's
 * selection and scroll at +0x460.
 *
 * Fields carry the file:line of a reader or writer; unk_ fields have no
 * proven meaning. Flag words are s32 bitfields, as their readers use them.
 */

#define MENU_WIDGET_PACKED_CHOICE_RECORD_SIZE 6
#define MENU_WIDGET_PACKED_CHOICE_COUNT 5
#define MENU_WIDGET_PACKED_CHOICE_TABLE_SIZE 0x20
#define MENU_WIDGET_ENTRY_GROUP_DISPLAY_DATA_SIZE 0x20
#define MENU_WIDGET_LIST_SELECTION_RECORD_SIZE 0xc
#define MENU_WIDGET_LIST_SELECTION_RECORD_COUNT 3
#define MENU_WIDGET_LIST_SELECTION_WORKSPACE_SIZE 0x428
#define MENU_WIDGET_LIST_SELECTION_SNAPSHOT_SIZE 0x1e
#define MENU_WIDGET_CLAN_PUB_SNAPSHOT_SIZE 0x218
#define MENU_WIDGET_TIMED_ENTRY_FLOW_WINDOW_SIZE 0xe4
#define MENU_WIDGET_TIMED_ENTRY_FLOW_DATA_SIZE 0x67c
#define MENU_WIDGET_TIMED_ENTRY_FLOW_DATA_TEMPLATE_SIZE 0xc
#define MENU_WIDGET_GRID_CONTENT_CHOICE_COUNT 7
#define MENU_WIDGET_GRID_CONTENT_CHOICE_LIST_SIZE 0x10
#define MENU_WIDGET_GRID_CONTENT_FLOW_CONTROLLER_SIZE 0xa8
#define MENU_WIDGET_GRID_CONTENT_FLOW_MODEL_SIZE 0x688
#define MENU_WIDGET_GRID_CONTENT_FLOW_MODEL_TEMPLATE_SIZE 10

/* MenuWidgetGridContentFlowController.flowState once the flow has finished:
 * MenuWidget_GetGridContentFlowStatus returns flowResultCode only then
 * (MenuWidgetCompositeListFlowRuntime.c:800-801). */
#define MENU_WIDGET_GRID_CONTENT_FLOW_STATE_DONE 0x17

/* MenuWidgetTimedEntryFlowWindow.flowState once the flow has finished:
 * MenuWidget_GetTimedEntryFlowStatus returns exitStatus only then (MenuWidgetTimedEntryFlowRuntime.c:852-853). */
#define MENU_WIDGET_TIMED_ENTRY_FLOW_STATE_DONE 0x19

/*
 * One choice of the packed choice table, written by
 * MenuWidget_BuildPackedChoiceAvailabilityRecord (src/ov007/
 * MenuWidget_BuildPackedChoiceAvailabilityRecord.c:27-30).
 */
typedef struct MenuWidgetPackedChoiceRecord {
    u8 choiceEnabled : 1;           /* 0x00 MenuWidget_BuildPackedChoiceAvailabilityRecord.c:27, :37; MenuWidgetTimedEntryFlowRuntime.c:181 */
    u8 choiceType : 7;              /*      MenuWidget_BuildPackedChoiceAvailabilityRecord.c:28; MenuWidgetTimedEntryFlowRuntime.c:182; */
                                    /*      src/ov007/MenuWidget_FindPackedChoiceType.c:15-16 */
    u8 choiceKey;                   /* 0x01 MenuWidget_BuildPackedChoiceAvailabilityRecord.c:29; */
                                    /*      src/ov007/MenuWidget_FindPackedChoiceTypeByKey.c:15 */
    u16 timedMessageId;             /* 0x02 MenuWidget_BuildPackedChoiceAvailabilityRecord.c:36; */
                                    /*      returned by src/ov007/MenuWidget_GetPackedChoiceCodeByType.c:11 */
    u16 referencedEntryId;          /* 0x04 0xffff unless one entry is referenced (MenuWidget_BuildPackedChoiceAvailabilityRecord.c:30) */
} MenuWidgetPackedChoiceRecord;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetPackedChoiceRecord, MENU_WIDGET_PACKED_CHOICE_RECORD_SIZE);

/*
 * The available choices, filled by MenuWidget_BuildPackedChoiceAvailabilityList
 * (src/ov007/MenuWidget_BuildPackedChoiceAvailabilityList.c:9-20): records
 * start at +2 and one is added per choice type for which the record builder
 * returns nonzero, at most 5 (MenuWidget_BuildPackedChoiceAvailabilityList.c:20).
 */
typedef struct MenuWidgetPackedChoiceTable {
    u8 choiceCount;                 /* 0x00 MenuWidget_BuildPackedChoiceAvailabilityList.c:12, :16; read volatile */
                                    /*      (src/ov007/MenuWidget_FindPackedChoiceType.c:22, MenuWidgetTimedEntryFlowRuntime.c:187) */
    u8 unk_01;                      /* 0x01 */
    MenuWidgetPackedChoiceRecord choices[MENU_WIDGET_PACKED_CHOICE_COUNT]; /* 0x02 MenuWidget_BuildPackedChoiceAvailabilityList.c:9, :15 */
} MenuWidgetPackedChoiceTable;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetPackedChoiceTable, MENU_WIDGET_PACKED_CHOICE_TABLE_SIZE);

/* One required item (src/ov007/MenuWidget_BuildEntryGroupDisplayData.c:52-53). */
typedef struct MenuWidgetEntryItemRequirement {
    u16 itemId;                     /* 0x00 MenuWidget_BuildEntryGroupDisplayData.c:52; Inventory_AdjustQuantity argument (MenuWidgetTimedEntryFlowRuntime.c:639) */
    u8 requiredCount;               /* 0x02 MenuWidget_BuildEntryGroupDisplayData.c:53; MenuWidgetTimedEntryFlowRuntime.c:639, :652 */
    u8 unk_03;                      /* 0x03 */
} MenuWidgetEntryItemRequirement;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetEntryItemRequirement, 4);

/* One saved-value threshold (src/ov007/MenuWidget_BuildEntryGroupDisplayData.c:64-65). */
typedef struct MenuWidgetEntryValueRequirement {
    u8 savedValueIndex;             /* 0x00 MenuWidget_BuildEntryGroupDisplayData.c:64, :109 */
    u8 requiredValue;               /* 0x01 MenuWidget_BuildEntryGroupDisplayData.c:65, :101 */
} MenuWidgetEntryValueRequirement;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetEntryValueRequirement, 2);

/*
 * A menu entry's requirements, built on the stack by
 * MenuWidget_BuildEntryGroupDisplayData (src/ov007/
 * MenuWidget_BuildEntryGroupDisplayData.c:41-76, 0x20 bytes cleared at
 * MenuWidget_BuildEntryGroupDisplayData.c:41) and copied out whole
 * (MenuWidget_BuildEntryGroupDisplayData.c:115, 0x20 bytes).
 */
typedef struct MenuWidgetEntryGroupDisplayData {
    u8 usesChargeAmount;            /* 0x00 entry type 4 (MenuWidget_BuildEntryGroupDisplayData.c:42); compared with the */
                                    /*      charge amount instead of gil (MenuWidget_BuildEntryGroupDisplayData.c:81); MenuWidgetTimedEntryFlowRuntime.c:293, :297 */
    u8 unk_01[3];                   /* 0x01 */
    s32 requiredAmount;             /* 0x04 MenuWidget_BuildEntryGroupDisplayData.c:43, -1 once met (MenuWidget_BuildEntryGroupDisplayData.c:82); MenuWidgetTimedEntryFlowRuntime.c:290, :629 */
    u8 itemRequirementCount;        /* 0x08 MenuWidget_BuildEntryGroupDisplayData.c:44, :94; MenuWidgetTimedEntryFlowRuntime.c:293, :642, :706 */
    u8 unk_09;                      /* 0x09 */
    MenuWidgetEntryItemRequirement itemRequirements[2]; /* 0x0a MenuWidget_BuildEntryGroupDisplayData.c:52-53 */
    u8 valueRequirementCount;       /* 0x12 MenuWidget_BuildEntryGroupDisplayData.c:66, :112; MenuWidgetTimedEntryFlowRuntime.c:309 */
    MenuWidgetEntryValueRequirement valueRequirements[4]; /* 0x13 MenuWidget_BuildEntryGroupDisplayData.c:64-65 */
    u8 evaluationGroupCount;        /* 0x1b MenuWidget_BuildEntryGroupDisplayData.c:76 */
    u8 evaluationGroupIds[2];       /* 0x1c the entry's evaluationGroupIds (MenuWidget_BuildEntryGroupDisplayData.c:71-75) */
    u8 unk_1e[2];                   /* 0x1e */
} MenuWidgetEntryGroupDisplayData;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetEntryGroupDisplayData, MENU_WIDGET_ENTRY_GROUP_DISPLAY_DATA_SIZE);

/*
 * One list of the list selection host. Readers: src/ov007/
 * MenuWidget_CopyListSelectionSnapshot.c:19-32 and
 * MenuWidget_RefreshListSelectionRecords.c:28-74.
 */
typedef struct MenuWidgetListSelectionRecord {
    u8 contentSelector;             /* 0x00 returned as the result detail code (src/ov007/MenuWidget_TryGetListSelectionResult.c:19) */
                                    /*      for a list selection host (MenuWidget_TryReadContentSelectionResult.c:16-17), */
                                    /*      which the flow stores as its contentSelector (MenuWidgetTimedEntryFlowRuntime.c:528); */
                                    /*      MenuWidget_CopyListSelectionSnapshot.c:20 */
    u8 selectionRowOffset;          /* 0x01 selectedIndex - firstVisibleIndex (MenuWidget_RefreshListSelectionRecords.c:74, MenuWidgetTimedEntryFlowRuntime.c:436); */
                                    /*      MenuWidget_CopyListSelectionSnapshot.c:22 */
    u16 valueCount;                 /* 0x02 MenuWidget_RefreshListSelectionRecords.c:67-70; MenuWidgetTimedEntryFlowRuntime.c:400, :410 */
    u16 firstVisibleIndex;          /* 0x04 MenuWidget_RefreshListSelectionRecords.c:68-72; MenuWidget_CopyListSelectionSnapshot.c:21 */
    u16 selectedIndex;              /* 0x06 MenuWidget_CopyListSelectionSnapshot.c:27; MenuWidgetTimedEntryFlowRuntime.c:398-419 */
    void *values;                   /* 0x08 u8 or u16 values by list preset (MenuWidget_CopyListSelectionSnapshot.c:23-32, MenuWidgetTimedEntryFlowRuntime.c:426-434) */
} MenuWidgetListSelectionRecord;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetListSelectionRecord, MENU_WIDGET_LIST_SELECTION_RECORD_SIZE);

/*
 * The list selection host's workspace, passed to
 * MenuWidget_CreateListSelectionHost (MenuWidgetTimedEntryFlowRuntime.c:263) and stored by the host
 * (src/ov007/MenuWidget_HandleListSelectionMessage.c:74), which clears 0x428
 * bytes of it (MenuWidget_HandleListSelectionMessage.c:79).
 */
typedef struct MenuWidgetListSelectionWorkspace {
    u8 recordCount;                 /* 0x00 MenuWidget_HandleListSelectionMessage.c:96; MenuWidget_CopyListSelectionSnapshot.c:14; MenuWidgetTimedEntryFlowRuntime.c:196 */
    u8 selectedRecordIndex;         /* 0x01 MenuWidget_HandleListSelectionMessage.c:194-214; MenuWidget_CopyListSelectionSnapshot.c:39; MenuWidgetTimedEntryFlowRuntime.c:206 */
    u8 unk_02[0x402];               /* 0x02 */
    MenuWidgetListSelectionRecord records[MENU_WIDGET_LIST_SELECTION_RECORD_COUNT]; /* 0x404 MenuWidget_CopyListSelectionSnapshot.c:19-20 */
} MenuWidgetListSelectionWorkspace;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetListSelectionWorkspace, MENU_WIDGET_LIST_SELECTION_WORKSPACE_SIZE);

/* One list's state in a snapshot (src/ov007/MenuWidget_CopyListSelectionSnapshot.c:20-32). */
typedef struct MenuWidgetListSelectionSnapshotRow {
    u16 contentSelector;            /* 0x00 MenuWidget_CopyListSelectionSnapshot.c:20 */
    u16 firstVisibleIndex;          /* 0x02 MenuWidget_CopyListSelectionSnapshot.c:21; MenuWidgetTimedEntryFlowRuntime.c:591 */
    u16 selectedValue;              /* 0x04 MenuWidget_CopyListSelectionSnapshot.c:27, :32; MenuWidgetTimedEntryFlowRuntime.c:592 */
    u16 selectionRowOffset;         /* 0x06 MenuWidget_CopyListSelectionSnapshot.c:22; MenuWidgetTimedEntryFlowRuntime.c:593 */
} MenuWidgetListSelectionSnapshotRow;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetListSelectionSnapshotRow, 8);

/*
 * The list selection state MenuWidget_CopyListSelectionSnapshot copies out,
 * 0x1e bytes cleared first (src/ov007/MenuWidget_CopyListSelectionSnapshot.c:11).
 */
typedef struct MenuWidgetListSelectionSnapshot {
    u16 selectedContentSelector;    /* 0x00 MenuWidget_CopyListSelectionSnapshot.c:40 */
    u16 selectedRecordIndex;        /* 0x02 MenuWidget_CopyListSelectionSnapshot.c:39; MenuWidgetTimedEntryFlowRuntime.c:590 */
    u16 recordCount;                /* 0x04 MenuWidget_CopyListSelectionSnapshot.c:14 */
    MenuWidgetListSelectionSnapshotRow rows[MENU_WIDGET_LIST_SELECTION_RECORD_COUNT]; /* 0x06 */
} MenuWidgetListSelectionSnapshot;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetListSelectionSnapshot, MENU_WIDGET_LIST_SELECTION_SNAPSHOT_SIZE);

/* MenuWidgetTimedEntryFlowWindow +0x84, cleared at init (MenuWidgetTimedEntryFlowRuntime.c:770) */
typedef struct MenuWidgetTimedEntryFlowFlags {
    s32 requiredAmountApplied : 1;  /* bit 0 MenuWidgetTimedEntryFlowRuntime.c:619, :628-630 */
    s32 itemRequirementsApplied : 1; /* bit 1 MenuWidgetTimedEntryFlowRuntime.c:620, :634-643, :647-656 */
    s32 exitRequested : 1;          /* bit 2 set MenuWidgetTimedEntryFlowRuntime.c:373; enters state 23, which ends the flow (MenuWidgetTimedEntryFlowRuntime.c:694, :731, :753) */
    s32 listSelectionSteppingEnabled : 1; /* bit 3 MenuWidget_CanStepHostListSelection result (MenuWidgetTimedEntryFlowRuntime.c:271, :273); MenuWidgetTimedEntryFlowRuntime.c:393 */
    s32 compositeRefreshPending : 1; /* bit 4 MenuWidgetTimedEntryFlowRuntime.c:552-555, :585 */
    s32 screenFadeWaitPending : 1;  /* bit 5 MenuWidgetTimedEntryFlowRuntime.c:335, :749-751 */
    s32 unk_84_6 : 26;              /* bits 6-31 */
} MenuWidgetTimedEntryFlowFlags;

typedef struct MenuWidgetTimedEntryFlowWindow {
    UiObj object;                   /* 0x00 ui_object.h; handler MenuWidget_HandleTimedEntryFlowMessage (MenuWidgetTimedEntryFlowRuntime.c:845) */
    u8 flowState;                   /* 0x7c 1 at init (MenuWidgetTimedEntryFlowRuntime.c:778); MenuWidget_EnterTimedEntryFlowState sets it (MenuWidgetTimedEntryFlowRuntime.c:340); */
                                    /*      MENU_WIDGET_TIMED_ENTRY_FLOW_STATE_DONE when finished (MenuWidgetTimedEntryFlowRuntime.c:852) */
    u8 waitCountdown;               /* 0x7d 0x1e (MenuWidgetTimedEntryFlowRuntime.c:663); counted down MenuWidgetTimedEntryFlowRuntime.c:678-679 */
    u8 requirementMessageMode;      /* 0x7e MenuWidgetTimedEntryFlowRuntime.c:312-314; MenuWidgetTimedEntryFlowRuntime.c:691, :728 */
    u8 messageActionCode;           /* 0x7f the timed message's result detail code (MenuWidgetTimedEntryFlowRuntime.c:660-661); MenuWidgetTimedEntryFlowRuntime.c:670, :702 */
    u8 entryDeficitCode;            /* 0x80 MenuWidget_BuildEntryGroupDisplayData result (MenuWidgetTimedEntryFlowRuntime.c:283); MenuWidgetTimedEntryFlowRuntime.c:288, :362 */
    u8 exitStatus;                  /* 0x81 0 at init (MenuWidgetTimedEntryFlowRuntime.c:768), 1 (MenuWidgetTimedEntryFlowRuntime.c:609); returned by MenuWidget_GetTimedEntryFlowStatus (MenuWidgetTimedEntryFlowRuntime.c:853) */
    u8 messageResumeMode;           /* 0x82 0 at init (MenuWidgetTimedEntryFlowRuntime.c:769); MenuWidgetTimedEntryFlowRuntime.c:454, :523; MenuWidgetTimedEntryFlowRuntime.c:228, :464 */
    u8 unk_83;                      /* 0x83 */
    union {
        u32 flagsWord;              /* 0x84 cleared at init (MenuWidgetTimedEntryFlowRuntime.c:770) */
        MenuWidgetTimedEntryFlowFlags flags;
    };
    MenuWidgetPackedChoiceTable packedChoices; /* 0x88 MenuWidget_BuildPackedChoiceAvailabilityList (MenuWidgetTimedEntryFlowRuntime.c:175); MenuWidgetTimedEntryFlowRuntime.c:181-187, :241, :483 */
    MenuWidgetEntryGroupDisplayData entryRequirements; /* 0xa8 MenuWidget_BuildEntryGroupDisplayData (MenuWidgetTimedEntryFlowRuntime.c:283, :285); */
                                    /*      Text_SetEntryDetailSubstitutions (MenuWidgetTimedEntryFlowRuntime.c:286) */
    void *timedMessageHost;         /* 0xc8 MenuWidget_CreateTimedMessageHost (MenuWidgetTimedEntryFlowRuntime.c:223, :251, :317); destroyed MenuWidgetTimedEntryFlowRuntime.c:816 */
    void *packedChoiceHost;         /* 0xcc MenuWidget_CreatePackedChoiceHost (MenuWidgetTimedEntryFlowRuntime.c:241, :255); destroyed MenuWidgetTimedEntryFlowRuntime.c:820 */
    void *listSelectionHost;        /* 0xd0 MenuWidget_CreateListSelectionHost (MenuWidgetTimedEntryFlowRuntime.c:263); dismissed MenuWidgetTimedEntryFlowRuntime.c:824 */
    void *compositeMenu;            /* 0xd4 MenuWidget_CreateCompositeMenu (MenuWidgetTimedEntryFlowRuntime.c:274); dismissed MenuWidgetTimedEntryFlowRuntime.c:828 */
    void *messageRequestHost;       /* 0xd8 MenuWidget_CreateMessageRequestHost (MenuWidgetTimedEntryFlowRuntime.c:237); MenuWidgetTimedEntryFlowRuntime.c:462 */
    void *messageRequest;           /* 0xdc UiWindow_CreateMessageRequest (MenuWidgetTimedEntryFlowRuntime.c:723); destroyed MenuWidgetTimedEntryFlowRuntime.c:674-676 */
    u32 resourceLoadGroup;          /* 0xe0 ResourceLoad_Start (MenuWidgetTimedEntryFlowRuntime.c:777); MenuWidgetTimedEntryFlowRuntime.c:831, :865 */
} MenuWidgetTimedEntryFlowWindow;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetTimedEntryFlowWindow, MENU_WIDGET_TIMED_ENTRY_FLOW_WINDOW_SIZE);

typedef struct MenuWidgetTimedEntryFlowData {
    u8 choiceType;                  /* 0x00 MenuWidgetTimedEntryFlowRuntime.c:177, :452, :482, :505; MenuWidgetTimedEntryFlowRuntime.c:165, :176 */
    u8 resolvedChoiceType;          /* 0x01 MenuWidget_FindPackedChoiceType result (MenuWidgetTimedEntryFlowRuntime.c:483); MenuWidgetTimedEntryFlowRuntime.c:263, :395, :425 */
    u8 contentSelector;             /* 0x02 MenuWidgetTimedEntryFlowRuntime.c:490-498, :528, :562; MenuWidgetTimedEntryFlowRuntime.c:197, :274 */
    u8 contentResultCode;           /* 0x03 MenuWidgetTimedEntryFlowRuntime.c:527, :560; MenuWidgetTimedEntryFlowRuntime.c:284, :360, :542 */
    u16 selectedValue;              /* 0x04 MenuWidgetTimedEntryFlowRuntime.c:486, :529, :563; MenuWidgetTimedEntryFlowRuntime.c:274, :786, :948 */
    u8 hostListViews[6];            /* 0x06 by packed choice type (MenuWidgetTimedEntryFlowRuntime.c:875, :885) */
    MenuWidgetListSelectionWorkspace listSelection; /* 0x0c MenuWidget_CreateListSelectionHost argument (MenuWidgetTimedEntryFlowRuntime.c:263); MenuWidgetTimedEntryFlowRuntime.c:196, :206 */
    u8 clanPubCloseStatus;          /* 0x434 ClanPub_GetCloseStatus (MenuWidgetTimedEntryFlowRuntime.c:978); MenuWidgetTimedEntryFlowRuntime.c:985 */
    u8 detailMessageOffset;         /* 0x435 the entry definition's detailMessageOffset (MenuWidgetTimedEntryFlowRuntime.c:949); MenuWidgetTimedEntryFlowRuntime.c:960 */
    MenuWidgetListSelectionSnapshot listSelectionSnapshotStorage; /* 0x436 MenuWidget_CopyListSelectionSnapshot (MenuWidgetTimedEntryFlowRuntime.c:530) */
    MenuWidgetListSelectionSnapshot *listSelectionSnapshot; /* 0x454 the storage or 0 (MenuWidgetTimedEntryFlowRuntime.c:532, :534); MenuWidgetTimedEntryFlowRuntime.c:263, :587 */
    u16 compositePageSelectionStorage; /* 0x458 MenuWidget_TryCopyCompositePageSelection clears and fills 2 bytes */
                                    /*       (src/ov007/MenuWidget_TryCopyCompositePageSelection.c:6-8; MenuWidgetTimedEntryFlowRuntime.c:564) */
    u8 unk_45a[2];                  /* 0x45a */
    u32 compositePageSelection;     /* 0x45c address of the storage or 0 (MenuWidgetTimedEntryFlowRuntime.c:566, :569, :802); MenuWidgetTimedEntryFlowRuntime.c:274 */
    u8 clanPubSnapshot[MENU_WIDGET_CLAN_PUB_SNAPSHOT_SIZE]; /* 0x460 ClanPub_CopySnapshot fills 0x218 bytes */
                                    /*       (src/ov007/ClanPubWindow.c:437; MenuWidgetTimedEntryFlowRuntime.c:980) */
    u32 clanPubSnapshotAddress;     /* 0x678 address of the snapshot or 0 (MenuWidgetTimedEntryFlowRuntime.c:986, :996); ClanPub_Create (MenuWidgetTimedEntryFlowRuntime.c:975) */
} MenuWidgetTimedEntryFlowData;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetTimedEntryFlowData, MENU_WIDGET_TIMED_ENTRY_FLOW_DATA_SIZE);

/* One choice of the grid content choice list (MenuWidget_BuildGridContentChoiceAvailability.c:44-46, :86). */
typedef struct MenuWidgetGridContentChoice {
    u8 enabled;                     /* 0x00 MenuWidget_BuildGridContentChoiceAvailability.c:45, :50 */
    u8 choiceTypeCode;              /* 0x01 MenuWidget_BuildGridContentChoiceAvailability.c:86 */
} MenuWidgetGridContentChoice;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetGridContentChoice, 2);

/*
 * The grid content choices, one per type code (7, MenuWidget_BuildGridContentChoiceAvailability.c:90),
 * built by MenuWidget_BuildGridContentChoiceAvailability
 * (MenuWidget_BuildGridContentChoiceAvailability.c:38-90) and passed to the value choice host
 * (MenuWidgetCompositeListFlowRuntime.c:265-266). 0x10 is the controller's gap from 0x84 to 0x94.
 */
typedef struct MenuWidgetGridContentChoiceList {
    u8 choiceCount;                 /* 0x00 MenuWidget_BuildGridContentChoiceAvailability.c:38, :87 */
    MenuWidgetGridContentChoice choices[MENU_WIDGET_GRID_CONTENT_CHOICE_COUNT]; /* 0x01 MenuWidget_BuildGridContentChoiceAvailability.c:39, :44 */
    u8 unk_0f;                      /* 0x0f */
} MenuWidgetGridContentChoiceList;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetGridContentChoiceList, MENU_WIDGET_GRID_CONTENT_CHOICE_LIST_SIZE);

/* MenuWidgetGridContentFlowController +0x80, cleared at init (MenuWidgetCompositeListFlowRuntime.c:734) */
typedef struct MenuWidgetGridContentFlowFlags {
    s32 choiceExitFadePending : 1;  /* bit 0 MenuWidgetCompositeListFlowRuntime.c:473; MenuWidgetCompositeListFlowRuntime.c:366, :681-683 */
    s32 compositeRefreshPending : 1; /* bit 1 MenuWidgetCompositeListFlowRuntime.c:430, :601; MenuWidgetCompositeListFlowRuntime.c:418-421, :574-577 */
    s32 unk_80_2 : 30;              /* bits 2-31 */
} MenuWidgetGridContentFlowFlags;

typedef struct MenuWidgetGridContentFlowController {
    UiObj object;                   /* 0x00 ui_object.h; handler MenuWidget_HandleGridContentFlowMessage (MenuWidgetCompositeListFlowRuntime.c:793) */
    u8 flowState;                   /* 0x7c 1 at init (MenuWidgetCompositeListFlowRuntime.c:740), MenuWidgetCompositeListFlowRuntime.c:376; MenuWidgetCompositeListFlowRuntime.c:261, :461, :800 */
    u8 flowResultCode;              /* 0x7d 0 at init (MenuWidgetCompositeListFlowRuntime.c:733), MenuWidgetCompositeListFlowRuntime.c:410, :472, :587; MenuWidgetCompositeListFlowRuntime.c:368, :630, :801 */
    u8 unk_7e[2];                   /* 0x7e */
    union {
        u32 flagsWord;              /* 0x80 MenuWidgetCompositeListFlowRuntime.c:734 */
        MenuWidgetGridContentFlowFlags flags;
    };
    MenuWidgetGridContentChoiceList choices; /* 0x84 MenuWidgetCompositeListFlowRuntime.c:265-266 */
    s32 choiceHost;                 /* 0x94 MenuWidget_CreateValueChoiceHost (MenuWidgetCompositeListFlowRuntime.c:266); MenuWidgetCompositeListFlowRuntime.c:487, :769-771 */
    s32 selectionHost;              /* 0x98 MenuWidgetCompositeListFlowRuntime.c:278, :281, :285; MenuWidgetCompositeListFlowRuntime.c:535, :544, :548 */
    s32 compositeMenu;              /* 0x9c MenuWidget_CreateCompositeMenu (MenuWidgetCompositeListFlowRuntime.c:319, :325); MenuWidgetCompositeListFlowRuntime.c:628 */
    s32 entryGrid;                  /* 0xa0 MenuWidget_CreateEntryGrid (MenuWidgetCompositeListFlowRuntime.c:348, :354); MenuWidgetCompositeListFlowRuntime.c:677 */
    s32 resourceLoadRequest;        /* 0xa4 ResourceLoad_Start (MenuWidgetCompositeListFlowRuntime.c:739); MenuWidgetCompositeListFlowRuntime.c:781, :813 */
} MenuWidgetGridContentFlowController;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetGridContentFlowController, MENU_WIDGET_GRID_CONTENT_FLOW_CONTROLLER_SIZE);

typedef struct MenuWidgetGridContentFlowModel {
    u8 choiceValue;                 /* 0x00 MenuWidgetCompositeListFlowRuntime.c:467, :482, :869; MenuWidgetCompositeListFlowRuntime.c:132, :266, :755 */
    u8 contentFlowKind;             /* 0x01 by choice value (MenuWidgetCompositeListFlowRuntime.c:468); MenuWidgetCompositeListFlowRuntime.c:275 */
    u8 listPreset;                  /* 0x02 MenuWidgetCompositeListFlowRuntime.c:277, :284; MenuWidgetCompositeListFlowRuntime.c:158, :188, :278 */
    u8 selectedContentCode;         /* 0x03 MenuWidgetCompositeListFlowRuntime.c:404, :509; MenuWidgetCompositeListFlowRuntime.c:319, :600 */
    u8 selectionResultCode;         /* 0x04 MenuWidgetCompositeListFlowRuntime.c:403, :508; MenuWidgetCompositeListFlowRuntime.c:537 */
    u8 unk_05;                      /* 0x05 */
    u16 selectedEntryId;            /* 0x06 MenuWidgetCompositeListFlowRuntime.c:405, :510; MenuWidgetCompositeListFlowRuntime.c:319, :753, :890, :927 */
    u8 firstCompositeListView;      /* 0x08 MenuWidgetCompositeListFlowRuntime.c:832; MenuWidgetCompositeListFlowRuntime.c:820 */
    u8 secondCompositeListView;     /* 0x09 MenuWidgetCompositeListFlowRuntime.c:835; MenuWidgetCompositeListFlowRuntime.c:821 */
    u8 unk_0a[2];                   /* 0x0a */
    MenuWidgetListSelectionWorkspace listSelection; /* 0x0c MenuWidget_CreateListSelectionHost argument (MenuWidgetCompositeListFlowRuntime.c:278); MenuWidgetCompositeListFlowRuntime.c:137-138, :157 */
    u8 clanPubCloseStatus;          /* 0x434 ClanPub_GetCloseStatus (MenuWidgetCompositeListFlowRuntime.c:930); MenuWidgetCompositeListFlowRuntime.c:937 */
    u8 detailMessageOffset;         /* 0x435 MenuWidgetCompositeListFlowRuntime.c:890; MenuWidgetCompositeListFlowRuntime.c:916 */
    MenuWidgetListSelectionSnapshot listSelectionSnapshotStorage; /* 0x436 MenuWidget_CopyListSelectionSnapshot (MenuWidgetCompositeListFlowRuntime.c:511) */
    MenuWidgetListSelectionSnapshot *listSelectionSnapshot; /* 0x454 the storage or 0 (MenuWidgetCompositeListFlowRuntime.c:513, :515); MenuWidgetCompositeListFlowRuntime.c:278, :603 */
    u16 compositePageSelectionStorage; /* 0x458 MenuWidget_TryCopyCompositePageSelection (MenuWidgetCompositeListFlowRuntime.c:406, :584) */
    u8 unk_45a[2];                  /* 0x45a */
    s32 compositePageSelectionAddress; /* 0x45c address of the storage or 0 (MenuWidgetCompositeListFlowRuntime.c:408, :413); MenuWidgetCompositeListFlowRuntime.c:319 */
    MenuWidgetGridSelectionAndScroll gridSelectionAndScrollStorage; /* 0x460 MenuWidget_CopyGridSelectionAndScroll (MenuWidgetCompositeListFlowRuntime.c:654); */
                                    /*       menu_widget_grid.h */
    u8 unk_466[2];                  /* 0x466 */
    s32 gridSelectionAndScrollAddress; /* 0x468 address of the storage or 0 (MenuWidgetCompositeListFlowRuntime.c:656, :659); MenuWidgetCompositeListFlowRuntime.c:348, :354 */
    u8 clanPubSnapshot[MENU_WIDGET_CLAN_PUB_SNAPSHOT_SIZE]; /* 0x46c ClanPub_CopySnapshot (MenuWidgetCompositeListFlowRuntime.c:932) */
    void *clanPubSnapshotAddress;   /* 0x684 the snapshot or 0 (MenuWidgetCompositeListFlowRuntime.c:938, :947); ClanPub_Create (MenuWidgetCompositeListFlowRuntime.c:927) */
} MenuWidgetGridContentFlowModel;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetGridContentFlowModel, MENU_WIDGET_GRID_CONTENT_FLOW_MODEL_SIZE);

#endif

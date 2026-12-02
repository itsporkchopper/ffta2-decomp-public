#ifndef FFTA2_PARTY_MENU_H
#define FFTA2_PARTY_MENU_H

#include "ui_list.h"
#include "obj_window.h"

/*
 * The ov011 party menu: its context and the UI objects it creates. File
 * references are src/ov011/ files unless the path says otherwise.
 *
 * PartyMenuContext (0x624): PartyMenu_CreateContext allocates it from heap 5
 * and zero-fills it (PartyMenu_CreateContext.c:11-12), sets the defaults
 * (:11-20) and stores it in gPartyMenu (:23); PartyMenu_FreeContext frees it
 * (PartyMenu_FreeContext.c:12-13). It has no base record: it starts with the
 * task word (PartyMenu_CreateContext.c:20). PartyMenu_ProcessTask passes it to
 * the other functions (PartyMenu_ProcessTask.c:146, :156).
 *
 * Its child windows are UiObj objects (ui_object.h) that
 * PartyMenu_CreateChildWindows creates with UiObj_Create
 * (PartyMenu_CreateChildWindows.c:98-254), in five sizes:
 *   0x220 PartyMenuListWindow, 11 windows with six handlers (:98-240);
 *   0x98  PartyMenuUnitRecordActionWindow (:243);
 *   0x5a4 PartyMenuUnitSortWindow (:246);
 *   0xa0  PartyMenuEquipmentWindow (:249);
 *   0x8c  PartyMenuUnitEntryOverlayWindow (:254).
 * Each starts with a UiObj: UiObj_Create sizes and zero-fills the record
 * (src/main/UiObj_Create.c:7-33, src/main/UiObj_InitRecord.c:16), and the
 * handlers use the base (PartyMenu_InitConfiguredWindow.c:17, :38;
 * PartyMenu_HandleUnitEntryOverlayMessage.c:33; PartyMenu_BeginSelectionWindowExit.c:15;
 * PartyMenu_HandleEquipmentMessage.c:116). None of them is a MenuWidgetObject
 * (menu_widget_grid.h): each keeps a pointer at +0x7c, not a kind byte.
 *
 * The creation message is a UiObjectMessageTemplate
 * (ui_object_message_template.h) whose argument0 points at a
 * PartyMenuWindowConfig (PartyMenu_CreateChildWindows.c:80-82);
 * UiObj_InitRecord copies it into the init message (src/main/UiObj_InitRecord.c:43-45),
 * whose word 1 the handlers read (PartyMenu_InitConfiguredWindow.c:21). The
 * windows created after the list windows read the context from the config
 * left in that message (PartyMenu_HandleUnitEntryOverlayMessage.c:23,
 * PartyMenu_HandleUnitSortAndReorderMessage.c:38, PartyMenu_HandleEquipmentMessage.c:79).
 *
 * Pointees outside this header (unit entries, window row storage, the task)
 * stay void * or incomplete. Fields carry the file:line of a reader or
 * writer; unk_ fields have no proven meaning. Flag words are s32 bit-fields
 * where the readers extract them signed.
 */

#define PARTY_MENU_CONTEXT_SIZE 0x624
#define PARTY_MENU_LIST_WINDOW_SIZE 0x220
#define PARTY_MENU_UNIT_RECORD_ACTION_WINDOW_SIZE 0x98
#define PARTY_MENU_UNIT_SORT_WINDOW_SIZE 0x5a4
#define PARTY_MENU_EQUIPMENT_WINDOW_SIZE 0xa0
#define PARTY_MENU_UNIT_ENTRY_OVERLAY_WINDOW_SIZE 0x8c
#define PARTY_MENU_WINDOW_CONFIG_SIZE 0x30
#define PARTY_MENU_ENTRY_SLOT_COUNT 25     /* 0x08..0x6c of the context: entries (PartyMenu_ProcessTask.c:299, :489) up to selectedEntry (:300) */
#define PARTY_MENU_WINDOW_SLOT_COUNT 16    /* PartyMenu_GetSlotObject.c:4-8 */
#define PARTY_MENU_MESSAGE_STACK_COUNT 3   /* PartyMenu_ProcessUnitTypeSelection.c:60-62 */
#define PARTY_MENU_HIT_RECTS_SIZE 0x144    /* HitRectSet (src/main/TouchHitRectRuntime.c:13-18) */
#define PARTY_MENU_UNIT_ENTRY_SIZE 0x70    /* one entry record (PartyMenu_BuildGroupedUnitEntries.c:65-66) */

/* PartyMenuContext.flagsWord masks written as words */
#define PARTY_MENU_FLAG_COMMANDS_CLOSE_AND_CYCLE_ENABLED 0x60 /* bits 5-6 (PartyMenu_ProcessTask.c:367) */
#define PARTY_MENU_FLAG_INVENTORY_EMPTY 0x100           /* bit 8 (PartyMenu_CreateContext.c:22-23) */
#define PARTY_MENU_FLAG_UNK_9 0x200                     /* bit 9 (PartyMenu_OpenActionMessageWindow.c:40, :88) */

struct PartyMenuContext;
struct PartyMenuListWindow;
struct PartyMenuUnitRecordActionWindow;
struct PartyMenuUnitSortWindow;
struct PartyMenuEquipmentWindow;
struct PartyMenuUnitEntryOverlayWindow;
struct PartyMenuUnitEntry; /* the 0x70-byte entry records, not described here */

/*
 * The window config that PartyMenu_CreateChildWindows fills on the stack for
 * each window (cleared, PartyMenu_CreateChildWindows.c:84) and
 * PartyMenu_InitConfiguredWindow reads (PartyMenu_InitConfiguredWindow.c:21-58).
 * The callbacks become the PartyMenuListWindow callbacks.
 */
typedef struct PartyMenuWindowConfig {
    struct PartyMenuContext *context; /* 0x00 PartyMenu_CreateChildWindows.c:85; PartyMenu_InitConfiguredWindow.c:23 */
    u16 layoutId;                   /* 0x04 PartyMenu_CreateChildWindows.c:87; PartyMenu_InitConfiguredWindow.c:36 */
    u16 listElementId;              /* 0x06 0xffff = no list (PartyMenu_CreateChildWindows.c:130; PartyMenu_InitConfiguredWindow.c:39-41) */
    s16 transitionPresetIndex;      /* 0x08 gPartyMenuWindowTransitionPresets index, read signed (PartyMenu_InitConfiguredWindow.c:58); */
                                    /*      written (PartyMenu_CreateChildWindows.c:89) */
    s8 outsideTouchCancelEnabled;   /* 0x0a sets UiList.outsideTouchCancelEnabled (PartyMenu_InitConfiguredWindow.c:49-50); */
                                    /*      written (PartyMenu_CreateChildWindows.c:90) */
    s8 storageHitRectsEnabled;      /* 0x0b PartyMenuListWindow.storageHitRectsEnabled (PartyMenu_InitConfiguredWindow.c:31); */
                                    /*      set for the bank tabs panel (PartyMenu_CreateChildWindows.c:144) */
    u32 layoutResourceAddress;      /* 0x0c PartyMenu_CreateChildWindows.c:86; PartyMenu_InitConfiguredWindow.c:36 */
    void *prepareCallback;          /* 0x10 PartyMenu_CreateChildWindows.c:91; PartyMenu_InitConfiguredWindow.c:24 */
    void *cleanupCallback;          /* 0x14 PartyMenu_CreateChildWindows.c:108; PartyMenu_InitConfiguredWindow.c:27 */
    void *selectionOrHelpCallback;  /* 0x18 PartyMenu_CreateChildWindows.c:92; PartyMenu_InitConfiguredWindow.c:25 */
    void *confirmationCallback;     /* 0x1c PartyMenu_CreateChildWindows.c:94; PartyMenu_InitConfiguredWindow.c:26 */
    void *unitCycleRefreshCallback; /* 0x20 PartyMenu_CreateChildWindows.c:95; PartyMenu_InitConfiguredWindow.c:28 */
    void *auxiliaryActionCallback;  /* 0x24 PartyMenu_CreateChildWindows.c:96; PartyMenu_InitConfiguredWindow.c:29 */
    void *windowResultCallback;     /* 0x28 PartyMenu_CreateChildWindows.c:97; PartyMenu_InitConfiguredWindow.c:30 */
    void *rowDrawCallback;          /* 0x2c UiList_SetItemDrawCallback (PartyMenu_CreateChildWindows.c:93; PartyMenu_InitConfiguredWindow.c:54-55) */
} PartyMenuWindowConfig;
SYSTEM_DATA_ASSERT_SIZE(PartyMenuWindowConfig, PARTY_MENU_WINDOW_CONFIG_SIZE);

/* PartyMenuContext +0x620 */
typedef struct PartyMenuContextFlagBits {
    s32 helpWindowShown : 1;        /* bit 0 set / cleared from the help request result 3 / 6 (PartyMenu_DispatchWindowCallback.c:10-15, */
                                    /*       PartyMenu_ProcessHelpWindowRequest.c:53, :59); cleared after HelpWindow_RequestClose */
                                    /*       (PartyMenu_ProcessTask.c:311-312, PartyMenu_PollCommandSelectionWindow.c:157-158); */
                                    /*       PartyMenu_UpdateAbilityCategoryAndHelp.c:59 */
    s32 viewRequestPending : 1;     /* bit 1 PartyMenu_ProcessTask.c:286, :292; PartyMenu_StepItemMenuOverlay.c:60, */
                                    /*       PartyMenu_ProcessViewRequest.c:124 */
    s32 unitMessageRefreshPending : 1; /* bit 2 PartyMenu_ProcessTask.c:401, :513-516 */
    s32 unk_620_3 : 1;              /* bit 3 */
    s32 unitSelectCancelEnabled : 1; /* bit 4 clear: pressed mask 2 (UiList.cancelKeyMask's default, ui_list.h) on the unit grid buzzes (PartyMenu_ProcessTask.c:461-464); */
                                    /*       set PartyMenu_BuildGroupedUnitEntries.c:60, PartyMenu_ImportUnitListState.c:32, cleared :36 */
    s32 unitCommandsCloseEnabled : 1; /* bit 5 clear: closing the unit command menu buzzes (PartyMenu_PollCommandSelectionWindow.c:152-154); */
                                    /*       PartyMenu_BuildGroupedUnitEntries.c:61, PartyMenu_ImportUnitListState.c:33 */
    s32 unitCycleEnabled : 1;       /* bit 6 clear: unit cycling is refused (PartyMenu_HandleUnitCycleInput.c:22-24); */
                                    /*       PartyMenu_BuildGroupedUnitEntries.c:62, PartyMenu_ImportUnitListState.c:34 */
    s32 skipMapViewMoveWait : 1;    /* bit 7 PartyMenu_ProcessTask.c:168-170, :528 */
    s32 inventoryEmpty : 1;         /* bit 8 no owned equipment or consumables (PartyMenu_CreateContext.c:22-23); pressed mask 0x400 buzzes */
                                    /*       (PartyMenu_ProcessTask.c:443-445, PartyMenu_PollCommandSelectionWindow.c:52-53); */
                                    /*       PartyMenu_UpdateTextPanel.c:11 */
    s32 unk_620_9 : 1;              /* bit 9 set with message 0xcb72 (PartyMenu_OpenActionMessageWindow.c:40, :84-88); a cancelled */
                                    /*       choice then reads as choice 0 (PartyMenu_PollChoiceTaskState.c:17-20) */
    s32 initialMapViewMovePending : 1; /* bit 10 set when the child windows are created (PartyMenu_ProcessTask.c:156-158); */
                                    /*       read and cleared by the next move (PartyMenu_MoveMapViewForLayout.c:39-42) */
    s32 rememberedItemViewSelected : 1; /* bit 11 PartyMenuListWindow.itemViewSelected kept across windows */
                                    /*       (PartyMenu_HandleBankedListMessage.c:158, :202; PartyMenu_HandlePreviewListMessage.c:48, :161); */
                                    /*       PartyMenu_HandleEquipmentMessage.c:96 */
    s32 unk_620_12 : 1;             /* bit 12 PartyMenu_PrepareBankedItemListWindow.c:135, :143; PartyMenu_HandlePreviewListMessage.c:160 */
    s32 unk_620_13 : 1;             /* bit 13 set with view request 0xd (PartyMenu_HandleEquipmentMessage.c:224-227); */
                                    /*       PartyMenu_HandlePreviewListMessage.c:120 */
    s32 unk_620_14 : 1;             /* bit 14 PartyMenu_PrepareBankedItemListWindow.c:136-138 */
    s32 unk_620_15 : 17;            /* bits 15-31 */
} PartyMenuContextFlagBits;

typedef struct PartyMenuContext {
    u32 *task;                      /* 0x000 the PartyMenu_RunTask task (PartyMenu_CreateContext.c:20); word 2 is its state */
                                    /*       (PartyMenu_HandleListMessage.c:169) */
    struct PartyMenuUnitEntry *entryStorage; /* 0x004 PARTY_MENU_UNIT_ENTRY_SIZE records (PartyMenu_BuildGroupedUnitEntries.c:65, :120); */
                                    /*       MenuUnitList_GetEntries (PartyMenu_ImportUnitListState.c:19); freed in */
                                    /*       entry modes 3 and 6 (PartyMenu_FreeContext.c:8-10) */
    struct PartyMenuUnitEntry *entries[PARTY_MENU_ENTRY_SLOT_COUNT]; /* 0x008 entryCount used (PartyMenu_BuildGroupedUnitEntries.c:125; */
                                    /*       PartyMenu_ProcessTask.c:299; PartyMenu_HandleUnitEntryOverlayMessage.c:47, :56) */
    struct PartyMenuUnitEntry *selectedEntry; /* 0x06c PartyMenu_BuildGroupedUnitEntries.c:131; PartyMenu_ProcessTask.c:300; */
                                    /*       src/ov011/MenuSpritePalette_PollTintTask.c:8 */
    struct PartyMenuUnitEntry *initialSelectedEntry; /* 0x070 PartyMenu_BuildGroupedUnitEntries.c:130; PartyMenu_StepUnitMenuOverlay.c:148-149 */
    struct PartyMenuUnitEntry *extraEntry; /* 0x074 0 (PartyMenu_BuildGroupedUnitEntries.c:139); MenuUnitList_GetExtraEntry */
                                    /*       (PartyMenu_ImportUnitListState.c:22) */
    u32 listLayoutResourceAddress;  /* 0x078 UiDsl_SubmitLoadDescriptor (PartyMenu_BeginUiResourceLoads.c:25); */
                                    /*       PartyMenu_CreateChildWindows.c:86; freed PartyMenu_ReleaseTexturesAndLoadedData.c:9-10 */
    u32 bankedLayoutResourceAddress; /* 0x07c entry modes 0, 4, 7 (PartyMenu_BeginUiResourceLoads.c:28-32); */
                                    /*       PartyMenu_CreateChildWindows.c:115; freed PartyMenu_ReleaseTexturesAndLoadedData.c:11-12 */
    u32 itemIconTextureStrip;       /* 0x080 ItemIcon_CreateTextureStrip (PartyMenu_BeginUiResourceLoads.c:26); */
                                    /*       released PartyMenu_ReleaseTexturesAndLoadedData.c:7 */
    u32 jobLabelTextureCacheEntry;  /* 0x084 JobLabel_GetOrCreateTextureCacheEntry (PartyMenu_BeginUiResourceLoads.c:27); */
                                    /*       released PartyMenu_ReleaseTexturesAndLoadedData.c:8 */
    union {
        void *slotWindows[PARTY_MENU_WINDOW_SLOT_COUNT]; /* 0x088 PartyMenu_GetSlotObject.c:4-12; slot per view code */
                                    /*       (PartyMenu_ProcessViewRequest.c:60-110) */
        struct {
            struct PartyMenuListWindow *equipmentSlotListWindow;   /* 0x088 slot 0 PartyMenu_CreateChildWindows.c:98 */
            struct PartyMenuListWindow *abilityCategoryWindow;     /* 0x08c slot 1 PartyMenu_CreateChildWindows.c:167 */
            struct PartyMenuListWindow *unitFlagWindow;            /* 0x090 slot 2 PartyMenu_CreateChildWindows.c:225 */
            struct PartyMenuUnitRecordActionWindow *unitRecordActionWindow; /* 0x094 slot 3 PartyMenu_CreateChildWindows.c:243; PartyMenu_ProcessViewRequest.c:93-95 */
            struct PartyMenuUnitSortWindow *unitSortWindow;        /* 0x098 slot 4 PartyMenu_CreateChildWindows.c:246; PartyMenu_ProcessViewRequest.c:101-103 */
            struct PartyMenuListWindow *unitTypeWindow;            /* 0x09c slot 5 PartyMenu_CreateChildWindows.c:240 */
            struct PartyMenuListWindow *itemLearningPreviewWindow; /* 0x0a0 slot 6 PartyMenu_CreateChildWindows.c:111 */
            struct PartyMenuListWindow *bankedItemListWindow;      /* 0x0a4 slot 7 PartyMenu_CreateChildWindows.c:124 */
            struct PartyMenuListWindow *bankTabsPanel;             /* 0x0a8 slot 8 PartyMenu_CreateChildWindows.c:146 */
            struct PartyMenuListWindow *bankedItemHelpPanel;       /* 0x0ac slot 9 PartyMenu_CreateChildWindows.c:134 */
            void *unk_b0;                                          /* 0x0b0 slot 10, no store in PartyMenu_CreateChildWindows.c:74-255 */
            struct PartyMenuListWindow *abilityListWindow;         /* 0x0b4 slot 11 PartyMenu_CreateChildWindows.c:182 */
            struct PartyMenuListWindow *abilityGroupListWindow;    /* 0x0b8 slot 12 PartyMenu_CreateChildWindows.c:211 */
            struct PartyMenuListWindow *alternateAbilityListWindow; /* 0x0bc slot 13 PartyMenu_CreateChildWindows.c:197 */
            struct PartyMenuEquipmentWindow *equipmentWindow;      /* 0x0c0 slot 14 PartyMenu_CreateChildWindows.c:249; PartyMenu_ProcessViewRequest.c:108-110 */
            struct PartyMenuUnitEntryOverlayWindow *unitEntryOverlayWindow; /* 0x0c4 slot 15 PartyMenu_CreateChildWindows.c:254 */
        };
    };
    struct PartyMenuListWindow *hitTestResumeWindow; /* 0x0c8 set on a unit cycle (PartyMenu_HandleListMessage.c:170); */
                                    /*       PartyMenu_TryResumeListHitTesting (PartyMenu_StepUnitMenuOverlay.c:102-104, */
                                    /*       PartyMenu_ProcessTask.c:175-177); cleared PartyMenu_ProcessViewRequest.c:25 */
    s32 menuObjectId;               /* 0x0cc Obj list window id, -1 none (PartyMenu_CreateContext.c:13); */
                                    /*       PartyMenu_CreateViewChoiceWindow (PartyMenu_ProcessViewRequest.c:52) */
    s32 messageWindowId;            /* 0x0d0 Obj window id: PartyMenu_CreateMessageWindow (PartyMenu_ProcessTask.c:255), */
                                    /*       the action message with choices (PartyMenu_OpenActionMessageWindow.c:109; */
                                    /*       PartyMenu_PollChoiceTaskState.c:11-14) */
    ObjListWindowRowData viewChoiceRows; /* 0x0d4 the view menu's rows (PartyMenu_CreateViewChoiceWindow.c:13, :93) */
    s32 sharedWindowTextAllocation; /* 0x5e4 Heap_AllocById(1, 0x800), -1 none (PartyMenu_CreateContext.c:21; */
                                    /*       PartyMenu_EnsureSharedWindowTextAllocation.c:7-8) */
    s32 messageGroupHeapId;         /* 0x5e8 5 (PartyMenu_CreateContext.c:19); Msg_LoadGroup heap (PartyMenu_LoadViewMessageGroups.c:10) */
    u16 viewCode;                   /* 0x5ec 1 at init (PartyMenu_CreateContext.c:18); PartyMenu_ProcessViewRequest.c:26; */
                                    /*       PartyMenu_ProcessTask.c:285 */
    u16 requestedViewCode;          /* 0x5ee 1 at init (PartyMenu_CreateContext.c:17); PartyMenu_ProcessTask.c:285, :294 */
    union {
        u16 messageId;              /* 0x5f0 PartyMenu_ProcessTask.c:186, :255; PartyMenu_PollCommandSelectionWindow.c:82 */
        u16 selectedChoiceIndex;    /*       the action message's choice, 0xff = cancelled (PartyMenu_PollChoiceTaskState.c:13, :17, :33) */
    };
    u16 shownHelpContentKey;        /* 0x5f2 0xffff at init (PartyMenu_CreateContext.c:16); PartyMenu_ProcessHelpWindowRequest.c:52, :62 */
    s32 viewArguments[3];           /* 0x5f4 copied to PartyMenuListWindow.requestArguments (PartyMenu_ProcessViewRequest.c:117-120); */
                                    /*       -1 (:28-30; PartyMenu_ProcessTask.c:449-451); s32 in that view, u32 in others */
    u16 returnViewCode;             /* 0x600 1 = none (PartyMenu_ProcessTask.c:287, :305-306); PartyMenu_StepUnitMenuOverlay.c:125-130 */
    u8 resumeTaskState;             /* 0x602 task state to resume (PartyMenu_ProcessTask.c:179, :187) */
    u8 savedTaskState;              /* 0x603 PartyMenu_ProcessTask.c:288, :307 */
    u8 mapViewLayoutMode;           /* 0x604 PartyMenu_ProcessTask.c:157; PartyMenu_StepUnitMenuOverlay.c:89 */
    u8 storedMessageGroupIds[2];    /* 0x605 0xff none (PartyMenu_CreateContext.c:14-15); PartyMenu_LoadViewMessageGroups.c:9, :16; */
                                    /*       unloaded PartyMenu_UnloadStoredMessageGroups.c:6-12 */
    s8 entryRecordCount;            /* 0x607 UnitList_CollectUnits (PartyMenu_BuildGroupedUnitEntries.c:63); */
                                    /*       PartyMenu_ImportUnitListState.c:20 */
    s8 entryCount;                  /* 0x608 PartyMenu_BuildGroupedUnitEntries.c:64; PartyMenu_HandleUnitEntryOverlayMessage.c:56 */
    s8 selectedEntryIndex;          /* 0x609 PartyMenu_BuildGroupedUnitEntries.c:132; PartyMenu_AdvanceUnitEntryIndex.c:14 */
    u8 firstChoiceTaskState;        /* 0x60a returned for choice 0 (PartyMenu_PollChoiceTaskState.c:33-34); */
                                    /*       PartyMenu_OpenActionMessageWindow.c:44 */
    u8 otherChoiceTaskState;        /* 0x60b returned for other choices (PartyMenu_PollChoiceTaskState.c:39-40); */
                                    /*       PartyMenu_OpenActionMessageWindow.c:45 */
    u8 thirdChoiceTaskState;        /* 0x60c returned for choice 2 (PartyMenu_PollChoiceTaskState.c:36-37); 0x18 */
                                    /*       (PartyMenu_OpenActionMessageWindow.c:39) */
    u8 requestedUnitType;           /* 0x60d PartyMenu_ProcessUnitTypeSelection.c:79; PartyMenu_ProcessTask.c:561; */
                                    /*       PartyMenu_CommitUnitTypeChangeAndRefreshSprite.c:13 */
    s8 transitionDelayCounter;      /* 0x60e PartyMenu_ProcessTask.c:605, :612-613 */
    u8 unk_60f[3];                  /* 0x60f */
    u8 messageWindowFlags;          /* 0x612 PartyMenu_CreateMessageWindow flags (PartyMenu_ProcessTask.c:185, :255) */
    s8 messageStackTop;             /* 0x613 PartyMenu_ProcessUnitTypeSelection.c:59, :65-66; PartyMenu_OpenActionMessageWindow.c:56-59; */
                                    /*       PartyMenu_PollCommandSelectionWindow.c:94 */
    u16 messageStack[PARTY_MENU_MESSAGE_STACK_COUNT]; /* 0x614 0xffff empty (PartyMenu_ProcessUnitTypeSelection.c:60-62, :65); */
                                    /*       PartyMenu_OpenActionMessageWindow.c:57, :68; PartyMenu_PollCommandSelectionWindow.c:95, :98 */
    u8 unk_61a[2];                  /* 0x61a */
    s32 auxiliaryTask;              /* 0x61c Task_Create (PartyMenu_ProcessTask.c:568), waited for 0 (:575); */
                                    /*       cleared src/ov011/MenuSpritePalette_PollTintTask.c:10 */
    union {
        u32 flagsWord;              /* 0x620 PartyMenu_CreateContext.c:23; PartyMenu_OpenActionMessageWindow.c:40, :88 */
        PartyMenuContextFlagBits flags;
    };
} PartyMenuContext;
SYSTEM_DATA_ASSERT_SIZE(PartyMenuContext, PARTY_MENU_CONTEXT_SIZE);
extern PartyMenuContext *gPartyMenu; /* ov011 bss; PartyMenu_CreateContext.c:25, PartyMenu_FreeContext.c:12-13 */

/*
 * List window callbacks (PartyMenu_InitConfiguredWindow.c:24-30). The
 * message forms are the UiObj message or the list's control event; the
 * readers spell the second argument differently (PartyMenu_HandleListMessage.c:155,
 * PartyMenu_DispatchWindowCallback.c:7).
 */
typedef void (*PartyMenuWindowNotifyCallback)(struct PartyMenuListWindow *window);
typedef s32 (*PartyMenuWindowEventCallback)(struct PartyMenuListWindow *window, void *message);
typedef s32 (*PartyMenuWindowResultCallback)(struct PartyMenuListWindow *window, u8 windowResult);

/* PartyMenuListWindow +0x21c */
typedef struct PartyMenuListWindowFlagBits {
    u32 messageWindowFlags : 8;     /* bits 0-7 PartyMenu_CreateMessageWindow flags (PartyMenu_OpenConfiguredMessageWindow.c:18-19, */
                                    /*       PartyMenu_HandleListMessage.c:139, PartyMenu_HandleBankedListMessage.c:167-168) */
    s32 unitMessageRefreshPending : 1; /* bit 8 PartyMenu_HandleListMessage.c:49, :103-105 */
    s32 resetEquipmentViewOnHide : 1; /* bit 9 ItemInfo_ShowEquipment(-1) (PartyMenu_UpdateAuxiliaryItemPanels.c:14-15) on message 4 */
                                    /*       (PartyMenu_HandleListMessage.c:57-61), the hide message (src/main/UiObj_HideTree.c:22, */
                                    /*       src/main/UiObjectMessageTemplates.c:5, :15); set with bit 10 (PartyMenu_ShowWindowAndChildren.c:7) */
    s32 hideTextPanel20OnHide : 1;  /* bit 10 PartyMenu_UpdateAuxiliaryItemPanels.c:17-18; cleared PartyMenu_PrepareAbilityListWindow.c:86-89, */
                                    /*       PartyMenu_HandleBankedListMessage.c:404 */
    s32 skipListResize : 1;         /* bit 11 PartyMenu_BuildAbilityCategoryRows.c:94-95; PartyMenu_BuildEquipmentSlotRows.c:107 */
    s32 itemViewSelected : 1;       /* bit 12 PartyMenu_HandleBankedListMessage.c:158, :202; PartyMenu_HandlePreviewListMessage.c:48 */
    s32 unk_21c_13 : 1;             /* bit 13 banked list: PartyMenu_HandleBankedListMessage.c:296, PartyMenu_PrepareBankedItemListWindow.c:105; */
                                    /*       preview list: PartyMenu_HandlePreviewListMessage.c:68, :73 */
    s32 messageWindowPending : 1;   /* bit 14 a message with a result is open (PartyMenu_BeginListMessage.c:19-20); polled */
                                    /*       PartyMenu_HandleListMessage.c:111-121; PartyMenu_HandlePreviewListMessage.c:79 */
    s32 plainMessagePending : 1;    /* bit 15 a message without a result is open (PartyMenu_OpenConfiguredMessageWindow.c:17-19); */
                                    /*       polled PartyMenu_HandleListMessage.c:137-141, PartyMenu_HandleBankedListMessage.c:305-307 */
    s32 unk_21c_16 : 1;             /* bit 16 banked list: PartyMenu_HandleBankedListMessage.c:164, :308; PartyMenu_PrepareBankedItemListWindow.c:107, :137 */
    s32 unk_21c_17 : 1;             /* bit 17 banked list: PartyMenu_HandleBankedListMessage.c:178, :198; PartyMenu_PrepareBankedItemListWindow.c:145 */
    s32 unk_21c_18 : 1;             /* bit 18 */
    s32 storageHitRectsEnabled : 1; /* bit 19 PartyMenuWindowConfig.storageHitRectsEnabled (PartyMenu_InitConfiguredWindow.c:31); */
                                    /*       registers the hit rects at rowStorage + 0x40 (PartyMenu_HandleBankedPanelMessage.c:34-37) */
    s32 alternateLabelElement : 1;  /* bit 20 label element 0x15, not 0x10 (PartyMenu_PrepareAbilityListWindow.c:103-104; */
                                    /*       PartyMenu_ClearAbilityListLabel.c:16-17) */
    s32 labelTextSet : 1;           /* bit 21 set PartyMenu_PrepareAbilityListWindow.c:86-89; PartyMenu_ClearAbilityListLabel.c:14, */
                                    /*       PartyMenu_ClearAbilityGroupLabel.c:14 */
    s32 unk_21c_22 : 10;            /* bits 22-31 */
} PartyMenuListWindowFlagBits;

/*
 * The 0x220 list window (PartyMenu_CreateChildWindows.c:98-240). Its
 * handler (PartyMenu_HandleListMessage, _HandlePreviewListMessage,
 * _HandleBankedListMessage, _HandleBankedPanelMessage,
 * _HandleAbilityGroupListMessage, _HandleUnitTypeListMessage) calls
 * PartyMenu_InitConfiguredWindow on message 1. Offsets 0x1cc-0x1d4 and
 * 0x204-0x218 are read per window kind; the comments name the kinds.
 */
typedef struct PartyMenuListWindow {
    UiObj base;                     /* 0x000 ui_object.h; PartyMenu_InitConfiguredWindow.c:17, :38 */
    UiList *listChild;              /* 0x07c the layout's child list (PartyMenu_InitConfiguredWindow.c:40); 0 for the panels */
    UiLayoutHeader *layoutHeader;   /* 0x080 PartyMenu_InitConfiguredWindow.c:36-38 */
    struct PartyMenuContext *context; /* 0x084 PartyMenu_InitConfiguredWindow.c:23; PartyMenu_HandleListMessage.c:168-170 */
    u8 hitRects[PARTY_MENU_HIT_RECTS_SIZE]; /* 0x088 UiList_InitHitRects (PartyMenu_InitConfiguredWindow.c:48); */
                                    /*       HitRects_Register / _Unregister (PartyMenu_HandleListMessage.c:54, :59) */
    union {
        struct PartyMenuListWindow *linkedWindows[2]; /* 0x1cc shown and hidden with it (PartyMenu_ShowWindowAndChildren.c:12-13, */
                                    /*       PartyMenu_BeginLinkedWindowHide.c:14-15) */
        struct {
            struct PartyMenuListWindow *bankedItemHelpPanel; /* 0x1cc banked list (PartyMenu_CreateChildWindows.c:147) */
            struct PartyMenuListWindow *bankTabsPanel;       /* 0x1d0 banked list (PartyMenu_CreateChildWindows.c:148; */
                                    /*       PartyMenu_RefreshCurrentBankView.c:49) */
        };
    };
    struct PartyMenuListWindow *bankedItemListWindow; /* 0x1d4 the two bank panels (PartyMenu_CreateChildWindows.c:149-150; */
                                    /*       PartyMenu_LayoutBankTabs.c:67) */
    PartyMenuWindowNotifyCallback prepareCallback; /* 0x1d8 PartyMenu_InitConfiguredWindow.c:24; PartyMenu_RefreshConfiguredListWindow.c:11-12 */
    PartyMenuWindowNotifyCallback cleanupCallback; /* 0x1dc PartyMenu_InitConfiguredWindow.c:27; PartyMenu_CleanupConfiguredWindow.c:18-19 */
    PartyMenuWindowEventCallback selectionOrHelpCallback; /* 0x1e0 PartyMenu_InitConfiguredWindow.c:25; PartyMenu_DispatchWindowCallback.c:6-7 */
    PartyMenuWindowEventCallback confirmationCallback; /* 0x1e4 PartyMenu_InitConfiguredWindow.c:26; PartyMenu_HandleListMessage.c:155-156 */
    PartyMenuWindowNotifyCallback unitCycleRefreshCallback; /* 0x1e8 PartyMenu_InitConfiguredWindow.c:28; PartyMenu_HandleListMessage.c:171-172 */
    PartyMenuWindowEventCallback auxiliaryActionCallback; /* 0x1ec PartyMenu_InitConfiguredWindow.c:29; PartyMenu_HandleListMessage.c:182-183 */
    PartyMenuWindowResultCallback windowResultCallback; /* 0x1f0 PartyMenu_InitConfiguredWindow.c:30; PartyMenu_HandleListMessage.c:117-118 */
    s32 messageWindowId;            /* 0x1f4 -1 at init (PartyMenu_InitConfiguredWindow.c:35); PartyMenu_BeginListMessage.c:20 */
    u32 messageChoiceMode;          /* 0x1f8 PartyMenu_CreateMessageWindow out (PartyMenu_BeginListMessage.c:20); */
                                    /*       PartyMenu_PollWindowInput (PartyMenu_HandleListMessage.c:113) */
    s8 hitTestHoldState;            /* 0x1fc nonzero keeps hit testing off (PartyMenu_HandleListMessage.c:108-109); the help request */
                                    /*       result (PartyMenu_DispatchWindowCallback.c:7), 6 while help closes (PartyMenu_BeginListMessage.c:12-14, */
                                    /*       PartyMenu_InitConfiguredWindow.c:53); cleared when help settles (PartyMenu_HandleListMessage.c:99-102); */
                                    /*       PartyMenu_TryResumeListHitTesting.c:6 */
    s8 selectionEventResult;        /* 0x1fd PartyMenu_HandleListMessage.c:174; PartyMenu_TryResumeListHitTesting.c:6 */
    s16 rowCapacity;                /* 0x1fe rows in rowStorage (PartyMenu_BuildAbilityGroupRows.c:82-83, :140; */
                                    /*       PartyMenu_BuildUnitFlagRows.c:33, PartyMenu_BuildUnitTypeRows.c:79); spelled u16 where */
                                    /*       it sizes the storage (PartyMenu_InitializeUnitFlagListWindow.c:16-17, */
                                    /*       PartyMenu_InitializeUnitTypeListWindow.c:17-18) */
    u16 repeatInputBits;            /* 0x200 PartyMenu_HandleListMessage.c:84, :168; PartyMenu_CycleDisplayedAbilityGroup.c:37 */
    u16 pressedInputBits;           /* 0x202 banked list (PartyMenu_HandleBankedListMessage.c:238) */
    s32 requestArguments[3];        /* 0x204 PartyMenuContext.viewArguments (PartyMenu_ProcessViewRequest.c:118-120); per kind: */
                                    /*       [0] equipment slot (PartyMenu_BuildBankedItemRows.c:74), row (PartyMenu_PrepareAbilityCategoryWindow.c:52); */
                                    /*       [1] ability list mode (PartyMenu_PrepareAbilityListWindow.c:78), item id */
                                    /*       (PartyMenu_RefreshItemLearningPreview.c:111); [2] PartyMenu_RefreshItemLearningPreview.c:99 */
    u8 unk_210;                     /* 0x210 */
    u8 windowResult;                /* 0x211 PartyMenu_PollWindowInput out (PartyMenu_HandleListMessage.c:113, :118) */
    u16 messageId;                  /* 0x212 PartyMenu_BeginListMessage.c:20; PartyMenu_OpenConfiguredMessageWindow.c:19 */
    s32 initialSelectedRowIndex;    /* 0x214 PartyMenu_RefreshConfiguredListWindow.c:38; PartyMenu_PrepareAbilityCategoryWindow.c:66-67 */
    void *rowStorage;               /* 0x218 heap 7, or 5 in entry mode 7 (PartyMenu_EnsureAndClearWindowStorage.c:8-15); */
                                    /*       freed PartyMenu_FreeWindowStorage.c:6-8; its records depend on the kind */
    union {
        u32 flagsWord;              /* 0x21c PartyMenu_BeginListMessage.c:19; PartyMenu_ShowWindowAndChildren.c:7 */
        PartyMenuListWindowFlagBits flags;
    };
} PartyMenuListWindow;
SYSTEM_DATA_ASSERT_SIZE(PartyMenuListWindow, PARTY_MENU_LIST_WINDOW_SIZE);

/* PartyMenuUnitRecordActionWindow +0x94 */
typedef struct PartyMenuUnitRecordActionFlagBits {
    s32 messageLoadRequested : 1;   /* bit 0 PartyMenu_HandleUnitRecordActionMessage.c:123, :230-232 */
    s32 repeatRosterCopy : 1;       /* bit 1 PartyMenu_HandleUnitRecordActionMessage.c:74, :165, :195 */
    s32 unk_94_2 : 30;              /* bits 2-31 */
} PartyMenuUnitRecordActionFlagBits;

/* Slot 3, view codes 8, 10 and 12 (PartyMenu_ProcessViewRequest.c:90-95). */
typedef struct PartyMenuUnitRecordActionWindow {
    UiObj base;                     /* 0x00 ui_object.h; UiObj_Create(0, 0x98, ...) (PartyMenu_CreateChildWindows.c:243) */
    struct PartyMenuContext *context; /* 0x7c PartyMenu_HandleUnitRecordActionMessage.c:69 */
    s32 messageObjectId;            /* 0x80 Obj window id (PartyMenu_HandleUnitRecordActionMessage.c:148, :179) */
    u32 messageGroupId;             /* 0x84 0x30 (PartyMenu_HandleUnitRecordActionMessage.c:70); :121-122 */
    u32 messageGroupHeapId;         /* 0x88 7 (PartyMenu_HandleUnitRecordActionMessage.c:71); Msg_LoadGroup heap (:122) */
    u16 actionRequestCode;          /* 0x8c the view code (PartyMenu_SetActionRequestCode.c:4, PartyMenu_ProcessViewRequest.c:95); */
                                    /*      PartyMenu_HandleUnitRecordActionMessage.c:76 */
    u16 resultMessageId;            /* 0x8e PartyMenu_HandleUnitRecordActionMessage.c:205, :221 */
    u16 assignedEntryId;            /* 0x90 PartyMenu_HandleUnitRecordActionMessage.c:75, :80 */
    u8 phase;                       /* 0x92 PartyMenu_HandleUnitRecordActionMessage.c:78, :81 */
    u8 unk_93;                      /* 0x93 */
    union {
        u32 flagsWord;              /* 0x94 */
        PartyMenuUnitRecordActionFlagBits flags;
    };
} PartyMenuUnitRecordActionWindow;
SYSTEM_DATA_ASSERT_SIZE(PartyMenuUnitRecordActionWindow, PARTY_MENU_UNIT_RECORD_ACTION_WINDOW_SIZE);

/* PartyMenuUnitSortWindow +0x5a0 */
typedef struct PartyMenuUnitSortWindowFlagBits {
    s32 orderChanged : 1;           /* bit 0 after a sort or a reorder (PartyMenu_ApplySelectedUnitSort.c:8, PartyMenu_PollUnitGridReorder.c:16); */
                                    /*       on exit asks to renumber (PartyMenu_BeginSelectionWindowExit.c:12-14, */
                                    /*       PartyMenu_HandleUnitSortAndReorderMessage.c:92-104) */
    s32 gridReorderRequested : 1;   /* bit 1 choice 0xe (PartyMenu_PollSelectionWindowState.c:44); */
                                    /*       PartyMenu_HandleUnitSortAndReorderMessage.c:79; cleared PartyMenu_PollUnitGridReorder.c:20 */
    s32 unk_5a0_2 : 30;             /* bits 2-31 */
} PartyMenuUnitSortWindowFlagBits;

/* Slot 4, view code 7 (PartyMenu_ProcessViewRequest.c:100-103). */
typedef struct PartyMenuUnitSortWindow {
    UiObj base;                     /* 0x000 ui_object.h; UiObj_HideTree (PartyMenu_BeginSelectionWindowExit.c:15) */
    struct PartyMenuContext *context; /* 0x07c PartyMenu_HandleUnitSortAndReorderMessage.c:38, :50, :61 */
    s32 selectionWindowId;          /* 0x080 Obj list window id, -1 none (PartyMenu_HandleUnitSortAndReorderMessage.c:42); */
                                    /*       PartyMenu_CreateSelectionWindow.c:53-54 */
    s32 messageWindowId;            /* 0x084 PartyMenu_HandleUnitSortAndReorderMessage.c:93, :98 */
    ObjListWindowRowData sortChoiceRows; /* 0x088 PartyMenu_CreateSelectionWindow.c:14, :21, :53 */
    u8 state;                       /* 0x598 PartyMenu_HandleUnitSortAndReorderMessage.c:39, :53 */
    u8 confirmChoice;               /* 0x599 PartyMenu_HandleUnitSortAndReorderMessage.c:98-99 */
    u16 selectedSortChoice;         /* 0x59a 1 at init (PartyMenu_HandleUnitSortAndReorderMessage.c:40); 0xe = reorder, else */
                                    /*       the sort (PartyMenu_ApplySelectedUnitSort.c:7-9); PartyMenu_PollSelectionWindowState.c:37 */
    u32 messageChoiceMode;          /* 0x59c PartyMenu_HandleUnitSortAndReorderMessage.c:93, :98 */
    union {
        u32 flagsWord;              /* 0x5a0 PartyMenu_ApplySelectedUnitSort.c:8; PartyMenu_PollSelectionWindowState.c:44 */
        PartyMenuUnitSortWindowFlagBits flags;
    };
} PartyMenuUnitSortWindow;
SYSTEM_DATA_ASSERT_SIZE(PartyMenuUnitSortWindow, PARTY_MENU_UNIT_SORT_WINDOW_SIZE);

/* PartyMenuEquipmentWindow +0x9c */
typedef struct PartyMenuEquipmentWindowFlagBits {
    s32 viewTransitionStarted : 1;  /* bit 0 PartyMenu_HandleEquipmentMessage.c:91, :233, :239, :242 */
    s32 itemViewSelected : 1;       /* bit 1 from PartyMenuContext.flags.rememberedItemViewSelected (PartyMenu_HandleEquipmentMessage.c:96); */
                                    /*       :232-238; PartyMenu_ApplyEquipmentReplacement.c:71-73 */
    s32 closeRequested : 1;         /* bit 2 PartyMenu_HandleEquipmentMessage.c:92, :138 */
    s32 unk_9c_3 : 29;              /* bits 3-31 */
} PartyMenuEquipmentWindowFlagBits;

/* Slot 14, entry mode 5, view code 21 (PartyMenu_ProcessViewRequest.c:107-110). */
typedef struct PartyMenuEquipmentWindow {
    UiObj base;                     /* 0x00 ui_object.h; UiObj_SendControlEvent (PartyMenu_HandleEquipmentMessage.c:116) */
    struct PartyMenuContext *context; /* 0x7c PartyMenu_HandleEquipmentMessage.c:79; PartyMenu_ApplyEquipmentReplacement.c:46 */
    s32 messageWindowId;            /* 0x80 -1 (PartyMenu_HandleEquipmentMessage.c:93); :142 */
    u32 messageChoiceMode;          /* 0x84 PartyMenu_HandleEquipmentMessage.c:142 */
    u32 selectedCategoryOffset;     /* 0x88 9 (PartyMenu_HandleEquipmentMessage.c:90); 0x88-0x8f are the ItemMenuEquipmentListResult */
                                    /*      that ItemMenu_ReadEquipmentListResult fills (PartyMenu_HandleEquipmentMessage.c:97, :131; */
                                    /*      src/main/ItemMenuEquipmentRuntime.c:17-21, :54-63): this word at :59 */
    u32 selectedItemId : 16;        /* 0x8c PartyMenu_HandleEquipmentMessage.c:89, :99; PartyMenu_ApplyEquipmentReplacement.c:49, :64; */
                                    /*      PartyMenu_GetEquipmentValidationMessage.c:26 */
    u32 selectedItemAtCapacity : 1; /*      bit 16 owned count 99 (src/main/ItemMenuEquipmentRuntime.c:61-62); the validation message */
                                    /*      is then 0xcb73 (PartyMenu_GetEquipmentValidationMessage.c:23-25) */
    u32 unk_8c_17 : 15;
    u32 equipmentSlotIndex;         /* 0x90 PartyMenuContext.viewArguments[0] (PartyMenu_SetEquipmentWindowParameters.c:4, */
                                    /*      PartyMenu_ProcessViewRequest.c:110); PartyMenu_HandleEquipmentMessage.c:95 */
    u32 requestArgument1;           /* 0x94 PartyMenuContext.viewArguments[1] (PartyMenu_SetEquipmentWindowParameters.c:5) */
    u8 windowResult;                /* 0x98 PartyMenu_HandleEquipmentMessage.c:188, :194-195 */
    u8 phase;                       /* 0x99 PartyMenu_HandleEquipmentMessage.c:80, :88; PartyMenu_ApplyEquipmentReplacement.c:69 */
    s8 phaseDelayCounter;           /* 0x9a PartyMenu_HandleEquipmentMessage.c:205-206; 0x20 (PartyMenu_ApplyEquipmentReplacement.c:70) */
    u8 unk_9b;                      /* 0x9b */
    union {
        u32 flagsWord;              /* 0x9c */
        PartyMenuEquipmentWindowFlagBits flags;
    };
} PartyMenuEquipmentWindow;
SYSTEM_DATA_ASSERT_SIZE(PartyMenuEquipmentWindow, PARTY_MENU_EQUIPMENT_WINDOW_SIZE);

/* Slot 15: draws a marker over each flagged entry (PartyMenu_HandleUnitEntryOverlayMessage.c:40-58). */
typedef struct PartyMenuUnitEntryOverlayWindow {
    UiObj base;                     /* 0x00 ui_object.h; UiObj_SetRect, UiObj_ShowTree (PartyMenu_HandleUnitEntryOverlayMessage.c:33-34) */
    struct PartyMenuContext *context; /* 0x7c PartyMenu_HandleUnitEntryOverlayMessage.c:23, :41 */
    void *entryTexture;             /* 0x80 UiTexture_FindByName (PartyMenu_HandleUnitEntryOverlayMessage.c:24-25, :49) */
    s16 mapViewX;                   /* 0x84 Map_GetViewPosition (PartyMenu_HandleUnitEntryOverlayMessage.c:32, :38, :50) */
    s16 mapViewY;                   /* 0x86 PartyMenu_HandleUnitEntryOverlayMessage.c:32, :51 */
    s16 markerHalfWidth;            /* 0x88 texture rect width / 2 (PartyMenu_HandleUnitEntryOverlayMessage.c:27, :31, :50) */
    u8 unk_8a[2];                   /* 0x8a */
} PartyMenuUnitEntryOverlayWindow;
SYSTEM_DATA_ASSERT_SIZE(PartyMenuUnitEntryOverlayWindow, PARTY_MENU_UNIT_ENTRY_OVERLAY_WINDOW_SIZE);

#endif

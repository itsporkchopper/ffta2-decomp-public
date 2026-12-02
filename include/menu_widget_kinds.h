#ifndef FFTA2_MENU_WIDGET_KINDS_H
#define FFTA2_MENU_WIDGET_KINDS_H

#include "ui_list.h"
#include "menu_widget_grid.h"
#include "menu_widget_flow.h"

/*
 * The ov007 menu widget kinds other than the entry grid and its masked icon
 * list (menu_widget_grid.h). File references are src/ov007/ files unless the
 * path says otherwise.
 *
 * Every ov007 widget handler writes its kind byte at +0x7c in its init
 * message and keeps the MenuWidgetObject lifecycle word at +0x80
 * (menu_widget_grid.h): kinds 0-9 and 0x12, 0x17, 0x18 here, 10-17 in the
 * grid header. MenuWidget_CloseTree, MenuWidget_IsReady, MenuWidget_IsClosed
 * and MenuWidget_Dismiss read and write the word on any kind
 * (MenuWidget_CloseTree.c:6-8, :30-32; MenuWidget_Dismiss.c:14). A separate
 * header (rather than menu_widget_grid.h) because several kinds embed the
 * menu_widget_flow.h records, and that header includes the grid header.
 *
 * Sizes: each kind's Create passes its size to UiObj_Create, and
 * UiObj_InitRecord zero-fills that many bytes (src/main/UiObj_InitRecord.c:16);
 * sizes above the 0xc0 pool slot come from heap 3 (src/main/UiObj_Create.c:16, :23).
 *   0    MenuWidgetListSelectionHost      0xbc  MenuWidget_CreateListSelectionHost.c:14
 *   1    MenuWidgetTextChoice             0x1cc MenuWidget_CreateTextChoice.c:16
 *   2    MenuWidgetList                   0x1dc MenuWidget_CreateList.c:17
 *   3    MenuWidgetIndexedTextPanel       0x88  MenuWidget_CreateIndexedTextPanel.c:15
 *   4    MenuWidgetCompositeMenu          0x104 MenuWidget_CreateCompositeMenu.c:22
 *   5    MenuWidgetContentPanel           0x88  MenuWidget_CreateContentPanel.c:15
 *   6    MenuWidgetContentLists           0x408 MenuWidget_CreateContentLists.c:39,
 *                                              MenuWidget_CreatePresetContentLists.c:29
 *   7    MenuWidgetNumberRow              0x1cc MenuWidget_CreateNumberRow.c:13
 *   8    MenuWidgetHitRegion              0x1c8 MenuWidget_CreateHitRegion.c:8
 *   9    MenuWidgetTextRow                0x1cc MenuWidget_CreateTextRow.c:16
 *   11   MenuWidgetScrollIndicator        0x84  MenuWidget_CreateScrollIndicator.c:11
 *   12   MenuWidgetItemIconTextList       0xb4  MenuWidget_CreateItemIconTextList.c:12
 *   14   MenuWidgetListHost               0x9c  MenuWidget_CreateListHost.c:22
 *   15   MenuWidgetOscillatingCellOverlay 0xc0  MenuWidget_CreateOscillatingCellOverlay.c:11
 *   16   MenuWidgetCellOverlay            0xb8  MenuWidget_CreateCellOverlay.c:11
 *   17   MenuWidgetTextPanelHost          0x88  MenuWidget_CreateTextPanelHost.c:13
 *   0x12 MenuWidgetIndexedMessageHost     0xe0  MenuWidget_CreateIndexedMessageHost.c:17
 *   0x17 ClanPubEntryHeader               0x94  ClanPub_CreateEntryHeader.c:15
 *   0x18 MenuWidgetMessageRequestHost     0x8c  MenuWidget_CreateMessageRequestHost.c:14
 * The main module's value choice host also writes kind 1
 * (src/main/MenuWidget_HandleValueChoiceHostMessage.c:43) but is a different,
 * 0x90-byte object (src/main/MenuWidget_CreateValueChoiceHost.c:24), not
 * described here. The clan pub window that owns the entry header is in
 * clan_pub.h.
 *
 * Lifecycle bit 5 differs by kind: interactionSuppressed on kinds 0, 2 and 6
 * (MenuWidget_SetInteractionEnabled.c:14 writes it on any widget), hidden on
 * kind 17, childHidden on kind 9. Those kinds start with a union of the
 * MenuWidgetObject and a spelled-out prefix whose +0x80 word has the kind's
 * flag type. No kind keeps fields at +0x7d..+0x7f.
 *
 * Hit rects: kinds 1, 2, 6, 7, 8 and 9 each embed one 0x144-byte HitRectSet
 * (16 rects of 0x14 + 4, src/main/TouchHitRectRuntime.c:8-18) at a
 * kind-specific offset (+0x84 in 1, 8, 9; +0x88 in 7; +0x8c in 6; +0x94 in
 * 2), kept as a u8 array: MenuWidget_HandleListMessage.c:46 does byte
 * arithmetic on it. Every outside reader knows which kind it reads.
 *
 * Fields carry the file:line of a writer and of a reader; unk_ fields have no
 * proven meaning; "no reader" marks fields only written. Flag words are s32
 * bitfields, as the handlers read them.
 */

/* Sizes (UiObj_Create argument; zero-filled by src/main/UiObj_InitRecord.c:16). */
#define MENU_WIDGET_SCROLL_INDICATOR_SIZE 0x84
#define MENU_WIDGET_ITEM_ICON_TEXT_LIST_SIZE 0xb4
#define MENU_WIDGET_LIST_HOST_SIZE 0x9c
#define MENU_WIDGET_OSCILLATING_CELL_OVERLAY_SIZE 0xc0
#define MENU_WIDGET_CELL_OVERLAY_SIZE 0xb8
#define MENU_WIDGET_TEXT_PANEL_HOST_SIZE 0x88
#define MENU_WIDGET_LIST_SELECTION_HOST_SIZE 0xbc
#define MENU_WIDGET_TEXT_CHOICE_SIZE 0x1cc
#define MENU_WIDGET_LIST_SIZE 0x1dc
#define MENU_WIDGET_NUMBER_ROW_SIZE 0x1cc
#define MENU_WIDGET_HIT_REGION_SIZE 0x1c8
#define MENU_WIDGET_TEXT_ROW_SIZE 0x1cc
#define MENU_WIDGET_COMPOSITE_MENU_SIZE 0x104
#define MENU_WIDGET_CONTENT_PANEL_SIZE 0x88
#define MENU_WIDGET_CONTENT_LISTS_SIZE 0x408
#define MENU_WIDGET_INDEXED_TEXT_PANEL_SIZE 0x88
#define MENU_WIDGET_INDEXED_MESSAGE_HOST_SIZE 0xe0
#define MENU_WIDGET_MESSAGE_REQUEST_HOST_SIZE 0x8c
#define MENU_WIDGET_CLAN_PUB_ENTRY_HEADER_SIZE 0x94

/* MenuWidgetObject.kind, written by each kind's init message (10-17 are in menu_widget_grid.h). */
#define MENU_WIDGET_KIND_LIST_SELECTION_HOST 0       /* MenuWidget_HandleListSelectionMessage.c:69 */
#define MENU_WIDGET_KIND_TEXT_CHOICE 1               /* MenuWidget_HandleTextChoiceMessage.c:63 */
#define MENU_WIDGET_KIND_LIST 2                      /* MenuWidget_HandleListMessage.c:43 */
#define MENU_WIDGET_KIND_INDEXED_TEXT_PANEL 3        /* MenuWidget_HandleIndexedTextPanelMessage.c:17 */
#define MENU_WIDGET_KIND_COMPOSITE_MENU 4            /* MenuWidget_HandleCompositeMenuMessage.c:55 */
#define MENU_WIDGET_KIND_CONTENT_PANEL 5             /* MenuWidget_HandleContentPanelMessage.c:44 */
#define MENU_WIDGET_KIND_CONTENT_LISTS 6             /* MenuWidget_HandleContentListsMessage.c:128 */
#define MENU_WIDGET_KIND_NUMBER_ROW 7                /* MenuWidget_HandleNumberRowMessage.c:37; checked MenuWidget_SetNumberRowValue.c:11 */
#define MENU_WIDGET_KIND_HIT_REGION 8                /* MenuWidget_HandleHitRegionMessage.c:32 */
#define MENU_WIDGET_KIND_TEXT_ROW 9                  /* MenuWidget_HandleTextRowMessage.c:38 */
#define MENU_WIDGET_KIND_INDEXED_MESSAGE_HOST 0x12   /* MenuWidget_HandleIndexedMessageHostMessage.c:40 */
#define MENU_WIDGET_KIND_CLAN_PUB_ENTRY_HEADER 0x17  /* ClanPub_HandleEntryHeaderMessage.c:45 */
#define MENU_WIDGET_KIND_MESSAGE_REQUEST_HOST 0x18   /* MenuWidget_HandleMessageRequestHostMessage.c:18 */

#define MENU_WIDGET_HIT_RECTS_SIZE 0x144             /* HitRectSet (src/main/TouchHitRectRuntime.c:13-18) */
#define MENU_WIDGET_ENTRY_RESULT_VALUES_SIZE 0x1e    /* cleared by MenuWidget_DecodeEntryResultValues (src/main/MenuWidgetEntryFilteringRuntime.c:67) */
#define MENU_WIDGET_ENTRY_RESULT_VALUES_ENTRY_COUNT 4 /* the decode appends up to 4 (src/main/MenuWidgetEntryFilteringRuntime.c:72-89) */
#define MENU_WIDGET_ENTRY_GROUP_SUMMARY_SIZE 0x1c    /* src/main/MenuWidgetSavedEntryStateRuntime.c:170 */
#define MENU_WIDGET_ENTRY_GROUP_SUMMARY_ID_COUNT 8   /* src/main/MenuWidgetSavedEntryStateRuntime.c:188 */
#define MENU_WIDGET_CELL_OVERLAY_MOTION_SIZE 0x34    /* kinds 15, 16 */
#define CLAN_PUB_ENTRY_HEADER_INIT_ARGS_SIZE 8

/* kind 0: MenuWidgetListSelectionHost.restoredSelection.selectedContentSelector with no snapshot
 * (MenuWidget_HandleListSelectionMessage.c:67) */
#define MENU_WIDGET_LIST_SELECTION_HOST_DEFAULT_CONTENT_SELECTOR 0xb

/* kind 4 */
#define MENU_WIDGET_COMPOSITE_NO_ENTRY_GROUP_DATA 9  /* entryDeficitCode when no group data was built (menu kinds 0, 7: */
                                                    /* MenuWidget_ConfigureCompositeMenu.c:37-57); entryGroupDisplayData */
                                                    /* is then not passed on (MenuWidget_HandleCompositeMenuMessage.c:91, :124) */

/* kind 6 */
#define MENU_WIDGET_CONTENT_VIEW_COUNT 4             /* SetContentListView bound (MenuWidget_SetContentListView.c:4) */
#define MENU_WIDGET_CONTENT_STRING_SEGMENT_COUNT 0x40 /* MenuWidget_SetupStringList.c:24 */
#define MENU_WIDGET_CONTENT_ICON_TEXT_ROW_COUNT 4    /* iconTextRows, 0x2f4..0x304; see unk_304 */
#define MENU_WIDGET_CONTENT_PREVIEW_COUNT 4          /* MenuWidget_SetupUnitPreviewList.c:37 */
#define MENU_WIDGET_CONTENT_PREVIEW_TEXT_SIZE 0x40   /* 0x3a4..0x3e4; length guard 0x3e (MenuWidget_DrawUnitPreviewListRow.c:113) */
#define MENU_WIDGET_CONTENT_NO_PREVIEW_INDEX 0xff    /* MenuWidget_HandleContentListsMessage.c:191, :195; MenuWidget_RefreshContentLists.c:45 */
#define MENU_WIDGET_CONTENT_FLAG_ELEMENTS_HIDDEN 0x40 /* 0x2ec bit 6 (MenuWidget_HideContentElements.c:11) */

/* kind 12 */
#define MENU_WIDGET_ITEM_ICON_TEXT_ROW_SIZE 6
#define MENU_WIDGET_ITEM_ICON_TEXT_ROW_COUNT 3       /* the decode appends at most 3 entries when its includeFourthEntry is 0 */
                                                    /* (src/main/MenuWidgetEntryFilteringRuntime.c:72-86, :87), and the */
                                                    /* list passes 0 (MenuWidget_PopulateItemIconTextList.c:64); the record */
                                                    /* holds 4 (MENU_WIDGET_ENTRY_RESULT_VALUES_ENTRY_COUNT). Capacity of */
                                                    /* +0x88..+0xa7 is not proven beyond 3. */
#define MENU_WIDGET_ITEM_ICON_TEXT_LIST_NO_ENTRY 0xffff /* MenuWidget_DrawItemIconTextListItem.c:15; MenuWidget_PopulateItemIconTextList.c:32 */
#define MENU_WIDGET_ITEM_ICON_TEXTURE_BUFFER_SIZE 0x300 /* MenuWidget_HandleItemIconTextListMessage.c:47 */
#define MENU_WIDGET_ITEM_ICON_TEXTURE_SLOT_SIZE 0x80 /* MenuWidget_DrawItemIconTextListItem.c:39, :41 */

/* kind 0x12 */
#define MENU_WIDGET_INDEXED_MESSAGE_OFFSET_COUNT 0x48 /* most indices built, variant 1 (MenuWidget_HandleIndexedMessageHostMessage.c:57) */

struct UiList;
struct MenuWidgetTextChoice;
struct MenuWidgetList;
struct MenuWidgetTextRow;
struct MenuWidgetIndexedTextPanel;
struct MenuWidgetContentPanel;
struct MenuWidgetContentLists;
struct MenuWidgetNumberRow;

/* ------------------------------------------------------------ shared records */

/* One decoded entry (written by src/main/MenuWidgetEntryFilteringRuntime.c:73-89). */
typedef struct MenuWidgetDecodedEntryRecord {
    u16 value;                      /* 0x00 src/main/MenuWidgetEntryFilteringRuntime.c:73; icon id */
                                    /*      (MenuWidget_RefreshContentLists.c:26) */
    u8 code;                        /* 0x02 src/main/MenuWidgetEntryFilteringRuntime.c:74 */
    u8 unk_03;                      /* 0x03 */
} MenuWidgetDecodedEntryRecord;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetDecodedEntryRecord, 4);

/*
 * What MenuWidget_DecodeEntryResultValues fills (0x1e bytes cleared,
 * src/main/MenuWidgetEntryFilteringRuntime.c:64-96); defined there locally
 * (:21-28). The composite menu keeps one (MenuWidgetCompositeMenu.entryResultValues)
 * and hands it to its content lists as iconTextSource.
 */
typedef struct MenuWidgetEntryResultValues {
    u16 unk_00;                     /* 0x00 src/main/MenuWidgetEntryFilteringRuntime.c:68; tested :127 */
    u16 unk_02;                     /* 0x02 src/main/MenuWidgetEntryFilteringRuntime.c:69; tested :128 */
    u8 unk_04;                      /* 0x04 src/main/MenuWidgetEntryFilteringRuntime.c:70; tested :129 */
    u8 entryCount;                  /* 0x05 src/main/MenuWidgetEntryFilteringRuntime.c:71, :75; icon count */
                                    /*      (MenuWidget_RefreshContentLists.c:30) */
    MenuWidgetDecodedEntryRecord entries[MENU_WIDGET_ENTRY_RESULT_VALUES_ENTRY_COUNT]; /* 0x06 src/main/MenuWidgetEntryFilteringRuntime.c:72-90 */
    s16 values[4];                  /* 0x16 src/main/MenuWidgetEntryFilteringRuntime.c:92-95; tested :134 */
} MenuWidgetEntryResultValues;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetEntryResultValues, MENU_WIDGET_ENTRY_RESULT_VALUES_SIZE);

/*
 * The entry group summary MenuWidget_BuildEntryGroupSummaryFromRecords fills
 * (0x1c bytes cleared, src/main/MenuWidgetSavedEntryStateRuntime.c:170-203).
 * The clan pub window keeps one (clan_pub.h); its users take this type.
 */
typedef struct MenuWidgetEntryGroupSummaryFlags {
    s32 containsIneligibleEntry : 1; /* bit 0 src/main/MenuWidgetSavedEntryStateRuntime.c:138, :146, :176; :166 */
    s32 additionalFlag : 1;         /* bit 1 entry definition unk_62 != 0 (src/main/MenuWidgetSavedEntryStateRuntime.c:182); */
                                    /*       ClanPubWindow.c:353, ClanPub_ApplyEntryEvaluationResults.c:32 (signed) */
    s32 unk_14_2 : 30;              /* bits 2-31 */
} MenuWidgetEntryGroupSummaryFlags;

typedef struct MenuWidgetEntryGroupSummary {
    u8 groupId;                     /* 0x00 src/main/MenuWidgetSavedEntryStateRuntime.c:180 */
    u8 entryCount;                  /* 0x01 src/main/MenuWidgetSavedEntryStateRuntime.c:173, :193; 1 when additionalFlag */
                                    /*      (ClanPubWindow.c:354); ClanPub_UpdateEntries.c:10, ClanPub_ApplyEntryEvaluationResults.c:39 */
    u16 representativeEntryId;      /* 0x02 src/main/MenuWidgetSavedEntryStateRuntime.c:174, :190 */
    u16 entryIds[MENU_WIDGET_ENTRY_GROUP_SUMMARY_ID_COUNT]; /* 0x04 src/main/MenuWidgetSavedEntryStateRuntime.c:175, :188; */
                                    /*      ClanPub_UpdateEntries.c:16, ClanPubWindow.c:107 */
    union {
        u32 flagsWord;              /* 0x14 */
        MenuWidgetEntryGroupSummaryFlags flags;
    };
    u8 resultCode;                  /* 0x18 src/main/MenuWidgetSavedEntryStateRuntime.c:156-160, :177 */
    u8 unk_19[3];                   /* 0x19 */
} MenuWidgetEntryGroupSummary;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetEntryGroupSummary, MENU_WIDGET_ENTRY_GROUP_SUMMARY_SIZE);
struct MenuWidgetHitRegion;

/* ------------------------------------------------------------------ kind 11 */

typedef struct MenuWidgetScrollIndicator {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_SCROLL_INDICATOR (MenuWidget_HandleScrollIndicatorMessage.c:23); */
                                    /*      lifecycle bits 0-4 :38, :44-55 */
} MenuWidgetScrollIndicator;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetScrollIndicator, MENU_WIDGET_SCROLL_INDICATOR_SIZE);

/* ------------------------------------------------------------------ kind 12 */

/* One row of the item icon text list (MenuWidget_PopulateItemIconTextList.c:70-77). */
typedef struct MenuWidgetItemIconTextRow {
    u16 messageId;                  /* 0x00 decoded entry value + 0x2af8 (MenuWidget_PopulateItemIconTextList.c:72); */
                                    /*      MenuWidget_DrawItemIconTextListItem.c:44 */
    u16 itemId;                     /* 0x02 decoded entry value (MenuWidget_PopulateItemIconTextList.c:74); */
                                    /*      MenuWidget_DrawItemIconTextListItem.c:40 */
    u8 iconMode;                    /* 0x04 1 (MenuWidget_PopulateItemIconTextList.c:75); 0 hides, 1 shows the icon */
                                    /*      (MenuWidget_DrawItemIconTextListItem.c:19-28) */
    u8 entryCode;                   /* 0x05 the decoded entry's code byte (MenuWidget_PopulateItemIconTextList.c:77, */
                                    /*      src/main/MenuWidgetEntryFilteringRuntime.c:74); no reader */
} MenuWidgetItemIconTextRow;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetItemIconTextRow, MENU_WIDGET_ITEM_ICON_TEXT_ROW_SIZE);

typedef struct MenuWidgetItemIconTextList {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_ITEM_ICON_TEXT_LIST (MenuWidget_HandleItemIconTextListMessage.c:36); */
                                    /*      lifecycle bits 0-4 :47, :74-87 */
    u16 entryId;                    /* 0x84 0xffff = none (MenuWidget_PopulateItemIconTextList.c:31); */
                                    /*      MenuWidget_DrawItemIconTextListItem.c:15, MenuWidget_PopulateItemIconTextList.c:64 */
    u8 rowCount;                    /* 0x86 MenuWidget_PopulateItemIconTextList.c:62, :79; item count :84 */
    u8 unk_87;                      /* 0x87 */
    MenuWidgetItemIconTextRow rows[MENU_WIDGET_ITEM_ICON_TEXT_ROW_COUNT]; /* 0x88 MenuWidget_PopulateItemIconTextList.c:68-77; */
                                    /*      MenuWidget_DrawItemIconTextListItem.c:18 */
    u8 unk_9a[0xe];                 /* 0x9a */
    u8 *iconTextureBuffer;          /* 0xa8 Mem_AllocFromHeap(5, 0x300) (MenuWidget_HandleItemIconTextListMessage.c:47), freed there */
                                    /*      :89-94; 0x80 per visible row (MenuWidget_DrawItemIconTextListItem.c:39) */
    UiList *rowList;                /* 0xac child list of element 8 (MenuWidget_HandleItemIconTextListMessage.c:43-45); */
                                    /*      MenuWidget_HandleItemIconTextListMessage.c:55, MenuWidget_DrawItemIconTextListItem.c:30, */
                                    /*      MenuWidget_PopulateItemIconTextList.c:84 */
    u32 resourceLoadGroup;          /* 0xb0 ResourceLoad_Start (MenuWidget_HandleItemIconTextListMessage.c:49); :54, released :95-97 */
} MenuWidgetItemIconTextList;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetItemIconTextList, MENU_WIDGET_ITEM_ICON_TEXT_LIST_SIZE);

/* ------------------------------------------------------------------ kind 14 */

/* +0x8c..+0x9b has the layout of MenuWidgetMaskedIconList +0x8c..+0x9b
 * (menu_widget_grid.h): the list element's header x/y/width/height, then a
 * visible rect set by the same -offset, +0x100/+0xc0 code
 * (MenuWidget_SetListHostScrollOffset.c:8-13,
 * MenuWidget_SetMaskedIconListScrollOffset.c:8-13). Kind 13's names come from
 * its readers; here these fields have writers only. */
typedef struct MenuWidgetListHost {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_LIST_HOST (MenuWidget_HandleListHostMessage.c:35); */
                                    /*      lifecycle bits 0-4 :51, :78, :102-104, :114-116 */
    UiList *list;                   /* 0x84 child list of element 7 (MenuWidget_HandleListHostMessage.c:43); :44-45, :50, :62-63 */
    s16 listRowCount;               /* 0x88 the list's rowCount at init (MenuWidget_HandleListHostMessage.c:44); no reader */
    s16 listColumnCount;            /* 0x8a the list's columnCount at init (MenuWidget_HandleListHostMessage.c:45); no reader */
    s16 listElementX;               /* 0x8c element 7's header.x (MenuWidget_HandleListHostMessage.c:46); no reader */
    s16 listElementY;               /* 0x8e element 7's header.y (MenuWidget_HandleListHostMessage.c:47); no reader */
    u16 listElementWidth;           /* 0x90 element 7's header.widthBits (MenuWidget_HandleListHostMessage.c:48); no reader */
    u16 listElementHeight;          /* 0x92 element 7's header.heightBits (MenuWidget_HandleListHostMessage.c:49); no reader */
    s16 visibleLeft;                /* 0x94 -x (MenuWidget_SetListHostScrollOffset.c:10); no reader */
    s16 visibleTop;                 /* 0x96 -y (MenuWidget_SetListHostScrollOffset.c:12); no reader */
    s16 visibleRight;               /* 0x98 left + 0x100 (MenuWidget_SetListHostScrollOffset.c:11); no reader */
    s16 visibleBottom;              /* 0x9a top + 0xc0 (MenuWidget_SetListHostScrollOffset.c:13); no reader */
} MenuWidgetListHost;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetListHost, MENU_WIDGET_LIST_HOST_SIZE);

/* ------------------------------------------------------------- kinds 15, 16 */

/* +0x84..+0xb7 of both cell overlays. The object's rect x/y is
 * position + origin (MenuWidget_ApplyCellOverlayPosition.c:8-9,
 * MenuWidget_ApplyOscillatingCellOverlayPosition.c:8-9). A move runs one
 * LineStepper per axis with time as Y and the coordinate as X
 * (MenuWidget_StartCellOverlayMove.c:25-29); a zero-length move clears both
 * (:18-19). */
typedef struct MenuWidgetCellOverlayMotion {
    s16 positionX;                  /* 0x00 (+0x84) MenuWidget_StartCellOverlayMove.c:20; stepperX.currentX */
                                    /*      (MenuWidget_StepCellOverlayPosition.c:13); MenuWidget_ApplyCellOverlayPosition.c:8 */
    s16 positionY;                  /* 0x02 (+0x86) MenuWidget_StartCellOverlayMove.c:21; MenuWidget_StepCellOverlayPosition.c:18; */
                                    /*      MenuWidget_ApplyCellOverlayPosition.c:9 */
    s16 originX;                    /* 0x04 (+0x88) the grid's scroll offset (MenuWidget_SetCellOverlayOrigin.c:10, */
                                    /*      MenuWidget_ApplyGridScrollOffset.c:25); MenuWidget_ApplyCellOverlayPosition.c:8 */
    s16 originY;                    /* 0x06 (+0x8a) MenuWidget_SetCellOverlayOrigin.c:11; MenuWidget_ApplyCellOverlayPosition.c:9 */
    LineStepper stepperX;           /* 0x08 (+0x8c) MenuWidget_StartCellOverlayMove.c:18, :26; MenuWidget_StepCellOverlayPosition.c:10-13 */
    LineStepper stepperY;           /* 0x1e (+0xa2) MenuWidget_StartCellOverlayMove.c:19, :29; MenuWidget_StepCellOverlayPosition.c:15-18 */
} MenuWidgetCellOverlayMotion;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetCellOverlayMotion, MENU_WIDGET_CELL_OVERLAY_MOTION_SIZE);

typedef struct MenuWidgetCellOverlay {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_CELL_OVERLAY (MenuWidget_HandleCellOverlayMessage.c:19); */
                                    /*      lifecycle bits 0-4 :26, :35-47 */
    MenuWidgetCellOverlayMotion motion; /* 0x84 */
} MenuWidgetCellOverlay;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetCellOverlay, MENU_WIDGET_CELL_OVERLAY_SIZE);

/* MenuWidgetOscillatingCellOverlay.oscillationPhase (MenuWidget_UpdateCellOverlayOscillation.c:15-25) */
#define MENU_WIDGET_CELL_OVERLAY_PHASE_RISE 0     /* angle 0 -> 0x4000 over the phase */
#define MENU_WIDGET_CELL_OVERLAY_PHASE_FALL 1     /* angle 0x4000 -> 0 */
#define MENU_WIDGET_CELL_OVERLAY_PHASE_REST 2     /* angle 0 */
#define MENU_WIDGET_CELL_OVERLAY_PHASE_COUNT 3    /* wraps to 0 (MenuWidget_UpdateCellOverlayOscillation.c:31-32) */

typedef struct MenuWidgetOscillatingCellOverlay {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_OSCILLATING_CELL_OVERLAY */
                                    /*      (MenuWidget_HandleOscillatingCellOverlayMessage.c:24); lifecycle bits 0-4 :35, :45-59 */
    MenuWidgetCellOverlayMotion motion; /* 0x84 MenuWidget_StartOscillatingCellOverlayMove.c, MenuWidget_StepOscillatingCellOverlayPosition.c */
    s16 elementBaseX;               /* 0xb8 element 0's x at init (MenuWidget_HandleOscillatingCellOverlayMessage.c:33); no reader */
    s16 elementBaseY;               /* 0xba element 0's y at init (MenuWidget_HandleOscillatingCellOverlayMessage.c:34); */
                                    /*      element y = base + sine (MenuWidget_UpdateCellOverlayOscillation.c:28) */
    u8 oscillationPhase;            /* 0xbc MENU_WIDGET_CELL_OVERLAY_PHASE_* (MenuWidget_UpdateCellOverlayOscillation.c:14-15, :31-32) */
    u8 oscillationFrame;            /* 0xbd frame within the phase (MenuWidget_UpdateCellOverlayOscillation.c:17, :29-30) */
    u8 unk_be[2];                   /* 0xbe */
} MenuWidgetOscillatingCellOverlay;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetOscillatingCellOverlay, MENU_WIDGET_OSCILLATING_CELL_OVERLAY_SIZE);

/* ------------------------------------------------------------------ kind 17 */

/* MenuWidgetTextPanelHost +0x80. The handler reads bit 5 signed
 * (MenuWidget_HandleTextPanelHostMessage.c:41). */
typedef struct MenuWidgetTextPanelHostFlags {
    s32 ready : 1;                  /* bit 0 MenuWidget_HandleTextPanelHostMessage.c:35 */
    s32 closeRequested : 1;         /* bit 1 MenuWidget_HandleTextPanelHostMessage.c:38-40 */
    s32 closing : 1;                /* bit 2 MenuWidget_CloseTree.c:7, :31 (any kind) */
    s32 closed : 1;                 /* bit 3 MenuWidget_HandleTextPanelHostMessage.c:43, :54 */
    s32 destroyWhenClosed : 1;      /* bit 4 MenuWidget_HandleTextPanelHostMessage.c:44, :55 */
    s32 hidden : 1;                 /* bit 5 visible == 0 (MenuWidget_SetTextPanelHostVisibility.c:7); a close then */
                                    /*       completes at once (MenuWidget_HandleTextPanelHostMessage.c:41-46) */
    s32 unk_80_6 : 26;              /* bits 6-31 */
} MenuWidgetTextPanelHostFlags;

typedef struct MenuWidgetTextPanelHost {
    union {
        MenuWidgetObject widget;    /* 0x00 kind MENU_WIDGET_KIND_TEXT_PANEL_HOST (MenuWidget_HandleTextPanelHostMessage.c:24) */
        struct {
            UiObj object;           /* 0x00 */
            u8 kind;                /* 0x7c */
            u8 unk_7d[3];           /* 0x7d */
            union {
                u32 lifecycleWord;  /* 0x80 cleared at init (MenuWidget_HandleTextPanelHostMessage.c:25) */
                MenuWidgetTextPanelHostFlags flags;
            };
        };
    };
    s16 messageId;                  /* 0x84 MenuWidget_SetTextPanelHostMessage.c:7; no reader */
    u8 unk_86[2];                   /* 0x86 */
} MenuWidgetTextPanelHost;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetTextPanelHost, MENU_WIDGET_TEXT_PANEL_HOST_SIZE);

/* ------------------------------------------------------- kinds 0, 2 and 6 */

/*
 * The +0x80 word of the kinds whose bit 5 is interactionSuppressed (kinds 0,
 * 2 and 6). Bits 0-4 are MenuWidgetLifecycleFlags. Content lists: bit 5 blocks
 * focus input (MenuWidget_HandleContentListsMessage.c:228).
 */
typedef struct MenuWidgetInteractiveLifecycleFlags {
    s32 ready : 1;                  /* bit 0 MenuWidget_HandleListSelectionMessage.c:141 (all children ready), */
                                    /*       MenuWidget_HandleListMessage.c:97; MenuWidget_HandleListSelectionMessage.c:124, :178 */
    s32 closeRequested : 1;         /* bit 1 MenuWidget_HandleListSelectionMessage.c:143, :154; MenuWidget_HandleListMessage.c:100, :102 */
    s32 closing : 1;                /* bit 2 MenuWidget_CloseTree.c:31 */
    s32 closed : 1;                 /* bit 3 MenuWidget_HandleListSelectionMessage.c:279; MenuWidget_HandleListMessage.c:120 */
    s32 destroyWhenClosed : 1;      /* bit 4 MenuWidget_HandleListSelectionMessage.c:280-282; MenuWidget_HandleListMessage.c:121 */
    s32 interactionSuppressed : 1;  /* bit 5 MenuWidget_SetInteractionEnabled.c:14 (on the host from */
                                    /*       src/main/MenuWidgetTimedEntryFlowRuntime.c:469, :521; on the list from */
                                    /*       MenuWidget_HandleListSelectionMessage.c:121); read MenuWidget_HandleListSelectionMessage.c:123, :179, */
                                    /*       MenuWidget_HandleListMessage.c:100, :106 */
    s32 unk_80_6 : 26;              /* bits 6-31 */
} MenuWidgetInteractiveLifecycleFlags;

/* MenuWidgetListSelectionHost +0xb8, cleared at init (MenuWidget_HandleListSelectionMessage.c:71) */
typedef struct MenuWidgetListSelectionHostCloseFlags {
    s32 childrenClosePending : 1;   /* bit 0 MenuWidget_HandleListSelectionMessage.c:155, :167; :156 */
    s32 unk_b8_1 : 31;              /* bits 1-31 */
} MenuWidgetListSelectionHostCloseFlags;

/*
 * Kind 0: the list selection host. Children: the text choice (kind 1) at
 * 0xac, an indexed text panel (kind 3) at 0xb0 and the list (kind 2) at 0xb4;
 * MenuWidget_CloseTree clears resultCode and closes the three
 * (MenuWidget_CloseTree.c:11-14).
 */
typedef struct MenuWidgetListSelectionHost {
    union {
        MenuWidgetObject widget;    /* 0x00 kind MENU_WIDGET_KIND_LIST_SELECTION_HOST */
        struct {
            UiObj object;           /* 0x00 */
            u8 kind;                /* 0x7c */
            u8 unk_7d[3];           /* 0x7d */
            union {
                u32 lifecycleWord;  /* 0x80 cleared at init (MenuWidget_HandleListSelectionMessage.c:70) */
                MenuWidgetInteractiveLifecycleFlags flags;
            };
        };
    };
    u8 presetIndex;                 /* 0x84 init arg (MenuWidget_HandleListSelectionMessage.c:73); :80, :100, :106; u8 vs u16 values */
                                    /*      by it (MenuWidget_ApplyListSelectionState.c:52, MenuWidget_CopyListSelectionSnapshot.c:23, */
                                    /*      MenuWidget_RefreshListSelectionRecords.c:19) */
    u8 viewIndex;                   /* 0x85 MenuWidget_HandleListSelectionMessage.c:86, :229-232; :106, :233 */
    u8 viewCount;                   /* 0x86 MenuWidget_HandleListSelectionMessage.c:87; :102, :230 */
    u8 resultCode;                  /* 0x87 1 on the list's confirm event 0x8001, 2 on its cancel event 0x8002 (src/main/UiList_HandleInput.c:38, :46; */
                                    /*      MenuWidget_HandleListSelectionMessage.c:263, :269) or key 2 on an empty record (:246-247); */
                                    /*      0 (:72, :95, MenuWidget_CloseTree.c:11); MenuWidget_TryGetListSelectionResult.c:5 */
    u8 textPanelId;                 /* 0x88 0x60 at init (MenuWidget_HandleListSelectionMessage.c:78); :111, :114, :153 */
    u8 unk_89;                      /* 0x89 */
    MenuWidgetListSelectionSnapshot restoredSelection; /* 0x8a copied from the init message's snapshot, else cleared */
                                    /*      (MenuWidget_HandleListSelectionMessage.c:63-68; the flows pass listSelectionSnapshot, */
                                    /*      src/main/MenuWidgetTimedEntryFlowRuntime.c:263, src/main/MenuWidgetCompositeListFlowRuntime.c:278); */
                                    /*      applied to the workspace MenuWidget_ApplyListSelectionState.c:15-78 */
    MenuWidgetListSelectionWorkspace *selectionWorkspace; /* 0xa8 init arg (MenuWidget_HandleListSelectionMessage.c:74), cleared :79; */
                                    /*      MenuWidget_CopyListSelectionSnapshot.c:13, MenuWidget_TryGetListSelectionResult.c:18 */
    struct MenuWidgetTextChoice *textChoice; /* 0xac MenuWidget_CreateTextChoice (MenuWidget_HandleListSelectionMessage.c:100); */
                                    /*      its hit rects :190; MenuWidget_CloseTree.c:12 */
    struct MenuWidgetIndexedTextPanel *indexedTextPanel; /* 0xb0 MenuWidget_CreateIndexedTextPanel (MenuWidget_HandleListSelectionMessage.c:106); */
                                    /*      :234; MenuWidget_CloseTree.c:13 */
    struct MenuWidgetList *contentList; /* 0xb4 MenuWidget_CreateList (MenuWidget_HandleListSelectionMessage.c:111); */
                                    /*      MenuWidget_TryGetListSelectionResult.c:20, MenuWidget_SetNestedListHitTestEnabled.c:5, */
                                    /*      MenuWidget_RefreshListSelectionRecords.c:81, MenuWidget_CloseTree.c:14 */
    union {
        u32 closeWord;              /* 0xb8 cleared at init (MenuWidget_HandleListSelectionMessage.c:71) */
        MenuWidgetListSelectionHostCloseFlags closeFlags;
    };
} MenuWidgetListSelectionHost;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetListSelectionHost, MENU_WIDGET_LIST_SELECTION_HOST_SIZE);

/* Kind 1: the host's record tabs, one text element and hit rect per record. */
typedef struct MenuWidgetTextChoice {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_TEXT_CHOICE */
    u8 hitRects[MENU_WIDGET_HIT_RECTS_SIZE]; /* 0x84 one per choice, flag 4 (MenuWidget_HandleTextChoiceMessage.c:87, :99); */
                                    /*      HitRects_FindAt MenuWidget_HandleListSelectionMessage.c:190 */
    u8 presetIndex;                 /* 0x1c8 init arg (MenuWidget_HandleTextChoiceMessage.c:85); :93, */
                                    /*       MenuWidget_CollectTextChoiceElements.c:8, MenuWidget_SetTextChoiceSelection.c:14 */
    u8 selectedIndex;               /* 0x1c9 MenuWidget_SetTextChoiceSelection.c:15; no reader found */
    u8 unk_1ca[2];                  /* 0x1ca */
} MenuWidgetTextChoice;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetTextChoice, MENU_WIDGET_TEXT_CHOICE_SIZE);

/* Kind 2: the host's content list, a layout whose element 0xf is a UiList. */
typedef struct MenuWidgetList {
    union {
        MenuWidgetObject widget;    /* 0x00 kind MENU_WIDGET_KIND_LIST */
        struct {
            UiObj object;           /* 0x00 */
            u8 kind;                /* 0x7c */
            u8 unk_7d[3];           /* 0x7d */
            union {
                u32 lifecycleWord;  /* 0x80 cleared at init (MenuWidget_HandleListMessage.c:77) */
                MenuWidgetInteractiveLifecycleFlags flags;
            };
        };
    };
    u8 presetIndex;                 /* 0x84 init arg (MenuWidget_HandleListMessage.c:44); MenuWidget_ConfigureListRecordGrid.c:15, :19, */
                                    /*      MenuWidget_AdjustListViewport.c:29 */
    u8 unk_85[3];                   /* 0x85 */
    MenuWidgetListSelectionRecord record; /* 0x88 copy of the applied record (MenuWidget_ApplyListRecord.c:10); contentSelector */
                                    /*      MenuWidget_DrawListRow.c:22, :35, MenuWidget_GetListPayloadValue.c:26, */
                                    /*      MenuWidget_DrawEntryValueListItem.c:60; values MenuWidget_GetListPayloadValue.c:28, :31, */
                                    /*      MenuWidget_DrawEntryValueListItem.c:28 */
    u8 hitRects[MENU_WIDGET_HIT_RECTS_SIZE]; /* 0x94 UiList_InitHitRects (MenuWidget_HandleListMessage.c:80); :96, :117 */
    UiList *listState;              /* 0x1d8 layout element 0xf's child list (MenuWidget_HandleListMessage.c:67-68); */
                                    /*       MenuWidget_ConfigureListRecordGrid.c:18, MenuWidget_DrawListRow.c:52, */
                                    /*       MenuWidget_GetListPayloadValue.c:21, MenuWidget_GetListVisibleColumnBaseIndex.c:18 */
} MenuWidgetList;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetList, MENU_WIDGET_LIST_SIZE);

/* Kind 7: the composite menu's page number row (MenuWidget_HandleCompositeMenuMessage.c:132). */
typedef struct MenuWidgetNumberRow {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_NUMBER_ROW */
    u8 value;                       /* 0x84 init arg (MenuWidget_HandleNumberRowMessage.c:56), MenuWidget_SetNumberRowValue.c:14; */
                                    /*      digits MenuWidget_HandleNumberRowMessage.c:57-58 */
    u8 imageOffset;                 /* 0x85 init arg (MenuWidget_HandleNumberRowMessage.c:55), MenuWidget_UpdateNumberRowImage.c:14 */
                                    /*      (texture rect imageOffset + 0x20, :15); MenuWidget_HandleNumberRowMessage.c:59 */
    u8 unk_86[2];                   /* 0x86 */
    u8 hitRects[MENU_WIDGET_HIT_RECTS_SIZE]; /* 0x88 the row's rect, flag 8 (MenuWidget_HandleNumberRowMessage.c:61, :66); :74-75, :85-86; */
                                    /*      HitRects_FindAt src/ov007/MenuWidget_HandleCompositeMenuInput.c:52 */
} MenuWidgetNumberRow;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetNumberRow, MENU_WIDGET_NUMBER_ROW_SIZE);

/* Kind 8: the composite menu's touch region (MenuWidget_HandleCompositeMenuMessage.c:138). */
typedef struct MenuWidgetHitRegion {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_HIT_REGION */
    u8 hitRects[MENU_WIDGET_HIT_RECTS_SIZE]; /* 0x84 the region's rect, flag 2 (MenuWidget_HandleHitRegionMessage.c:51, :56); :64-65, :75-76; */
                                    /*      HitRects_FindAt MenuWidget_MapTouchHitToPadInput.c:16 (composite menu hitRegion, */
                                    /*      MenuWidget_HandleCompositeMenuMessage.c:138) */
} MenuWidgetHitRegion;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetHitRegion, MENU_WIDGET_HIT_REGION_SIZE);

/* MenuWidgetTextRow +0x80 */
typedef struct MenuWidgetTextRowFlags {
    s32 ready : 1;                  /* bit 0 MenuWidget_HandleTextRowMessage.c:77 */
    s32 closeRequested : 1;         /* bit 1 MenuWidget_HandleTextRowMessage.c:80, :82 */
    s32 closing : 1;                /* bit 2 MenuWidget_CloseTree.c:31 */
    s32 closed : 1;                 /* bit 3 MenuWidget_HandleTextRowMessage.c:89 */
    s32 destroyWhenClosed : 1;      /* bit 4 MenuWidget_HandleTextRowMessage.c:90 */
    s32 childHidden : 1;            /* bit 5 element 0xb hidden (MenuWidget_SetTextRowChildVisibility.c:8-9); no reader found */
    s32 unk_80_6 : 26;              /* bits 6-31 */
} MenuWidgetTextRowFlags;

/* Kind 9: the content lists' attached text row (MenuWidget_HandleContentListsMessage.c:190). */
typedef struct MenuWidgetTextRow {
    union {
        MenuWidgetObject widget;    /* 0x00 kind MENU_WIDGET_KIND_TEXT_ROW */
        struct {
            UiObj object;           /* 0x00 */
            u8 kind;                /* 0x7c */
            u8 unk_7d[3];           /* 0x7d */
            union {
                u32 lifecycleWord;  /* 0x80 cleared at init (MenuWidget_HandleTextRowMessage.c:58) */
                MenuWidgetTextRowFlags flags;
            };
        };
    };
    u8 hitRects[MENU_WIDGET_HIT_RECTS_SIZE]; /* 0x84 the row's rect, flag 8 (MenuWidget_HandleTextRowMessage.c:64, :69); :76, :86; */
                                    /*      HitRects_HasOtherHitAt / HitRects_FindAt MenuWidget_HandleListFocusInput.c:44-45, :78 */
    u8 rowIndex;                    /* 0x1c8 init arg (MenuWidget_HandleTextRowMessage.c:59); y = height * rowIndex + originY (:63) */
    u8 unk_1c9;                     /* 0x1c9 */
    u16 messageId;                  /* 0x1ca init arg (MenuWidget_HandleTextRowMessage.c:60); element 0xa's text (:61) */
} MenuWidgetTextRow;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetTextRow, MENU_WIDGET_TEXT_ROW_SIZE);

/* MenuWidgetContentLists +0x2ec; cleared at init (MenuWidget_HandleContentListsMessage.c:130) */
typedef struct MenuWidgetContentListsViewFlags {
    s32 hasLeadingTextRow : 1;      /* bit 0 MenuWidget_SetupIconTextList.c:36, :44; */
                                    /*       MenuWidget_DrawIconTextListItem.c:27 */
    s32 contentViewEnabled : 1;     /* bit 1 1 at init (MenuWidget_HandleContentListsMessage.c:150); */
                                    /*       MenuWidget_SetContentViewGate.c:5; */
                                    /*       MenuWidget_ConfigureActiveContentView.c:22, MenuWidget_RefreshContentListView.c:21 */
    s32 textRowVisibilityRequest : 1; /* bit 2 MenuWidget_SetAttachedTextRowVisibility.c:5; */
                                    /*       MenuWidget_HandleContentListsMessage.c:236, :243; MenuWidget_TryReadContentSelectionResult.c:23 */
    s32 closeSoundSuppressed : 1;   /* bit 3 MenuWidget_SetContentCloseSoundEnabled.c:7; */
                                    /*       MenuWidget_HandleContentListsMessage.c:275 */
    s32 attachedRowHideOnSelectionPending : 1; /* bit 4 MenuWidget_HandleContentListsMessage.c:236-237, :246; */
                                    /*       MenuWidget_HandleListFocusInput.c:73 */
    s32 suppressAttachedRowTouchConfirm : 1; /* bit 5 MenuWidget_HandleContentListsMessage.c:131; */
                                    /*       MenuWidget_HandleListFocusInput.c:46, :106 */
    s32 contentElementsHidden : 1;  /* bit 6 MENU_WIDGET_CONTENT_FLAG_ELEMENTS_HIDDEN (MenuWidget_HideContentElements.c:11); */
                                    /*       MenuWidget_DrawStringListRow.c:14, MenuWidget_DrawUnitPreviewListRow.c:45, */
                                    /*       MenuWidget_DrawIconTextListItem.c:35 (its hideIconTextRowElements) */
    s32 unk_2ec_7 : 25;             /* bits 7-31 */
} MenuWidgetContentListsViewFlags;

/* One icon text list row, built by MenuWidget_SetupIconTextList.c:39-52. */
typedef struct MenuWidgetContentIconTextRow {
    u16 messageId;                  /* 0x00 MenuWidget_SetupIconTextList.c:40, :50; MenuWidget_DrawIconTextListItem.c:45 */
    u8 rowKind;                     /* 0x02 0 leading text row, 1 icon row (MenuWidget_SetupIconTextList.c:41, :51); */
                                    /*      MenuWidget_DrawIconTextListItem.c:22 */
    u8 displayedValue;              /* 0x03 MenuWidget_SetupIconTextList.c:42, :52; MenuWidget_DrawIconTextListItem.c:51 */
} MenuWidgetContentIconTextRow;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetContentIconTextRow, 4);

/* One unit preview, filled by MenuWidget_CollectEntryPreviews
 * (MenuWidget_SetupUnitPreviewList.c:37): copied field by field from
 * ClanPub_CopyEntryPrefixes (MenuWidget_CollectEntryPreviews.c:35-41) or built
 * by MenuWidget_InitializeEntryPreview (MenuWidget_CollectEntryPreviews.c:51);
 * 0x20 stride (MenuWidget_DrawUnitPreviewListRow.c:38: 0x314 + rowIndex * 0x20;
 * MenuWidget_InitializeEntryPreview.c:16). */
typedef struct MenuWidgetContentPreviewEntry {
    u16 entryId;                    /* 0x00 MenuWidget_InitializeEntryPreview.c:17; MenuWidget_DrawUnitPreviewListRow.c:65, :97 */
    u8 messageOffset;               /* 0x02 MenuWidget_InitializeEntryPreview.c:18; + 0xfa0 (MenuWidget_DrawUnitPreviewListRow.c:110) */
    u8 indicatorCount;              /* 0x03 the entry definition's (MenuWidget_InitializeEntryPreview.c:19); */
                                    /*      MenuWidget_DrawUnitPreviewListRow.c:137 */
    u8 unitCount;                   /* 0x04 UnitList_CollectUnits result (MenuWidget_InitializeEntryPreview.c:23, :36); */
                                    /*      indicators below it use rect 0x44 (MenuWidget_DrawUnitPreviewListRow.c:138) */
    u8 animationVariant;            /* 0x05 MenuWidget_InitializeEntryPreview.c:22; MenuWidget_CollectEntryPreviews.c:40 copies it */
    u8 unk_06[2];                   /* 0x06 */
    u32 units[6];                   /* 0x08 UnitList_CollectUnits, up to 6 (MenuWidget_InitializeEntryPreview.c:23, :27-31); */
                                    /*      units[0]: ResourceLoad_FindUnitByKey key (MenuWidget_SetupUnitPreviewList.c:42-43), */
                                    /*      Unit_GetProperty unit (MenuWidget_DrawUnitPreviewListRow.c:56-60) */
} MenuWidgetContentPreviewEntry;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetContentPreviewEntry, 0x20);

typedef struct MenuWidgetContentLists {
    union {
        MenuWidgetObject widget;    /* 0x00 kind MENU_WIDGET_KIND_CONTENT_LISTS */
        struct {
            UiObj object;           /* 0x00 */
            u8 kind;                /* 0x7c MenuWidget_HandleContentListsMessage.c:128; MenuWidget_TryReadContentSelectionResult.c:10 */
            u8 unk_7d[3];           /* 0x7d */
            union {
                u32 lifecycleWord;  /* 0x80 cleared at init (MenuWidget_HandleContentListsMessage.c:129) */
                MenuWidgetInteractiveLifecycleFlags flags;
            };
        };
    };
    u8 contentMode;                 /* 0x84 0 or 1 (preset; MenuWidget_CreatePresetContentLists.c:23); */
                                    /*      MenuWidget_CopyContentListsParameters.c:10; MenuWidget_HandleContentListsMessage.c:152 */
    u8 resultCode;                  /* 0x85 MenuWidget_HandleContentListsMessage.c:149, :240, :261, :265; */
                                    /*      MenuWidget_HandleListFocusInput.c:56, :102; MenuWidget_TryReadContentSelectionResult.c:21, :30 */
    u8 menuKind;                    /* 0x86 MenuWidget_CopyContentListsParameters.c:11; MenuWidget_HandleContentListsMessage.c:138, :156 */
    u8 viewIndex;                   /* 0x87 0-3 (MenuWidget_SetContentListView.c:4-5); MenuWidget_CopyContentListsParameters.c:12; */
                                    /*      MenuWidget_ConfigureActiveContentView.c:22, :53; MenuWidget_HandleContentListsMessage.c:211 */
    u16 contentId;                  /* 0x88 MenuWidget_CopyContentListsParameters.c:13; MenuWidget_SetupUnitPreviewList.c:37; */
                                    /*      entry id for MenuWidget_UpdateEntryDetailMessages.c:15 */
    u8 unk_8a[2];                   /* 0x8a */
    u8 hitRects[MENU_WIDGET_HIT_RECTS_SIZE]; /* 0x8c HitRects_Register/_Unregister (MenuWidget_HandleContentListsMessage.c:201, :271); */
                                    /*      HitRects_Init/_Add (MenuWidget_RefreshContentListView.c:39, :46); */
                                    /*      a word at +0x90 read by MenuWidget_HandleListScrollInput.c:72 */
    u16 unk_1d0;                    /* 0x1d0 0xffff, 0x23da or 0x23db by menuKind (MenuWidget_HandleContentListsMessage.c:137-148); no reader found */
    u16 panelMessageId;             /* 0x1d2 0x23de (MenuWidget_HandleContentListsMessage.c:136); UiTextPanel_Show message (:178-179) */
    u8 unk_1d4;                     /* 0x1d4 0x62 (MenuWidget_HandleContentListsMessage.c:135); no reader found */
    u8 textPanelId;                 /* 0x1d5 0x61 (MenuWidget_HandleContentListsMessage.c:134); :179, :277; */
                                    /*       copied to the view list's cancelTextPanelId (MenuWidget_RefreshContentListView.c:57-60) */
    u8 stringSegmentCount;          /* 0x1d6 MenuWidget_SetupStringList.c:24; view 0 item count (MenuWidget_ConfigureActiveContentView.c:60); */
                                    /*       MenuWidget_HandleListScrollInput.c:47 */
    u8 initialStringListIndex;      /* 0x1d7 MenuWidget_CopyContentListsParameters.c:16; MenuWidget_RefreshContentLists.c:42 */
    u32 stringTable;                /* 0x1d8 MenuWidget_CopyContentListsParameters.c:14; MenuWidget_RefreshContentLists.c:16 */
    u32 stringTextAux;              /* 0x1dc MenuWidget_CopyContentListsParameters.c:15, MenuWidget_SetupStringList.c:25; */
                                    /*       UiText_SetString third argument (MenuWidget_DrawStringListRow.c:13) */
    u32 stringSegments[MENU_WIDGET_CONTENT_STRING_SEGMENT_COUNT]; /* 0x1e0 MenuWidget_CollectStringSegments.c:12 (u32 out, up to 0x40, */
                                    /*       MenuWidget_SetupStringList.c:24); one per row MenuWidget_DrawStringListRow.c:13 */
    u8 iconPaletteIndices[4];       /* 0x2e0 MenuWidget_RefreshContentLists.c:26; MenuWidget_DrawIconTextListItem.c:31 */
    u8 entryGroupIconPaletteIndices[4]; /* 0x2e4 MenuWidget_RefreshContentLists.c:35; MenuWidget_UpdateEntryGroupDisplay.c:50 */
    u8 *iconTextureBuffer;          /* 0x2e8 0x300 bytes from heap 5 or 0 (MenuWidget_HandleContentListsMessage.c:153, :159, :162); */
                                    /*       4 x 0x80 icons then 4 x 0x80 at +0x200 (MenuWidget_RefreshContentLists.c:22, :31, */
                                    /*       MenuWidget_UpdateEntryGroupDisplay.c:51); freed MenuWidget_HandleContentListsMessage.c:297-299 */
    union {
        u32 viewFlagsWord;          /* 0x2ec cleared at init (MenuWidget_HandleContentListsMessage.c:130); |= 0x40 */
                                    /*       (MenuWidget_HideContentElements.c:11) */
        MenuWidgetContentListsViewFlags viewFlags;
    };
    MenuWidgetEntryResultValues *iconTextSource; /* 0x2f0 MenuWidget_CopyContentListsParameters.c:19; the composite menu's */
                                    /*       entryResultValues (MenuWidget_HandleCompositeMenuMessage.c:94, :127); entryCount and */
                                    /*       entries[i].value as icon ids (MenuWidget_RefreshContentLists.c:26, :30); */
                                    /*       MenuWidget_SetupIconTextList.c:37, :52, :56 */
    MenuWidgetContentIconTextRow iconTextRows[MENU_WIDGET_CONTENT_ICON_TEXT_ROW_COUNT]; /* 0x2f4 MenuWidget_SetupIconTextList.c:39, :49; */
                                    /*       MenuWidget_DrawIconTextListItem.c:21 */
    u8 unk_304[4];                  /* 0x304 no access found. With a leading text row and 4 icon rows, rows[rowCount] */
                                    /*       (MenuWidget_SetupIconTextList.c:39, :49) would write a 5th row here; the icon */
                                    /*       storage holds 4 (MenuWidget_RefreshContentLists.c:26-31) */
    u8 iconTextRowCount;            /* 0x308 MenuWidget_SetupIconTextList.c:35, :43; view 2 item count (MenuWidget_ConfigureActiveContentView.c:65) */
    u8 previewCount;                /* 0x309 MenuWidget_SetupUnitPreviewList.c:37; view 3 item count (MenuWidget_ConfigureActiveContentView.c:68); */
                                    /*       MenuWidget_HandleContentListsMessage.c:190; MenuWidget_SetUnitPreviewVisibility.c:20 */
    u8 initialPreviewIndex;         /* 0x30a MENU_WIDGET_CONTENT_NO_PREVIEW_INDEX = none (MenuWidget_CopyContentListsParameters.c:17, */
                                    /*       MenuWidget_CreatePresetContentLists.c:27); MenuWidget_HandleContentListsMessage.c:191-196; */
                                    /*       MenuWidget_RefreshContentLists.c:44-48 */
    u8 unk_30b;                     /* 0x30b */
    s16 mapViewX;                   /* 0x30c Map_GetViewPosition (MenuWidget_SetupUnitPreviewList.c:36); MenuWidget_DrawUnitPreviewListRow.c:84 */
    s16 mapViewY;                   /* 0x30e Map_GetViewPosition (MenuWidget_SetupUnitPreviewList.c:36); MenuWidget_DrawUnitPreviewListRow.c:88 */
    u16 previewListWidth;           /* 0x310 the list element's width (MenuWidget_SetupUnitPreviewList.c:24); no reader found */
    u16 previewRowStepY;            /* 0x312 the list element's height (MenuWidget_SetupUnitPreviewList.c:25); */
                                    /*       row y step (MenuWidget_DrawUnitPreviewListRow.c:88) */
    MenuWidgetContentPreviewEntry previewEntries[MENU_WIDGET_CONTENT_PREVIEW_COUNT]; /* 0x314 MenuWidget_SetupUnitPreviewList.c:37, :42; */
                                    /*       MenuWidget_DrawUnitPreviewListRow.c:38 */
    u32 previewUnits[MENU_WIDGET_CONTENT_PREVIEW_COUNT]; /* 0x394 ResourceLoad_FindUnitByKey results (MenuWidget_SetupUnitPreviewList.c:38, :44); */
                                    /*       MenuWidget_SetUnitPreviewVisibility.c:13; MenuWidget_DrawUnitPreviewListRow.c:81 */
    u8 previewRowText[MENU_WIDGET_CONTENT_PREVIEW_TEXT_SIZE]; /* 0x3a4 Text_ConcatFirstSegments target (MenuWidget_DrawUnitPreviewListRow.c:116-117) */
    union {
        struct UiList *viewLists[MENU_WIDGET_CONTENT_VIEW_COUNT]; /* 0x3e4 zeroed at init (MenuWidget_HandleContentListsMessage.c:88); */
                                    /*       MenuWidget_ConfigureActiveContentView.c:38, :53 */
        struct {
            struct UiList *stringList;   /* 0x3e4 MenuWidget_SetupStringList.c:12; MenuWidget_RefreshContentLists.c:42; */
                                         /*       MenuWidget_GetContentStringColumnBaseIndex.c:9 */
            struct UiList *unk_3e8;      /* 0x3e8 view 1; no writer found */
            struct UiList *iconTextList; /* 0x3ec MenuWidget_SetupIconTextList.c:18 */
            struct UiList *previewList;  /* 0x3f0 MenuWidget_SetupUnitPreviewList.c:23; MenuWidget_HandleContentListsMessage.c:222, :247; */
                                         /*       MenuWidget_GetContentPreviewSelectedIndex.c:10, MenuWidget_SetListHitTestEnabled.c:6 */
        };
    };
    union {
        u8 viewVisibleRowCounts[MENU_WIDGET_CONTENT_VIEW_COUNT]; /* 0x3f4 zeroed at init (MenuWidget_HandleContentListsMessage.c:89); */
                                    /*       MenuWidget_ConfigureActiveContentView.c:55 */
        struct {
            u8 stringListVisibleRowCount;   /* 0x3f4 UiList_GetVisibleRowCount (MenuWidget_SetupStringList.c:13-14) */
            u8 unk_3f5;                     /* 0x3f5 view 1 */
            u8 iconTextListVisibleRowCount; /* 0x3f6 MenuWidget_SetupIconTextList.c:19-20 */
            u8 previewListVisibleRowCount;  /* 0x3f7 MenuWidget_SetupUnitPreviewList.c:26-27 */
        };
    };
    MenuWidgetEntryGroupDisplayData *entryGroupSource; /* 0x3f8 MenuWidget_CopyContentListsParameters.c:18; the composite menu's */
                                    /*       entryGroupDisplayData (MenuWidget_HandleCompositeMenuMessage.c:92, :125); itemRequirementCount */
                                    /*       and itemRequirements[i].itemId as icon ids (MenuWidget_RefreshContentLists.c:35, :39); */
                                    /*       MenuWidget_UpdateEntryGroupDisplays.c:31-72 */
    struct MenuWidgetTextRow *attachedTextRow; /* 0x3fc MenuWidget_CreateTextRow (MenuWidget_HandleContentListsMessage.c:190); 0 at init :131; */
                                    /*       closed :272, destroyed :289-290; MenuWidget_SetAttachedTextRowVisibility.c:4 */
    void *resourceLoadGroup;        /* 0x400 ResourceLoad_Start (MenuWidget_HandleContentListsMessage.c:170); released :292-294; */
                                    /*       MenuWidget_SetupIconTextList.c:32, MenuWidget_UpdateEntryGroupDisplays.c:34 */
    void *previewResourceLoadGroup; /* 0x404 init argument (MenuWidget_CopyContentListsParameters.c:20), else resourceLoadGroup */
                                    /*       (MenuWidget_HandleContentListsMessage.c:171-172); MenuWidget_SetupUnitPreviewList.c:43 */
} MenuWidgetContentLists;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetContentLists, MENU_WIDGET_CONTENT_LISTS_SIZE);

/* ------------------------------------------------------------------ */
/* kind 3 indexed text panel                                           */

typedef struct MenuWidgetIndexedTextPanel {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_INDEXED_TEXT_PANEL (MenuWidget_UpdateIndexedTextPanel.c:16) */
    u8 viewId;                      /* 0x84 init argument (MenuWidget_HandleIndexedTextPanelMessage.c:18); < 7, */
                                    /*      MenuWidget_UpdateIndexedTextPanel.c:17-18; read MenuWidget_HandleIndexedTextPanelMessage.c:20 */
    u8 unk_85[3];                   /* 0x85 */
} MenuWidgetIndexedTextPanel;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetIndexedTextPanel, MENU_WIDGET_INDEXED_TEXT_PANEL_SIZE);

/* ------------------------------------------------------------------ */
/* kind 0x12 indexed message host                                      */

typedef struct MenuWidgetIndexedMessageHost {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_INDEXED_MESSAGE_HOST; ready = both requests ready to advance */
                                    /*      (MenuWidget_HandleIndexedMessageHostMessage.c:95-107) */
    u8 variant;                     /* 0x84 init argument (MenuWidget_HandleIndexedMessageHostMessage.c:43); picks load descriptors, */
                                    /*      index limit and message bases (:49-60, :80-87, :134-141) */
    u8 indexCount;                  /* 0x85 MenuWidget_BuildMessageIndexOffsets result (MenuWidget_HandleIndexedMessageHostMessage.c:61); :75 */
    u8 selectedIndex;               /* 0x86 MenuWidget_HandleIndexedMessageHostMessage.c:45, :146; :79, :148 */
    u8 resultCode;                  /* 0x87 0 at init, 2 on message 17 (MenuWidget_HandleIndexedMessageHostMessage.c:42, :71, :161-162); */
                                    /*      MenuWidget_RequestIndexedMessageHostClose.c:17 (guarded by kind 0) */
    u8 indexOffsets[MENU_WIDGET_INDEXED_MESSAGE_OFFSET_COUNT]; /* 0x88 MenuWidget_BuildMessageIndexOffsets (MenuWidget_HandleIndexedMessageHostMessage.c:61); */
                                    /*      message offsets :79, :142, :148 */
    u32 indexRequest;               /* 0xd0 UiWindow choice request (MenuWidget_HandleIndexedMessageHostMessage.c:75, */
                                    /*      MenuWidget_SubmitMessageIndexRequest.c:53); MenuWidget_HandleIndexedMessageHostMessage.c:72-73, :97-98, :179-181; */
                                    /*      MenuWidget_RequestIndexedMessageHostClose.c:18-19 */
    u32 messageRequest;             /* 0xd4 MenuWidget_CreateIndexedMessageRequest (MenuWidget_HandleIndexedMessageHostMessage.c:88); */
                                    /*      :76-77, :102-103, :157, :183-185; MenuWidget_RequestIndexedMessageHostClose.c:21-22 */
    u32 closePending;               /* 0xd8 1 after the close request is passed on (MenuWidget_HandleIndexedMessageHostMessage.c:118); */
                                    /*      cleared when both requests are gone :119-127 */
    u32 resourceLoadGroup;          /* 0xdc ResourceLoad_Start (MenuWidget_HandleIndexedMessageHostMessage.c:62); released :187 */
} MenuWidgetIndexedMessageHost;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetIndexedMessageHost, MENU_WIDGET_INDEXED_MESSAGE_HOST_SIZE);

/* ------------------------------------------------------------------ */
/* kind 0x18 message request host                                      */

typedef struct MenuWidgetMessageRequestHost {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_MESSAGE_REQUEST_HOST */
    u16 messageId;                  /* 0x84 init argument (MenuWidget_HandleMessageRequestHostMessage.c:20); passed as */
                                    /*      MenuWidget_SubmitHostMessageRequest's messageId (:26; MenuWidget_SubmitHostMessageRequest.c:27) */
    u8 unk_86[2];                   /* 0x86 */
    u32 messageRequest;             /* 0x88 UiWindow_CreateMessageRequest (MenuWidget_SubmitHostMessageRequest.c:43); 0 at init */
                                    /*      (MenuWidget_HandleMessageRequestHostMessage.c:21); polled and released */
                                    /*      MenuWidget_PollAndReleaseHostMessageRequest.c:6-9 */
} MenuWidgetMessageRequestHost;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetMessageRequestHost, MENU_WIDGET_MESSAGE_REQUEST_HOST_SIZE);

/* MenuWidgetCompositeMenu +0xfc, bits 0-6 cleared or set at init
 * (MenuWidget_HandleCompositeMenuMessage.c:64-71). */
typedef struct MenuWidgetCompositeMenuFlags {
    s32 childrenClosePending : 1;   /* bit 0 MenuWidget_HandleCompositeMenuMessage.c:169, :176; MenuWidget_CanChangeCompositeEntry.c:10 */
    s32 contentRefreshPending : 1;  /* bit 1 set MenuWidget_ReconfigureCompositeMenu.c:15 (word OR 2); cleared */
                                    /*       MenuWidget_HandleCompositeMenuMessage.c:102; MenuWidget_IsCompositeContentRefreshIdle.c:6 */
    s32 inputEnabled : 1;           /* bit 2 1 at init (MenuWidget_HandleCompositeMenuMessage.c:66); MenuWidget_SetCompositeInputEnabled.c:8; */
                                    /*       MenuWidget_HandleCompositeMenuMessage.c:183 */
    s32 hitRegionEnabled : 1;       /* bit 3 from the init flags (MenuWidget_HandleCompositeMenuMessage.c:67); :134; */
                                    /*       MenuWidget_CanChangeCompositeEntry.c:7 */
    s32 contentPanelOnly : 1;       /* bit 4 from the init flags (MenuWidget_HandleCompositeMenuMessage.c:68); :119, :183; */
                                    /*       MenuWidget_ConfigureCompositeMenu.c:63 */
    s32 unk_fc_5 : 1;               /* bit 5 cleared at init (MenuWidget_HandleCompositeMenuMessage.c:70) */
    s32 unk_fc_6 : 1;               /* bit 6 cleared at init (MenuWidget_HandleCompositeMenuMessage.c:71) */
    s32 unk_fc_7 : 25;              /* bits 7-31 */
} MenuWidgetCompositeMenuFlags;

struct MenuWidgetContentPanel;

typedef struct MenuWidgetCompositeMenu {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_COMPOSITE_MENU */
    u8 menuKind;                    /* 0x84 MenuWidget_ConfigureCompositeMenu.c:33; MenuWidget_ResolveCompositeInputAction.c:12, */
                                    /*      MenuWidget_ApplyCompositeEntrySaveUpdates.c:10, MenuWidget_TryGetCompositeMenuResult.c:13 */
    u8 resultCode;                  /* 0x85 0 at init (MenuWidget_HandleCompositeMenuMessage.c:57); MenuWidget_HandleCompositeMenuInput.c:72, :75, */
                                    /*      MenuWidget_ProcessCompositeChoiceResult.c:73; cleared MenuWidget_CloseTree.c:17; */
                                    /*      MenuWidget_TryGetCompositeMenuResult.c:4 */
    u16 contentId;                  /* 0x86 MenuWidget_ConfigureCompositeMenu.c:34; entry id for MenuWidget_IsEntryDispatchAllowed */
                                    /*      (MenuWidget_ResolveCompositeInputAction.c:31), MenuWidget_GetSavedEntryDisplayValue */
                                    /*      (MenuWidget_CreateCompositeChoiceWindow.c:45); MenuWidget_TryGetCompositeMenuResult.c:14 */
    u8 pageIndex;                   /* 0x88 initialPageSelection[0] (MenuWidget_ConfigureCompositeMenu.c:36); MenuWidget_HandleCompositeMenuInput.c:85-96; */
                                    /*      clamped MenuWidget_HandleCompositeMenuMessage.c:82-83; MenuWidget_CopyCompositePageSelection.c:6 */
    u8 pageCount;                   /* 0x89 MenuWidget_GetCompositePageCount (MenuWidget_ConfigureCompositeMenu.c:35); */
                                    /*      MenuWidget_HandleCompositeMenuMessage.c:128, MenuWidget_HandleCompositeMenuInput.c:81 */
    u8 unk_8a[2];                   /* 0x8a */
    u32 stringTableResourceKey;     /* 0x8c the content load descriptor's key (MenuWidget_ConfigureCompositeMenu.c:75); */
                                    /*      ResourceLoad_GetStringTable key (MenuWidget_GetCompositeStringTable.c:5) */
    u8 initialPageSelection[2];     /* 0x90 copied in or cleared (MenuWidget_ConfigureCompositeMenu.c:29, :31); [0] -> pageIndex :36; */
                                    /*      [1] the content lists' initial string list index (MenuWidget_HandleCompositeMenuMessage.c:127); */
                                    /*      same 2-byte layout MenuWidget_CopyCompositePageSelection.c:6-7 writes out */
    MenuWidgetEntryResultValues entryResultValues;
                                    /* 0x92 MenuWidget_GetEntryResultValues out (MenuWidget_ConfigureCompositeMenu.c:47); */
                                    /*      the content lists' icon source data (MenuWidget_HandleCompositeMenuMessage.c:94, :127) */
    MenuWidgetEntryGroupDisplayData entryGroupDisplayData;
                                    /* 0xb0 menu_widget_flow.h; MenuWidget_BuildEntryGroupDisplayData out (MenuWidget_ConfigureCompositeMenu.c:48); */
                                    /*      the content lists' secondary icon source data (MenuWidget_HandleCompositeMenuMessage.c:92, :125) */
    u8 entryDeficitCode;            /* 0xd0 MenuWidget_BuildEntryGroupDisplayData result, 0 = none (MenuWidget_ClassifyEntryGroupDeficits.c:79), */
                                    /*      or MENU_WIDGET_COMPOSITE_NO_ENTRY_GROUP_DATA (MenuWidget_ConfigureCompositeMenu.c:37, :48); */
                                    /*      nonzero blocks the dispatch choice (MenuWidget_ResolveCompositeInputAction.c:27) */
    u8 choiceKind;                  /* 0xd1 MenuWidget_CreateCompositeChoiceWindow.c:39, MenuWidget_ProcessCompositeChoiceResult.c:63; */
                                    /*      MenuWidget_ProcessCompositeChoiceResult.c:32; reopened after the delay */
                                    /*      (MenuWidget_HandleCompositeMenuMessage.c:159) */
    s16 choiceResult;               /* 0xd2 0 on open (MenuWidget_CreateCompositeChoiceWindow.c:69); message argument or -1 */
                                    /*      (MenuWidget_HandleCompositeMenuMessage.c:188, :191); MenuWidget_ProcessCompositeChoiceResult.c:27, :39 */
    u16 choiceDelayCounter;         /* 0xd4 10 (MenuWidget_ProcessCompositeChoiceResult.c:64); counted down, then the choice window */
                                    /*      opens (MenuWidget_HandleCompositeMenuMessage.c:156-159); MenuWidget_CanChangeCompositeEntry.c:9 */
    u8 unk_d6[0x12];                /* 0xd6 */
    struct MenuWidgetContentPanel *contentPanel;
                                    /* 0xe8 kind 5, MenuWidget_CreateContentPanel (MenuWidget_HandleCompositeMenuMessage.c:118); */
                                    /*      MenuWidget_CloseTree.c:18; MenuWidget_ReconfigureCompositeMenu.c:11-13 */
    struct MenuWidgetContentLists *contentLists; /* 0xec kind 6, MenuWidget_CreateContentLists (MenuWidget_HandleCompositeMenuMessage.c:127); */
                                    /*      MenuWidget_CloseTree.c:19; MenuWidget_SetCompositeContentViewGate.c:6, */
                                    /*      MenuWidget_CopyCompositePageSelection.c:7, MenuWidget_HandleCompositeMenuInput.c:41, :44 */
    struct MenuWidgetNumberRow *numberRow; /* 0xf0 kind 7, MenuWidget_CreateNumberRow (MenuWidget_HandleCompositeMenuMessage.c:132); */
                                    /*      MenuWidget_CloseTree.c:20; MenuWidget_HandleCompositeMenuInput.c:52 */
    struct MenuWidgetHitRegion *hitRegion; /* 0xf4 kind 8, MenuWidget_CreateHitRegion (MenuWidget_HandleCompositeMenuMessage.c:138); */
                                    /*      MenuWidget_MapTouchHitToPadInput.c:13 (owner = the composite menu, */
                                    /*      src/main/MenuWidgetTimedEntryFlowRuntime.c:396); not closed by MenuWidget_CloseTree.c:16-20 */
    void *choiceWindow;             /* 0xf8 UiWindow_CreateMessageRequest result (MenuWidget_CreateCompositeChoiceWindow.c:66); */
                                    /*      destroyed MenuWidget_ProcessCompositeChoiceResult.c:24-25; MenuWidget_CanChangeCompositeEntry.c:8 */
    union {
        u32 flagsWord;              /* 0xfc OR 2 (MenuWidget_ReconfigureCompositeMenu.c:15) */
        MenuWidgetCompositeMenuFlags flags;
    };
    void *resourceLoadGroup;        /* 0x100 ResourceLoad_Start (MenuWidget_ConfigureCompositeMenu.c:74); released :60-61 and */
                                    /*       MenuWidget_HandleCompositeMenuMessage.c:223-225; MenuWidget_GetCompositeStringTable.c:5 */
} MenuWidgetCompositeMenu;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetCompositeMenu, MENU_WIDGET_COMPOSITE_MENU_SIZE);

typedef struct MenuWidgetContentPanel {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_CONTENT_PANEL */
    u8 menuKind;                    /* 0x84 MenuWidget_SetContentPanelVariant.c:13; MenuWidget_UpdateEntryPanelImages.c:34, */
                                    /*      MenuWidget_UpdateEntryPanelTextAndNumbers.c:35, :86 */
    u8 unk_85;                      /* 0x85 */
    u16 contentId;                  /* 0x86 MenuWidget_SetContentPanelVariant.c:14; entry id (MenuWidget_UpdateEntryPanelImages.c:36, :88, */
                                    /*      MenuWidget_UpdateEntryPanelTextAndNumbers.c:37, :60, :63) */
} MenuWidgetContentPanel;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetContentPanel, MENU_WIDGET_CONTENT_PANEL_SIZE);

/* ------------------------------------------------------------- kind 0x17 */

/*
 * ClanPubEntryHeader (0x94): ClanPub_CreateEntryHeader allocates it with
 * UiObj_Create(0, 0x94, ClanPub_HandleEntryHeaderMessage, createMessage)
 * (ClanPub_CreateEntryHeader.c:15), a pool slot when one is free, else heap 3
 * (src/main/UiObj_Create.c:16-23),
 * and UiObj_InitRecord zero-fills the 0x94 bytes (src/main/UiObj_InitRecord.c:16).
 * resourceLoadGroup at 0x90 is the last field (ClanPub_HandleEntryHeaderMessage.c:57).
 * It uses lifecycle bits 0, 1, 3 and 4 only (ClanPub_HandleEntryHeaderMessage.c:81-92).
 */

/* The entry header's init arguments (ClanPub_CreateEntryHeader.c:9-14). */
typedef struct ClanPubEntryHeaderInitArgs {
    u8 messageOffset;               /* 0x00 ClanPub_CreateEntryHeader.c:10; ClanPub_HandleEntryHeaderMessage.c:47 */
    u8 entryIndex;                  /* 0x01 ClanPub_CreateEntryHeader.c:11; ClanPub_HandleEntryHeaderMessage.c:48 */
    u8 entryCount;                  /* 0x02 ClanPub_CreateEntryHeader.c:12; ClanPub_HandleEntryHeaderMessage.c:49 */
    u8 unk_03;                      /* 0x03 */
    u32 layoutResource;             /* 0x04 ClanPub_CreateEntryHeader.c:13; ClanPub_HandleEntryHeaderMessage.c:50 */
} ClanPubEntryHeaderInitArgs;
SYSTEM_DATA_ASSERT_SIZE(ClanPubEntryHeaderInitArgs, CLAN_PUB_ENTRY_HEADER_INIT_ARGS_SIZE);

typedef struct ClanPubEntryHeader {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_CLAN_PUB_ENTRY_HEADER */
    u8 messageOffset;               /* 0x84 ClanPub_HandleEntryHeaderMessage.c:47; message 0xfa0 + it (:69) */
    u8 entryIndex;                  /* 0x85 ClanPub_HandleEntryHeaderMessage.c:48; shown + 1 (:67) */
    u8 entryCount;                  /* 0x86 ClanPub_HandleEntryHeaderMessage.c:49; :68 */
    u8 unk_87;                      /* 0x87 */
    u32 sharedStatusLayoutWasPresent; /* 0x88 gUiWindowSharedStatusLayoutResource was set at init */
                                    /*      (ClanPub_HandleEntryHeaderMessage.c:51-54); :75, :98 */
    u32 layoutResource;             /* 0x8c ClanPub_HandleEntryHeaderMessage.c:50; :61 */
    u32 resourceLoadGroup;          /* 0x90 ResourceLoad_Start (ClanPub_HandleEntryHeaderMessage.c:57); :76, :101-103 */
} ClanPubEntryHeader;
SYSTEM_DATA_ASSERT_SIZE(ClanPubEntryHeader, MENU_WIDGET_CLAN_PUB_ENTRY_HEADER_SIZE);

#endif

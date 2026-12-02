#ifndef FFTA2_MENU_WIDGET_GRID_H
#define FFTA2_MENU_WIDGET_GRID_H

#include "ui_object.h"
#include "line_stepper.h"

/*
 * The ov007 menu entry grid (widget kind 10) and the records around it.
 * File references are src/ov007/ files unless the path says otherwise.
 *
 * MenuWidgetObject: the prefix every ov007 menu widget shares (kinds 10-17
 * here, the others in menu_widget_kinds.h), a UiObj base, the kind byte at
 * +0x7c and the lifecycle flag word at +0x80. Each of
 * those handlers writes its kind (MENU_WIDGET_KIND_*) and clears the word, and
 * MenuWidget_IsGridObjectReady, MenuWidget_GetGridObjectCloseFlag and
 * MenuWidget_RequestGridObjectTreeClose read and write the word on any kind.
 * 0x84 is a bound, not a proven size: the scroll indicator, the smallest of
 * these objects, is 0x84 bytes (MenuWidget_CreateScrollIndicator.c:11), and
 * from +0x84 each kind keeps its own fields (MenuWidget_CloseTree.c:17 and
 * MenuWidget_UpdateNumberRowImage.c:14 use +0x85 of other kinds).
 *
 * MenuWidgetEntryGrid (0x734): MenuWidget_CreateEntryGrid allocates it with
 * UiObj_Create(0, 0x734, ...) (MenuWidget_CreateEntryGrid.c:13, spelled
 * sizeof(MenuWidgetEntryGrid) there; the ROM passes 0x734), and
 * UiObj_InitRecord zero-fills those 0x734 bytes (src/main/UiObj_InitRecord.c:16).
 * Its cells are a 20 x 20 grid (cell index = column + row * 20,
 * MenuWidget_PopulateEntryGridCell.c:32-33).
 *
 * MenuWidgetMaskedIconList (0xa4): the grid's icon list child (kind 13),
 * allocated with UiObj_Create(0, 0xa4, ...) (MenuWidget_CreateMaskedIconList.c:25).
 *
 * Fields carry the file:line of a reader or writer; unk_ fields have no
 * proven meaning. Flag words are s32 bitfields, as their readers use them.
 */

#define MENU_WIDGET_OBJECT_SIZE 0x84
#define MENU_WIDGET_ENTRY_GRID_SIZE 0x734
#define MENU_WIDGET_MASKED_ICON_LIST_SIZE 0xa4
#define MENU_WIDGET_ENTRY_GRID_COLUMN_COUNT 20
#define MENU_WIDGET_ENTRY_GRID_ROW_COUNT 20
#define MENU_WIDGET_ENTRY_GRID_CELL_COUNT 400
#define MENU_WIDGET_ENTRY_GRID_CHILD_COUNT 7
#define MENU_WIDGET_ENTRY_GRID_EMPTY_ENTRY_ID 0xffff  /* MenuWidget_BuildEntryGrid.c:32 */
#define MENU_WIDGET_ENTRY_GRID_EMPTY_DISPLAY_CODE 11  /* MenuWidget_BuildEntryGrid.c:33; returned for no cell MenuWidget_GetEntryGridDisplayCode.c:11 */

/* MenuWidgetObject.kind, written by each kind's message handler. */
#define MENU_WIDGET_KIND_ENTRY_GRID 10               /* MenuWidget_HandleEntryGridMessage.c:70 */
#define MENU_WIDGET_KIND_SCROLL_INDICATOR 11         /* MenuWidget_HandleScrollIndicatorMessage.c:23 */
#define MENU_WIDGET_KIND_ITEM_ICON_TEXT_LIST 12      /* MenuWidget_HandleItemIconTextListMessage.c:36 */
#define MENU_WIDGET_KIND_MASKED_ICON_LIST 13         /* MenuWidget_HandleMaskedIconListMessage.c:35 */
#define MENU_WIDGET_KIND_LIST_HOST 14                /* MenuWidget_HandleListHostMessage.c:35 */
#define MENU_WIDGET_KIND_OSCILLATING_CELL_OVERLAY 15 /* MenuWidget_HandleOscillatingCellOverlayMessage.c:24 */
#define MENU_WIDGET_KIND_CELL_OVERLAY 16             /* MenuWidget_HandleCellOverlayMessage.c:19 */
#define MENU_WIDGET_KIND_TEXT_PANEL_HOST 17          /* MenuWidget_HandleTextPanelHostMessage.c:24 */

/* MenuWidgetObject +0x80 */
typedef struct MenuWidgetLifecycleFlags {
    s32 ready : 1;                  /* bit 0 MenuWidget_IsGridObjectReady.c:5; set MenuWidget_HandleEntryGridMessage.c:240, */
                                    /*       MenuWidget_HandleMaskedIconListMessage.c:78; cleared MenuWidget_RequestGridObjectTreeClose.c:33 */
    s32 closeRequested : 1;         /* bit 1 MenuWidget_RequestGridObjectTreeClose.c:34; MenuWidget_HandleEntryGridMessage.c:256, :267 */
    s32 closing : 1;                /* bit 2 MenuWidget_RequestGridObjectTreeClose.c:10, :35; MenuWidget_CanProcessGridInput.c:18 */
    s32 closed : 1;                 /* bit 3 MenuWidget_HandleEntryGridMessage.c:332; MenuWidget_GetGridObjectCloseFlag.c:5 */
    s32 destroyWhenClosed : 1;      /* bit 4 MenuWidget_HandleEntryGridMessage.c:333-335 */
    s32 unk_80_5 : 27;              /* bits 5-31 */
} MenuWidgetLifecycleFlags;

typedef struct MenuWidgetObject {
    UiObj object;                   /* 0x00 ui_object.h */
    u8 kind;                        /* 0x7c MENU_WIDGET_KIND_*; MenuWidget_TryReadEntryGridResult.c:8, */
                                    /*      MenuWidget_RequestGridObjectTreeClose.c:12 */
    u8 unk_7d[3];                   /* 0x7d */
    union {
        u32 lifecycleWord;          /* 0x80 cleared at init (MenuWidget_HandleEntryGridMessage.c:71, */
                                    /*      MenuWidget_HandleMaskedIconListMessage.c:51) */
        MenuWidgetLifecycleFlags lifecycleFlags;
    };
} MenuWidgetObject;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetObject, MENU_WIDGET_OBJECT_SIZE);

/* One grid cell, filled by MenuWidget_PopulateEntryGridCell.c:35-70. */
typedef struct MenuWidgetEntryGridCell {
    u16 entryId;                    /* 0x00 0xffff = empty (MenuWidget_BuildEntryGrid.c:32); MenuWidget_PopulateEntryGridCell.c:35 */
    u8 neighborMask;                /* 0x02 bit i = neighbor i shown (MenuWidget_PopulateEntryGridCell.c:70, */
                                    /*      MenuWidget_BuildEntryGrid.c:64-72) */
    u8 displayCode : 4;             /* 0x03 MenuWidget_PopulateEntryGridCell.c:56; MenuWidget_GetEntryGridDisplayCode.c:12 */
    u8 keptOnGrid : 1;              /*      cleared cells without it (MenuWidget_BuildEntryGrid.c:79-91); */
                                    /*      MenuWidget_PopulateEntryGridCell.c:40, :48 */
    u8 entryFlagSet : 1;            /*      MenuWidget_PopulateEntryGridCell.c:42, :46; MenuWidget_BuildEntryGrid.c:60, :71 */
    u8 hasAlternateGridMessage : 1; /*      MenuWidget_PopulateEntryGridCell.c:57; MenuWidget_DrawMaskedIconListItem.c:53 */
    u8 unk_03_7 : 1;
} MenuWidgetEntryGridCell;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetEntryGridCell, 4);

/* The 6 bytes MenuWidget_CopyGridSelectionAndScroll copies out
 * (MenuWidget_CopyGridSelectionAndScroll.c:9) and the init message copies in
 * (MenuWidget_HandleEntryGridMessage.c:65-69); both are spelled
 * sizeof(MenuWidgetGridSelectionAndScroll) there, the ROM passes 6. */
typedef struct MenuWidgetGridSelectionAndScroll {
    s16 selectedCellIndex;          /* 0x00 MenuWidget_SelectGridCell.c:33; MenuWidget_GetCurrentGridCellEntryId.c:8 */
    s16 scrollX;                    /* 0x02 -offsetX (MenuWidget_ApplyGridScrollOffset.c:21) */
    s16 scrollY;                    /* 0x04 -offsetY (MenuWidget_ApplyGridScrollOffset.c:22) */
} MenuWidgetGridSelectionAndScroll;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetGridSelectionAndScroll, 6);

/* MenuWidgetEntryGrid +0x72c */
typedef struct MenuWidgetEntryGridFlowFlags {
    s32 closingChildren : 1;        /* bit 0 MenuWidget_HandleEntryGridMessage.c:268, :282; MenuWidget_CanProcessGridInput.c:28 */
    s32 closingDetails : 1;         /* bit 1 MenuWidget_RequestGridDetailsHidden.c:37; MenuWidget_HandleEntryGridMessage.c:184 */
    s32 detailsHidden : 1;          /* bit 2 MenuWidget_HandleEntryGridMessage.c:75, :183; MenuWidget_ReadEntryGridResult.c:8 */
    s32 openingDetails : 1;         /* bit 3 MenuWidget_RequestGridDetailsHidden.c:56; MenuWidget_HandleEntryGridMessage.c:221 */
    s32 startupDetailsHidden : 1;   /* bit 4 MenuWidget_HandleEntryGridMessage.c:77, :116, :251 */
    s32 skipChildShowTransition : 1; /* bit 5 MenuWidget_HandleEntryGridMessage.c:79, :110 */
    s32 skipChildHideTransition : 1; /* bit 6 MenuWidget_HandleEntryGridMessage.c:80, :111 */
    s32 unk_72c_7 : 25;             /* bits 7-31 */
} MenuWidgetEntryGridFlowFlags;

struct MenuWidgetMaskedIconList;

typedef struct MenuWidgetEntryGrid {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_ENTRY_GRID */
    u8 resultCode;                  /* 0x84 1 or 2 from the icon list's events (MenuWidget_HandleEntryGridMessage.c:316, :322); */
                                    /*      MenuWidget_ReadEntryGridResult.c:20 */
    u8 scrollDelayCounter;          /* 0x85 6 after a long scroll (MenuWidget_ScrollGridSelectionIntoView.c:80); counted down */
                                    /*      MenuWidget_StepGridScroll.c:21-22; blocks input MenuWidget_CanProcessGridInput.c:34 */
    u16 selectedEntryId;            /* 0x86 last non-empty selected entry (MenuWidget_SelectGridCell.c:35); */
                                    /*      MenuWidget_GetStoredGridEntryId.c:7 */
    MenuWidgetEntryGridCell cells[MENU_WIDGET_ENTRY_GRID_CELL_COUNT]; /* 0x88 MenuWidget_BuildEntryGrid.c:26-36 */
    u16 firstOrderCellIndex;        /* 0x6c8 cell of the lowest entry order (MenuWidget_BuildEntryGrid.c:100); */
                                    /*       MenuWidget_FindAdjacentGridEntryByOrder.c:46 */
    u16 lastOrderCellIndex;         /* 0x6ca cell of the highest entry order (MenuWidget_BuildEntryGrid.c:101); */
                                    /*       MenuWidget_FindAdjacentGridEntryByOrder.c:45 */
    s32 touchStartCellIndex;        /* 0x6cc the list's selected cell when a touch press began (MenuWidget_HandleGridListInput.c:65), */
                                    /*       -1 once the selection differs (:66-67); a release on it acts as an A press */
                                    /*       (:98-100); -1 after a selection (MenuWidget_SelectGridCell.c:37) */
    s16 scrollMinX;                 /* 0x6d0 MenuWidget_HandleEntryGridMessage.c:128; MenuWidget_ApplyGridScrollOffset.c:17 */
    s16 scrollMinY;                 /* 0x6d2 MenuWidget_HandleEntryGridMessage.c:130; MenuWidget_ApplyGridScrollOffset.c:19 */
    s16 scrollMaxX;                 /* 0x6d4 icon list width - 0x100 (MenuWidget_HandleEntryGridMessage.c:129) */
    s16 scrollMaxY;                 /* 0x6d6 icon list height - 0x8b (MenuWidget_HandleEntryGridMessage.c:131) */
    LineStepper scrollStepperX;     /* 0x6d8 currentX = scroll offset X (MenuWidget_StepGridScroll.c:25, */
                                    /*       MenuWidget_ScrollGridSelectionIntoView.c:86) */
    LineStepper scrollStepperY;     /* 0x6ee currentX = scroll offset Y (MenuWidget_StepGridScroll.c:25, */
                                    /*       MenuWidget_ScrollGridSelectionIntoView.c:89) */
    union {
        MenuWidgetGridSelectionAndScroll selectionAndScroll; /* 0x704 */
        struct {
            s16 selectedCellIndex;  /* 0x704 */
            s16 scrollX;            /* 0x706 */
            s16 scrollY;            /* 0x708 */
        };
    };
    u8 unk_70a[2];                  /* 0x70a */
    union {
        MenuWidgetObject *children[MENU_WIDGET_ENTRY_GRID_CHILD_COUNT]; /* 0x70c MenuWidget_HandleEntryGridMessage.c:232-239, :343-349 */
        struct {
            MenuWidgetObject *scrollIndicator;        /* 0x70c MenuWidget_HandleEntryGridMessage.c:120; MenuWidget_ApplyGridScrollOffset.c:17-20 */
            MenuWidgetObject *itemIconTextList;       /* 0x710 MenuWidget_HandleEntryGridMessage.c:118; MenuWidget_SelectGridCell.c:22-23 */
            MenuWidgetObject *textPanelHost;          /* 0x714 MenuWidget_HandleEntryGridMessage.c:119; MenuWidget_SelectGridCell.c:25-26 */
            MenuWidgetObject *oscillatingCellOverlay; /* 0x718 MenuWidget_HandleEntryGridMessage.c:121; MenuWidget_StartGridCellOverlayMove.c:12 */
            MenuWidgetObject *cellOverlay;            /* 0x71c MenuWidget_HandleEntryGridMessage.c:123; MenuWidget_StartGridCellOverlayMove.c:13 */
            struct MenuWidgetMaskedIconList *maskedIconList; /* 0x720 MenuWidget_HandleEntryGridMessage.c:113 */
            MenuWidgetObject *listHost;               /* 0x724 MenuWidget_HandleEntryGridMessage.c:112; MenuWidget_ApplyGridScrollOffset.c:14 */
        };
    };
    void *entryMessageRequest;      /* 0x728 UiWindow_CreateMessageRequest result (MenuWidget_CreateGridEntryMessageRequest.c:88-89); */
                                    /*       destroyed MenuWidget_DestroyCompletedGridEntryMessageRequest.c:14-15 */
    union {
        u32 flowWord;               /* 0x72c cleared at init (MenuWidget_HandleEntryGridMessage.c:72) */
        MenuWidgetEntryGridFlowFlags flowFlags;
    };
    u32 resourceLoadGroup;          /* 0x730 ResourceLoad_Start (MenuWidget_HandleEntryGridMessage.c:94); released :350-352 */
} MenuWidgetEntryGrid;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetEntryGrid, MENU_WIDGET_ENTRY_GRID_SIZE);

/* MenuWidgetMaskedIconList +0x9c */
typedef struct MenuWidgetMaskedIconListInputFlags {
    s32 inputSuppressed : 1;        /* bit 0 MenuWidget_SetIconGridInputSuppressed.c:5-8; MenuWidget_HandleGridListInput.c:37 */
    s32 inputReady : 1;             /* bit 1 1 at init (MenuWidget_HandleMaskedIconListMessage.c:53); MenuWidget_SetIconGridInputReady.c:5-8 */
    s32 iconsVisible : 1;           /* bit 2 1 at init (MenuWidget_HandleMaskedIconListMessage.c:54); */
                                    /*       MenuWidget_SetEntryGridMaskedIconsVisible.c:7; MenuWidget_DrawMaskedIconListItem.c:40 */
    s32 unk_9c_3 : 29;              /* bits 3-31 */
} MenuWidgetMaskedIconListInputFlags;

typedef struct MenuWidgetMaskedIconList {
    MenuWidgetObject widget;        /* 0x00 kind MENU_WIDGET_KIND_MASKED_ICON_LIST */
    MenuWidgetEntryGridCell *cells; /* 0x84 the grid's cells (MenuWidget_HandleEntryGridMessage.c:113, */
                                    /*      MenuWidget_HandleMaskedIconListMessage.c:55); MenuWidget_DrawMaskedIconListItem.c:34 */
    struct UiList *list;            /* 0x88 the layout's UiList (MenuWidget_HandleMaskedIconListMessage.c:43); */
                                    /*      MenuWidget_SetIconGridSelectionIndex.c:11 */
    s16 originX;                    /* 0x8c MenuWidget_HandleMaskedIconListMessage.c:46; MenuWidget_GetIconGridCellRectangle.c:9 */
    s16 originY;                    /* 0x8e MenuWidget_HandleMaskedIconListMessage.c:47; MenuWidget_GetIconGridCellRectangle.c:12 */
    s16 cellWidth;                  /* 0x90 MenuWidget_HandleMaskedIconListMessage.c:48; MenuWidget_GetIconGridCellRectangle.c:8 */
    s16 cellHeight;                 /* 0x92 MenuWidget_HandleMaskedIconListMessage.c:49; MenuWidget_GetIconGridCellRectangle.c:11 */
    s16 visibleLeft;                /* 0x94 MenuWidget_SetMaskedIconListScrollOffset.c:10; MenuWidget_DrawMaskedIconListItem.c:24 */
    s16 visibleTop;                 /* 0x96 MenuWidget_SetMaskedIconListScrollOffset.c:12; MenuWidget_DrawMaskedIconListItem.c:28 */
    s16 visibleRight;               /* 0x98 left + 0x100 (MenuWidget_SetMaskedIconListScrollOffset.c:11); MenuWidget_DrawMaskedIconListItem.c:22 */
    s16 visibleBottom;              /* 0x9a top + 0xc0 (MenuWidget_SetMaskedIconListScrollOffset.c:13); MenuWidget_DrawMaskedIconListItem.c:26 */
    union {
        u32 inputWord;              /* 0x9c cleared at init (MenuWidget_HandleMaskedIconListMessage.c:52) */
        MenuWidgetMaskedIconListInputFlags inputFlags;
    };
    UiObj *eventReceiver;           /* 0xa0 the entry grid (MenuWidget_HandleEntryGridMessage.c:113, */
                                    /*      MenuWidget_HandleMaskedIconListMessage.c:50); events go to it :86-87 */
} MenuWidgetMaskedIconList;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetMaskedIconList, MENU_WIDGET_MASKED_ICON_LIST_SIZE);

#endif

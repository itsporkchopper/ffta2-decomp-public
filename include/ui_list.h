#ifndef FFTA2_UI_LIST_H
#define FFTA2_UI_LIST_H

#include "ui_object.h"

/*
 * UI list: the scrolling grid of cells a kind-4 (child list) layout element
 * builds. File references are src/main/ files unless the path says otherwise.
 *
 * UiList_Create (UiList_Create.c:9-42) has one caller, UiElement_InitChildList
 * (UiElementRuntime.c:140-181), which stores the list in
 * UiChildListElement.childList (ui_element.h; UiElementRuntime.c:158). Users
 * take it from there or from their own window fields.
 *
 * Size: UiList_Create asks UiObj_Create for 0xcc bytes (UiList_Create.c:14);
 * that is above the 0xc0 pool slot, so it comes from heap 3 (UiObj_Create.c:16,
 * :23), and UiObj_InitRecord zero-fills all of it (UiObj_InitRecord.c:16).
 * drawCallback at 0xc8 is the last field (UiList_Create.c:28). The list gets
 * a second, 0x7c-byte UiObj as its render object (UiList_Create.c:15),
 * attached as its child (:85); that object's element storage holds the cell
 * layout's elements, drawn once per visible cell (UiList_DrawItems.c:57-102),
 * and its cellRowCount / cellColumnCount are the visible rows and columns
 * (UiList_GetVisibleRowCount.c:6, UiList_GetVisibleColumnCount.c:6,
 * UiList_SetVisibleRowCount.c:27; UiElementRuntime.c:173-174).
 *
 * The selected item is columnCount * (scrollRow + cursorRow) + scrollColumn
 * + cursorColumn (UiList_SendIndexedControlEvent.c:13-18,
 * UiList_HandleInput.c:34); the scrollbar and several owners use the first
 * visible index, columnCount * scrollRow + scrollColumn + cursorColumn
 * (UiList_RenderHandler.c:56). The sources spell these sums in several
 * orders, each part of the matched code, so there is no shared helper.
 *
 * Fields carry the file:line of a reader or writer; unk_ fields have no
 * proven meaning. Where the matched code reads a field both signed and
 * unsigned, both spellings are given. The flag bits are s32: the readers
 * extract them signed (UiList_PlayActionSound.c:8, UiList_ConfigureGrid.c:43,
 * UiList_UpdateNavigation.c:103), and the u32 views elsewhere only write them
 * (UiList_Create.c:35-37, UiList_InitHitRects.c:11).
 */

#define UI_LIST_SIZE 0xcc
#define UI_LIST_CREATE_INFO_SIZE 0x1c

/* UiList.flagsWord masks, for code that reads or writes the whole word */
#define UI_LIST_FLAG_ACTION_SOUNDS_SUPPRESSED 0x40 /* bit 6, UiList.actionSoundsSuppressed */
#define UI_LIST_FLAG_SCROLLBAR_ENABLED 0x80        /* bit 7, UiList.scrollbarEnabled */

/* UiList_PlayActionSound action codes (UiList_PlayActionSound.c:11-27) */
#define UI_LIST_ACTION_CONFIRM 0                   /* confirmSoundId */
#define UI_LIST_ACTION_CANCEL 1                    /* cancelSoundId */
#define UI_LIST_ACTION_CONFIRM_NONZERO_RESULT 2    /* confirmNonzeroResultSoundId */
#define UI_LIST_ACTION_NAVIGATE 3                  /* navigationSoundId */

/*
 * Called once per visible item with the render object's element storage
 * (UiList_DrawItems.c:68); returning 0 skips drawing that cell.
 */
typedef s32 (*UiListDrawCallback)(void *context, void *cellStorage, void *renderContext, s32 itemIndex);

/*
 * UiList_Create's parameter record (UiList_Create.c:17-28), filled on the stack
 * by UiElement_InitChildList (UiElementRuntime.c:149-157). 0x1c is a bound:
 * drawCallback at 0x18 is its last field.
 */
typedef struct UiListCreateInfo {
    void *owner;                    /* 0x00 UiList.owner (UiList_Create.c:18; UiElementRuntime.c:153) */
    void *drawCallbackContext;      /* 0x04 UiList.drawCallbackContext (UiList_Create.c:17; UiElementRuntime.c:149) */
    UiLayoutHeader *cellLayout;     /* 0x08 UiList_Create.c:21; UiElementRuntime.c:157 */
    s16 columnCount;                /* 0x0c UiList_Create.c:24; UiElementRuntime.c:154 */
    s16 rowCount;                   /* 0x0e UiList_Create.c:25; UiElementRuntime.c:155 */
    s16 cellWidth;                  /* 0x10 UiList_Create.c:22; layout width (UiElementRuntime.c:150) */
    s16 cellHeight;                 /* 0x12 UiList_Create.c:23; layout height (UiElementRuntime.c:151) */
    u16 unk_14;                     /* 0x14 written 0 (UiElementRuntime.c:156), not read by UiList_Create */
    u8 unk_16[2];                   /* 0x16 */
    UiListDrawCallback drawCallback; /* 0x18 UiList_Create.c:28; 0 (UiElementRuntime.c:152) */
} UiListCreateInfo;
SYSTEM_DATA_ASSERT_SIZE(UiListCreateInfo, UI_LIST_CREATE_INFO_SIZE);

typedef struct UiList {
    UiObj object;                   /* 0x00 handler UiList_NoopMessageHandler (UiList_Create.c:14) */
    UiObj *renderObject;            /* 0x7c UiList_Create.c:15; handler UiList_RenderHandler; its elementStorage holds the cells */
    UiObj *owner;                   /* 0x80 UiList_Create.c:18; receives the list's control events (UiList_SendIndexedControlEvent.c:9, :20); */
                                    /*      hit rects are offset by its position (UiList_AddGridHitRects.c:27-28) */
    void *drawCallbackContext;      /* 0x84 UiList_Create.c:17; first drawCallback argument (UiList_DrawItems.c:68) */
    UiLayoutHeader *cellLayout;     /* 0x88 UiList_Create.c:21; cell height read UiList_ConfigureMinimumRowsAndItemCount.c:8, :12 */
    u8 *hitRects;                   /* 0x8c UiList_InitHitRects.c:10; UiList_ConfigureGrid.c:42-43; UiList_UpdateNavigation.c */
    u16 unk_90;                     /* 0x90 the list's width at creation (UiElementRuntime.c:161) */
    u16 viewportHeightLimit;        /* 0x92 visible rows are capped to this height (UiList_ConfigureGrid.c:25-29); */
                                    /*      UiElementRuntime.c:162, UiList_ConfigureMinimumRowsAndItemCount.c:13 */
    s16 cellWidth;                  /* 0x94 UiList_Create.c:22; UiList_ConfigureGrid.c:23 */
    s16 cellHeight;                 /* 0x96 UiList_Create.c:23; UiList_GetRowsForHeight.c:11 */
    s16 minimumRowCount;            /* 0x98 floor for the visible row count (UiList_SetVisibleRowCount.c:19-22); */
                                    /*      UiElementRuntime.c:163, UiList_ConfigureMinimumRowsAndItemCount.c:14 */
    s16 unk_9a;                     /* 0x9a the layout's column count at creation (UiElementRuntime.c:164) */
    s16 rowCount;                   /* 0x9c UiList_Create.c:26; ceil(itemCount / columnCount) (UiList_ConfigureGrid.c:22) */
    s16 columnCount;                /* 0x9e UiList_Create.c:24; UiList_ConfigureGrid.c:21 */
    s16 itemCount;                  /* 0xa0 UiList_Create.c:27; UiList_ConfigureGrid.c:20; UiList_DrawItems.c:37 */
    s16 cursorColumn;               /* 0xa2 column within the visible cells (UiList_Create.c:19; UiList_SetCursorAndScrollFromIndices.c:70-78) */
    s16 cursorRow;                  /* 0xa4 row within the visible cells (UiList_Create.c:20; UiList_SetCursorAndScrollFromIndices.c:57-64) */
    s16 scrollRow;                  /* 0xa6 first visible row (UiList_Create.c:20; UiList_UpdateScrollOffset.c:6) */
    s16 scrollColumn;               /* 0xa8 first visible column (UiList_Create.c:19; UiList_UpdateScrollOffset.c:5) */
    s16 hasScrollableRows;          /* 0xaa 1 when rowCount exceeds the visible rows (UiList_ConfigureGrid.c:37-40); 0 at creation (UiElementRuntime.c:168) */
    u8 scrollbarTrackColorIndex;    /* 0xac UiElementRuntime.c:166; UiList_RenderHandler.c:38 */
    u8 scrollbarThumbColorIndex;    /* 0xad UiElementRuntime.c:167; UiList_RenderHandler.c:39 */
    s16 scrollbarXOffset;           /* 0xae UiElementRuntime.c:170; UiList_RenderHandler.c:44, UiList_AddScrollbarHitRects.c:24 */
    s32 scrollbarDepthBase;         /* 0xb0 draw depth for the scrollbar (UiList_DrawItems.c:89, :106; UiList_RenderHandler.c:40) */
    u16 confirmKeyMask;             /* 0xb4 1 at creation (UiList_Create.c:29); UiList_HandleInput.c:30 */
    u16 cancelKeyMask;              /* 0xb6 2 at creation (UiList_Create.c:30); UiList_HandleInput.c:45 */
    s8 cancelSoundId;               /* 0xb8 4 at creation (UiList_Create.c:32); UI_LIST_ACTION_CANCEL (UiList_PlayActionSound.c:16) */
    s8 confirmSoundId;              /* 0xb9 1 at creation (UiList_Create.c:31); UI_LIST_ACTION_CONFIRM (UiList_PlayActionSound.c:13) */
    s8 confirmNonzeroResultSoundId; /* 0xba 0xa at creation (UiList_Create.c:33); played when the confirm event returns */
                                    /*      nonzero (UiList_HandleInput.c:38-41, UiList_PlayActionSound.c:19) */
    s8 navigationSoundId;           /* 0xbb 8 at creation (UiList_Create.c:34); UiList_HandleInput.c:27, UiList_PlayActionSound.c:22 */
    u16 hitElementId;               /* 0xbc cell element the hit rects use, 0xffff = whole cell (UiList_Create.c:38; */
                                    /*      UiList_AddGridHitRects.c:29-33; UiList_ConfigureGrid.c:43) */
    u8 confirmTextPanelId;          /* 0xbe touch state 3 of this text panel confirms (UiList_UpdateNavigation.c:113-115) */
    u8 cancelTextPanelId;           /* 0xbf touch state 3 of this text panel cancels (UiList_UpdateNavigation.c:109-111) */
    u8 unk_c0[4];                   /* 0xc0 */
    union {
        u32 flagsWord;              /* 0xc4 */
        struct {
            s32 scrollbarSideMode : 2; /* bits 0-1: 0 = scrollbar at the right edge (UiList_RenderHandler.c:41-42, */
                                    /*      UiList_AddScrollbarHitRects.c:21-22); 0 at creation (UiElementRuntime.c:169) */
            s32 unk_c4_2 : 2;       /* bits 2-3: cleared on touch (UiList_UpdateNavigation.c:76, :119); bit 3 / bit 2 block */
                                    /*      the down / up scrollbar page step (:194, :199) */
            s32 hitTestEnabled : 1; /* bit 4: 1 at creation (UiList_Create.c:35); UiObj_SetHitTestEnabled.c:10 (with the */
                                    /*      hit rects, UiObj_SetHitRectsEnabled.c:12); UiList_HandleInput.c:18 needs bits 4 and 5 */
            s32 inputEnabled : 1;   /* bit 5: 1 at creation (UiList_Create.c:36); UiList_HandleInput.c:18; written from */
                                    /*      ItemMenu_SetAbilityPreviewInputEnabled (src/ov008/ItemMenuAbilityPreviewRuntime.c:153) */
            s32 actionSoundsSuppressed : 1; /* bit 6: UiList_PlayActionSound.c:8; 0 at creation (UiList_Create.c:37) */
            s32 scrollbarEnabled : 1; /* bit 7: descriptor flag 0x20 (UiElementRuntime.c:165); UiList_RenderHandler.c:33 */
            s32 selectionChangedLatch : 1; /* bit 8: set when touch or keys move the selection (UiList_UpdateNavigation.c:95, :240) */
            s32 unk_c4_9 : 1;       /* bit 9 */
            s32 outsideTouchCancelEnabled : 1; /* bit 10: a touch outside every hit rect cancels (UiList_UpdateNavigation.c:107); */
                                    /*      set by owners (src/ov011/PartyMenu_InitConfiguredWindow.c:50) */
            s32 outsideTouchPending : 1; /* bit 11: UiList_UpdateNavigation.c:77-80 */
            s32 skipHitRectPopulation : 1; /* bit 12: UiList_InitHitRects.c:11; UiList_ConfigureGrid.c:43 */
            s32 unk_c4_13 : 19;     /* bits 13-31 */
        };
    };
    UiListDrawCallback drawCallback; /* 0xc8 UiList_Create.c:28; UiList_SetItemDrawCallback.c:6; UiList_DrawItems.c:36 */
} UiList;
SYSTEM_DATA_ASSERT_SIZE(UiList, UI_LIST_SIZE);

#endif

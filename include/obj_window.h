#ifndef FFTA2_OBJ_WINDOW_H
#define FFTA2_OBJ_WINDOW_H

#include "types.h"
#include "assert_size.h"

/*
 * Obj windows: the message, framed, list and tile-text windows that the
 * Obj_* code keeps on gObjManager's object list. They are a different record
 * from the UI object tree in ui_object.h (UiObj): this family is a doubly
 * linked list found by id (src/main/Obj_FindById.c:4-12), not a tree.
 *
 * Every kind starts with the same 0x274-byte base, which Obj_InitBaseState
 * zero-fills and initialises (Obj_InitBaseState.c:5-13); the framed window
 * (Obj_CreateFramedWindow.c:57), list window (Obj_CreateListWindow.c:113),
 * side-sliding message window (Obj_CreateSideSlidingMessageWindow.c:48) and
 * tile text (ObjTileTextRuntime.c:42) all call it. Each kind's own fields
 * follow the base (ObjMessageWindow, ObjFramedWindow, ObjListWindow,
 * ObjTileText below).
 *
 * No byte of the base has a different meaning in different kinds, so the
 * base has no per-kind union. Some base fields are read by one kind only,
 * and their comments say which: the title row index (list windows), the
 * glyph palette offset (framed windows). The hit-rect storage at 0x19c is
 * shared: list windows fill it with row hit rects, text pages with choice
 * hit rects (ObjMessageMarker.c:175), and the common close request
 * releases it.
 *
 * Fields carry the file:line of a reader or writer (src/main/ unless the
 * path says otherwise); unk_ fields have no proven meaning.
 */

#define OBJ_WINDOW_SIZE 0x274
#define OBJ_WINDOW_FRAME_PIECE_SIZE 0x28
#define OBJ_WINDOW_FRAME_PIECE_COUNT 9
#define OBJ_WINDOW_TITLE_SIZE 0x5c

/* ObjWindow.kind (Obj_DestroyAll.c:20-37, Obj_DrawAll.c, Obj_TranslateById.c) */
#define OBJ_WINDOW_KIND_MESSAGE 0
#define OBJ_WINDOW_KIND_FRAMED 1      /* Obj_CreateFramedWindow.c:98 */
#define OBJ_WINDOW_KIND_LIST 2
#define OBJ_WINDOW_KIND_TILE_TEXT 3   /* freed from resource heap 4 (Obj_DestroyAll.c:33-37) */

/* ObjWindow.statusCode values with a proven meaning */
#define OBJ_WINDOW_STATUS_CLOSED 5    /* a close-and-destroy request destroys the window (Obj_UpdateAllAndCollectBounds.c:54) */
#define OBJ_WINDOW_STATUS_NONE 6      /* returned for a missing id (Obj_GetStateById.c:9) */

/* ObjWindow.controlFlags bits read or written as masks */
#define OBJ_WINDOW_FLAG_CURRENT 0x10  /* Obj_SetCurrentById.c:10-12 */

/* One of the nine frame quads (Obj_CreateFramedWindow.c:173-208). */
typedef struct ObjWindowFramePiece {
    u8 enabled;                     /* 0x00 Obj_CreateFramedWindow.c:173 */
    u8 xOffsetPixels;               /* 0x01 */
    u8 yOffsetPixels;               /* 0x02 */
    u8 sourceWidthPixels;           /* 0x03 Obj_CreateFramedWindow.c:175 */
    u8 sourceHeightPixels;          /* 0x04 Obj_CreateFramedWindow.c:186 */
    u8 drawWidthPixels;             /* 0x05 Obj_CreateFramedWindow.c:185, :192 */
    u8 drawHeightPixels;            /* 0x06 Obj_CreateFramedWindow.c:186, :196 */
    u8 unk_07;                      /* 0x07 */
    s32 textureU[4];                /* 0x08 fx12 */
    s32 textureV[4];                /* 0x18 fx12 */
} ObjWindowFramePiece;
SYSTEM_DATA_ASSERT_SIZE(ObjWindowFramePiece, OBJ_WINDOW_FRAME_PIECE_SIZE);

/*
 * A title quad; the selector is 0 at init (Obj_InitBaseState.c:8-9). Bytes
 * 0x04-0x57 are drawn as one Graphics_DrawQuadWithVertexColors record
 * (Obj_DrawWindowFrame.c:84-85).
 */
typedef struct ObjWindowTitle {
    s32 titleSelector;              /* 0x00 drawn when > 1 (Obj_DrawWindowFrame.c:84-85) */
    s16 xOffsetPixels;              /* 0x04 Obj_CreateFramedWindow.c:86 */
    s16 yOffsetPixels;              /* 0x06 */
    s32 depthOffset;                /* 0x08 Obj_CreateFramedWindow.c:88 */
    s32 unk_0c;                     /* 0x0c */
    s32 widthFx12;                  /* 0x10 Obj_CreateFramedWindow.c:89 */
    s32 heightFx12;                 /* 0x14 */
    s16 vertexColors[4];            /* 0x18 0x7fff (Obj_CreateFramedWindow.c:91) */
    u8 polygonAlpha;                /* 0x20 Obj_CreateFramedWindow.c:95 */
    u8 unk_21[3];                   /* 0x21 */
    s32 textureFormat;              /* 0x24 Obj_CreateFramedWindow.c:71 */
    s32 textureWidthSizeCode;       /* 0x28 */
    s32 textureHeightSizeCode;      /* 0x2c */
    s32 textureAddress;             /* 0x30 */
    s32 paletteAddress;             /* 0x34 Obj_CreateFramedWindow.c:77 */
    s32 textureU[4];                /* 0x38 Obj_CreateFramedWindow.c:78-85 */
    s32 textureV[4];                /* 0x48 */
    u8 rowIndex;                    /* 0x58 list window, secondary title: its text row (Obj_ConfigureListWindowTitleGraphics.c:45, :117; Obj_BuildListTextRows.c:143) */
    u8 unk_59[3];                   /* 0x59 */
} ObjWindowTitle;
SYSTEM_DATA_ASSERT_SIZE(ObjWindowTitle, OBJ_WINDOW_TITLE_SIZE);

typedef struct ObjWindow {
    struct ObjWindow *prev;         /* 0x00 list link (DList_Remove.c:3) */
    struct ObjWindow *next;         /* 0x04 Obj_FindById.c:10 */
    s32 id;                         /* 0x08 -1 at init (Obj_InitBaseState.c:6); list's next id (Obj_CreateFramedWindow.c:97); Obj_FindById.c:9 */
    s32 kind;                       /* 0x0c OBJ_WINDOW_KIND_*; -1 at init (Obj_InitBaseState.c:7); Obj_DestroyAll.c:20 */
    s16 x;                          /* 0x10 Obj_GetRectById.c:10 */
    s16 y;                          /* 0x12 */
    u16 width;                      /* 0x14 Obj_GetRectById.c:11 */
    u8 height;                      /* 0x16 */
    u8 unk_17;                      /* 0x17 */
    ObjWindowFramePiece framePieces[OBJ_WINDOW_FRAME_PIECE_COUNT]; /* 0x18 Obj_CreateFramedWindow.c:185-208 */
    s32 frameTextureFormat;         /* 0x180 */
    s32 frameTextureWidthSizeCode;  /* 0x184 */
    s32 frameTextureHeightSizeCode; /* 0x188 */
    u32 frameTextureAddress;        /* 0x18c unsigned: shifted right logically (Obj_DrawWindowFrame.c:89) */
    u32 framePaletteAddress;        /* 0x190 Obj_DrawWindowFrame.c:90 */
    s16 transitionDelayTicks;       /* 0x194 Obj_CreateListWindow.c:281 */
    u8 frameAlpha;                  /* 0x196 0x1f at init (Obj_InitBaseState.c:11) */
    u8 screenOverlayAlpha;          /* 0x197 0x10 at init (Obj_InitBaseState.c:12); Obj_SetScreenOverlayAlphaById.c:10; alpha of the 256x192 quad (Obj_DrawWindowFrame.c:54-60) */
    u32 unk_198;                    /* 0x198 copied from the text input (Obj_SetMessageWindowText.c:19, Obj_BuildListTextRows.c:95) into each text row's parameters +0x148 (Obj_BuildListTextRows.c:128) */
    s32 hitRectStorage;             /* 0x19c list rows (Obj_InitListHitRects.c:18, Obj_ProcessListInput.c:58), text choices (ObjMessageMarker.c:175); released on close (Obj_RequestClose.c:9-11) */
    s32 lifecycleState;             /* 0x1a0 */
    s32 statusCode;                 /* 0x1a4 OBJ_WINDOW_STATUS_* (Obj_GetStateById.c:8, Obj_UpdateAllAndCollectBounds.c:54) */
    s32 frameScaleFx12;             /* 0x1a8 Obj_DrawWindowFrame.c:64 */
    s16 frameColor;                 /* 0x1ac 0x7fff at init (Obj_InitBaseState.c:10); Obj_DrawWindowFrame.c:92 */
    u8 unk_1ae[2];                  /* 0x1ae */
    ObjWindowTitle titles[2];       /* 0x1b0 primary, secondary (Obj_DrawWindowFrame.c:84-85) */
    s32 *closeDestroyObjectIdInOut; /* 0x268 Obj_RequestCloseAndDestroyByIdPointer.c:12; Obj_UpdateAllAndCollectBounds.c:54 */
    s32 glyphPaletteOffset;         /* 0x26c 0 at init (Obj_InitBaseState.c:13); framed-window text rows (Obj_SetFramedWindowText.c:40, Obj_SetFramedWindowTextLines.c:74) */
    union {
        u32 controlFlags;           /* 0x270 Obj_SetCurrentById.c:10-12 */
        struct {
            u32 destroyWhenClosed : 1; /* bit 0 Obj_RequestCloseAndDestroyByIdPointer.c:11; Obj_UpdateAllAndCollectBounds.c:54 */
            u32 updateEnabled : 1;  /* bit 1 Obj_SetUpdateEnabled.c:5 */
            u32 drawEnabled : 1;    /* bit 2 Obj_SetDrawEnabled.c:5 */
            u32 timedTextPauseFlag : 1; /* bit 3 Obj_SetTimedTextPauseFlag.c:5 */
            u32 isCurrent : 1;      /* bit 4 Obj_ClearCurrent.c:7; OBJ_WINDOW_FLAG_CURRENT */
            u32 openSoundSuppressed : 1; /* bit 5 Obj_CreateSideSlidingMessageWindow.c:148, Obj_CreateListWindow.c:287 */
            u32 closeSoundSuppressed : 1; /* bit 6 Obj_CreateSideSlidingMessageWindow.c:149 */
            u32 textCentered : 1;   /* bit 7 Obj_SetFramedWindowTextLines.c:49; creation bit 2 (Obj_CreateFramedWindow.c:278), textCentered at EventScript_UpdateMessageWindowTask.c:8 */
            u32 screenOverlayEnabled : 1; /* bit 8 draws the screenOverlayAlpha quad (Obj_DrawWindowFrame.c:50) */
            u32 confirmationSoundsSuppressed : 1; /* bit 9 Obj_CreateListWindow.c:285 */
            u32 cancellationSoundSuppressed : 1; /* bit 10 Obj_CreateListWindow.c:286 */
            u32 unk_270_11 : 1;     /* bits 11, 13: set from creation parameters (Obj_CreateFramedWindow.c:58, :275); no reader in build/ghidra/c */
            u32 linearGlyphUpload : 1; /* bit 12 framed text rows use TextObject_CreateWithLinearGlyphUpload (Obj_BuildWindowTextPage.c:313-314) */
            u32 unk_270_13 : 1;
            u32 unk_270_14 : 18;    /* bits 14-31 */
        };
    };
} ObjWindow;
SYSTEM_DATA_ASSERT_SIZE(ObjWindow, OBJ_WINDOW_SIZE);

/*
 * The kinds. Each starts with the base; the size is the creator's
 * allocation. Message (kind 0) and framed (kind 1) windows share the text
 * page state that follows the base (ObjTextWindow); the *ById accessors
 * treat both kinds alike (Obj_GetMessageTextStateById.c:9-10,
 * Obj_ExchangeMessageTextModeById.c:11-17).
 */
#define OBJ_MESSAGE_WINDOW_SIZE 0x368   /* Obj_CreateSideSlidingMessageWindow.c:44-45 */
#define OBJ_FRAMED_WINDOW_SIZE 0x390    /* Obj_CreateFramedWindow.c:52-53 */
#define OBJ_LIST_WINDOW_SIZE 0x908      /* Obj_CreateListWindow.c:62-63 */
#define OBJ_TILE_TEXT_SIZE 0x3a0        /* ObjTileTextRuntime.c:40-41 */
#define OBJ_WINDOW_TEXT_STATE_SIZE 0xe0
#define OBJ_WINDOW_TEXT_CONTROL_COUNT 16
#define OBJ_WINDOW_CHOICE_COUNT 4
#define OBJ_LIST_WINDOW_ROW_COUNT 0x80

/* A text control code recorded while a page is built, acted on as the page reveals (ObjMessageMarker.c:72-96). */
typedef struct ObjWindowTextControl {
    s32 type;                       /* 0x00 ObjMessageMarker.c:73 */
    s16 argument;                   /* 0x04 ObjMessageMarker.c:75 */
    u8 rowIndex;                    /* 0x06 */
    u8 rowByteIndex;                /* 0x07 ObjMessageMarker.c:75 */
} ObjWindowTextControl;
SYSTEM_DATA_ASSERT_SIZE(ObjWindowTextControl, 8);

typedef struct ObjWindowChoiceFlags {
    u32 confirmationDisabled : 1;   /* Obj_SetChoiceDisabledWithTextColorById.c:18 */
    u32 unk_1 : 31;
} ObjWindowChoiceFlags;

/* The choices of a text page (cleared at Obj_ResetWindowTextState.c:22-26). */
typedef struct ObjWindowChoiceState {
    u8 choiceCount;                 /* 0x00 Obj_SetChoiceDisabledWithTextColorById.c:14 */
    u8 initialChoiceIndex;          /* 0x01 ObjMessageMarker.c:113 */
    u8 selectedChoiceIndex;         /* 0x02 ObjMessageMarker.c:113 */
    u8 markedChoiceIndex;           /* 0x03 set by control code 8 with argument 1 (Obj_BuildWindowTextPage.c:130); Obj_GetWindowChoiceIndexById.c:9-10 */
    s16 touchConfirmationIndex;     /* 0x04 ObjMessageMarker.c:231 */
    s16 touchChoiceIndex;           /* 0x06 ObjMessageMarker.c:179 */
    s16 choiceTextObjectIds[OBJ_WINDOW_CHOICE_COUNT]; /* 0x08 -1 when reset (Obj_ResetWindowTextState.c:25); Obj_SetChoiceDisabledWithTextColorById.c:19 */
    ObjWindowChoiceFlags choiceFlags[OBJ_WINDOW_CHOICE_COUNT]; /* 0x10 Obj_SetChoiceDisabledWithTextColorById.c:18 */
} ObjWindowChoiceState;
SYSTEM_DATA_ASSERT_SIZE(ObjWindowChoiceState, 0x20);

/*
 * Text page state of message and framed windows, at 0x274. Reset by
 * Obj_ResetWindowTextState.c:8-41 and stepped by
 * Obj_StepWindowTextAndChoiceState (ObjMessageMarker.c:28-).
 */
typedef struct ObjWindowTextState {
    struct ObjWindow *window;       /* 0x00 the owning window (Obj_SetMessageWindowText.c:18) */
    s16 textByteCount;              /* 0x04 signed (Obj_BuildNextMessageWindowTextPage.c:9); Obj_ClearMessageWindowText.c:14 */
    u8 unk_06[2];                   /* 0x06 */
    s32 textBuffer;                 /* 0x08 freed when owned (Obj_ClearMessageWindowText.c:9-13) */
    s32 nextPageCursor;             /* 0x0c Obj_BuildNextMessageWindowTextPage.c:8 */
    s32 pageAdvanceMode;            /* 0x10 ObjMessageMarker.c:104 */
    s32 state;                      /* 0x14 ObjMessageMarker.c:58; Obj_GetMessageTextStateById.c:9 */
    s32 timer;                      /* 0x18 -1 when reset (Obj_ResetWindowTextState.c:18); ObjMessageMarker.c:61 */
    s32 revealDelayMode;            /* 0x1c Obj_ExchangeMessageTextModeById.c:12-13 */
    u8 controlCount;                /* 0x20 ObjMessageMarker.c:100 */
    u8 unk_21[3];                   /* 0x21 */
    ObjWindowTextControl controls[OBJ_WINDOW_TEXT_CONTROL_COUNT]; /* 0x24 ObjMessageMarker.c:72 */
    ObjWindowChoiceState choices;   /* 0xa4 */
    void (*destroyTextCallback)(struct ObjWindow *window);          /* 0xc4 Obj_SetMessageWindowText.c:24 */
    void (*buildNextPageCallback)(struct ObjWindow *window);        /* 0xc8 Obj_SetMessageWindowText.c:25 */
    s32 (*isTextRevealCompleteCallback)(struct ObjWindow *window);  /* 0xcc Obj_SetMessageWindowText.c:26; ObjMessageMarker.c:102 */
    void (*setTextVisibleCallback)(struct ObjWindow *window, s32 visible); /* 0xd0 Obj_SetMessageWindowText.c:27 */
    s32 (*isGlyphRevealCompleteCallback)(struct ObjWindow *window, s32 rowIndex, s32 rowByteIndex); /* 0xd4 Obj_SetMessageWindowText.c:28; ObjMessageMarker.c:75 */
    void (*fastForwardTextCallback)(struct ObjWindow *window);      /* 0xd8 Obj_SetMessageWindowText.c:29; ObjMessageMarker.c:101 */
    u32 ownsTextBuffer : 1;         /* 0xdc bit 0 Obj_SetMessageWindowText.c:21; Obj_ClearMessageWindowText.c:10 */
    u32 textAdvanceInputSuppressed : 1; /* bit 1 Obj_SetTextAdvanceInputSuppressedById.c:9-10 */
    u32 choiceCancellationDisabled : 1; /* bit 2 Obj_SetMessageWindowText.c:22; Obj_SetWindowTextById.c:20 */
    u32 cancelButtonAdvancesText : 1;   /* bit 3 ObjMessageMarker.c:56 */
    u32 touchTextAdvanceDisabled : 1;   /* bit 4 ObjMessageMarker.c:51 */
    u32 unk_dc_5 : 27;
} ObjWindowTextState;
SYSTEM_DATA_ASSERT_SIZE(ObjWindowTextState, OBJ_WINDOW_TEXT_STATE_SIZE);

/* The prefix that message and framed windows share. */
typedef struct ObjTextWindow {
    ObjWindow base;
    ObjWindowTextState text;        /* 0x274 */
} ObjTextWindow;

/* Kind 0: the side-sliding message window. */
typedef struct ObjMessageWindow {
    ObjWindow base;
    ObjWindowTextState text;        /* 0x274 */
    s16 lineTextObjectIds[3];       /* 0x354 Obj_TranslateMessageWindow.c:15 */
    u8 unk_35a[2];                  /* 0x35a */
    s32 placementMode;              /* 0x35c Obj_CreateSideSlidingMessageWindow.c:46; Obj_UpdateMessageWindow.c:15 */
    s32 faceTextureEnabled;         /* 0x360 Obj_DrawMessageWindow.c:14 */
    u32 autoCloseSuppressed : 1;    /* 0x364 bit 0 Obj_SetMessageAutoCloseSuppressedById.c:7; Obj_UpdateMessageWindow.c:39 */
    u32 unk_364_1 : 31;
} ObjMessageWindow;
SYSTEM_DATA_ASSERT_SIZE(ObjMessageWindow, OBJ_MESSAGE_WINDOW_SIZE);

/* Kind 1: the framed window; Obj_CreateMessageWindow builds one too (Obj_CreateMessageWindow.c:13-14). */
typedef struct ObjFramedWindow {
    ObjWindow base;
    ObjWindowTextState text;        /* 0x274 */
    s16 primaryLineTextObjectIds[10];   /* 0x354 -1 at creation (Obj_CreateFramedWindow.c:287) */
    s16 secondaryLineTextObjectIds[10]; /* 0x368 Obj_CreateFramedWindow.c:288 */
    s32 sizeMode;                   /* 0x37c Obj_CreateFramedWindow.c:54, :99 */
    s32 transitionMode;             /* 0x380 Obj_CreateFramedWindow.c:273; Obj_DrawWindowFrame.c:75 */
    s32 showTextOnOpenMode;         /* 0x384 Obj_CreateMessageWindow.c:15; Obj_UpdateFramedWindow.c:33 */
    s32 frameStyle;                 /* 0x388 Obj_CreateFramedWindow.c:141; Obj_DrawFramedWindow.c:8 */
    u32 pageAdvanceEnabled : 1;     /* 0x38c bit 0: a page without choices waits otherwise (ObjMessageMarker.c:120); creation bit 5 (Obj_CreateFramedWindow.c:282), pageAdvanceEnabled at EventScript_UpdateMessageWindowTask.c:8 */
    u32 useHeap8ForGlyphUpload : 1; /* bit 1 creation bit 9 (Obj_CreateFramedWindow.c:283); Obj_SetFramedWindowText.c:36 */
    u32 unk_38c_2 : 30;
} ObjFramedWindow;
SYSTEM_DATA_ASSERT_SIZE(ObjFramedWindow, OBJ_FRAMED_WINDOW_SIZE);

/* Kind 2: the list window. Row text objects are TextObject records. */
typedef struct ObjListWindow {
    ObjWindow base;
    void *primaryRowTextObjects[OBJ_LIST_WINDOW_ROW_COUNT];   /* 0x274 Obj_RefreshListGlyphUploads.c:28 */
    void *secondaryRowTextObjects[OBJ_LIST_WINDOW_ROW_COUNT]; /* 0x474 */
    s16 extraTextObjectId;          /* 0x674 Obj_DestroyListTextObjects.c:31 */
    u8 unk_676[2];                  /* 0x676 */
    s32 widthCalculationMode;       /* 0x678 Obj_CalculateListWindowWidth.c:40 */
    s32 listLayoutMode;             /* 0x67c Obj_BuildListTextRows.c:97; Obj_DrawListWindow.c:79 */
    s32 visibilityTransitionMode;   /* 0x680 Obj_UpdateListWindow.c:49; Obj_DrawWindowFrame.c:78 */
    s32 frameStyleSelector;         /* 0x684 Obj_UpdateListWindow.c:171 */
    s32 scrollPixelsRemaining;      /* 0x688 0x10 when a row scroll starts (Obj_ProcessListInput.c:223), -4 per step until <= 0 (:283-290); Obj_BuildListTextRows.c:94 */
    u8 choiceCount;                 /* 0x68c Obj_SetChoiceDisabled.c:7 */
    u8 visibleChoiceRowCount;       /* 0x68d Obj_InitListHitRects.c:34 */
    u8 selectedChoice;              /* 0x68e Obj_GetSelectedItemById.c:7 */
    u8 selectionRowWithinView;      /* 0x68f Obj_InitListHitRects.c:26 */
    s32 rowScrollState;             /* 0x690 Obj_ProcessListInput.c:44 */
    s16 targetX;                    /* 0x694 Obj_SnapListWindowToTargetX.c:9 */
    s16 unk_696;                    /* 0x696 0 at placement (Obj_ConfigureListWindowHeightAndPlacement.c:51) */
    u8 scrollbarEnabled;            /* 0x698 Obj_InitListHitRects.c:22 */
    u8 scrollbarTrackHeight;        /* 0x699 Obj_InitListHitRects.c:39 */
    u8 unk_69a;                     /* 0x69a visible rows * track height / rows (Obj_BuildListTextRows.c:216) */
    u8 unk_69b;                     /* 0x69b */
    u16 rowItemIds[OBJ_LIST_WINDOW_ROW_COUNT]; /* 0x69c Obj_GetSelectedItemById.c:7; Obj_FindItemIndexById.c:12 */
    u8 rowFlags[OBJ_LIST_WINDOW_ROW_COUNT];    /* 0x79c bit 0 disabled (Obj_SetChoiceDisabled.c:11); Obj_GetChoiceFlags.c:2 */
    s32 *rowGlyphDestinations;      /* 0x81c Obj_RefreshListGlyphUploads.c:32; freed at Obj_ReleaseListResources.c:14 */
    u16 (*heldInputCallback)(void);     /* 0x820 Pad_GetHeld by default (Obj_CreateListWindow.c:65); Obj_ProcessListInput.c:123 */
    u16 (*pressedInputCallback)(void);  /* 0x824 Obj_ProcessListInput.c:56 */
    u16 (*repeatInputCallback)(void);   /* 0x828 Obj_ProcessListInput.c:122 */
    u16 confirmButtonMask;          /* 0x82c Obj_ProcessListInput.c:90 */
    u16 cancelButtonMask;           /* 0x82e Obj_SetCancelKeyMaskById.c:5 */
    u16 lastChoiceKeyMask;          /* 0x830 Obj_ProcessListInput.c:102; Obj_GetLastChoiceKeyMaskById.c:5 */
    u16 choiceIndicatorsVisible;    /* 0x832 Obj_SetChoiceIndicatorsVisible.c:2; Obj_DrawListWindow.c:142 */
    ObjWindowFramePiece threePieceOverlayQuads[3]; /* 0x834 Obj_CreateListWindow.c:158 */
    ObjWindowFramePiece twoPieceOverlayQuads[2];   /* 0x8ac Obj_CreateListWindow.c:166 */
    u8 unk_8fc[4];                  /* 0x8fc */
    s16 touchSelectionRow;          /* 0x900 Obj_ProcessListInput.c:64 */
    s16 touchConfirmationRow;       /* 0x902 Obj_InitListHitRects.c:50 */
    s16 scrollbarTopInsetPixels;    /* 0x904 Obj_InitListHitRects.c:37 */
    u8 outsideTouchPending;         /* 0x906 Obj_ProcessListInput.c:65 */
    u8 outsideTouchCancelDisabled;  /* 0x907 Obj_ProcessListInput.c:85 */
} ObjListWindow;
SYSTEM_DATA_ASSERT_SIZE(ObjListWindow, OBJ_LIST_WINDOW_SIZE);

/*
 * Obj_CreateListWindow's two inputs (Obj_CreateListWindow.c:44): the
 * creation parameters and the row data. Callers clear 0x4c and 0x510 bytes
 * of them before filling them (BattleMenuChoiceRuntime.c:658, :661, spelled
 * sizeof there; UiWindow_StartChoiceRequest.c:50; src/ov003/WorldMapMenus.c:46, :61;
 * src/ov008/Shop_CreateMainChoiceWindow.c:15, :31). Both sizes are those
 * clears: the last fields read are the flag word at 0x48
 * (Obj_CreateListWindow.c:73, :285-288) and the flag byte at 0x50c
 * (Obj_BuildListTextRows.c:119, :160).
 */
#define OBJ_LIST_WINDOW_CREATE_INFO_SIZE 0x4c
#define OBJ_LIST_WINDOW_ROW_DATA_SIZE 0x510

/* Passed to Obj_BuildListTextRows by value (Obj_CreateListWindow.c:305). */
typedef struct ObjListWindowTextRowLayout {
    s32 secondaryTextAlignmentMode; /* 0x00 Obj_BuildListTextRows.c:162; 2 adds the secondary width (Obj_CalculateListWindowWidth.c:58) */
    u8 columnGapPixels;             /* 0x04 Obj_BuildListTextRows.c:91; Obj_CalculateListWindowWidth.c:61 */
    u8 rightPaddingPixels;          /* 0x05 Obj_BuildListTextRows.c:90; Obj_CalculateListWindowWidth.c:61 */
    s16 secondaryGlyphCountFloor;   /* 0x06 Obj_BuildListTextRows.c:87, :93 */
} ObjListWindowTextRowLayout;
SYSTEM_DATA_ASSERT_SIZE(ObjListWindowTextRowLayout, 8);

typedef struct ObjListWindowCreateInfo {
    s32 listLayoutMode;             /* 0x00 ObjListWindow.listLayoutMode (Obj_CreateListWindow.c:74) */
    s32 widthMode;                  /* 0x04 ObjListWindow.widthCalculationMode (Obj_CreateListWindow.c:75) */
    s32 transitionMode;             /* 0x08 ObjListWindow.visibilityTransitionMode (Obj_CreateListWindow.c:76, :252) */
    s32 placementCornerMode;        /* 0x0c Obj_ConfigureListWindowHeightAndPlacement.c:46, :48 */
    s32 frameStyle;                 /* 0x10 Obj_CreateListWindow.c:70; Obj_ConfigureListWindowTitleGraphics.c:71 */
    s16 xOffsetPixels;              /* 0x14 Obj_ConfigureListWindowHeightAndPlacement.c:46-47 */
    s16 yOffsetPixels;              /* 0x16 Obj_ConfigureListWindowHeightAndPlacement.c:48-49 */
    u16 widthPixels;                /* 0x18 Obj_CalculateListWindowWidth.c:43, :50 */
    u8 visibleRowCount;             /* 0x1a Obj_CreateListWindow.c:78 */
    u8 initialChoice;               /* 0x1b clamped to the row count (Obj_CreateListWindow.c:91, :93) */
    s8 preferredSelectionRow;       /* 0x1c used when 0 < row < visibleRowCount (Obj_CreateListWindow.c:94-95) */
    u8 unk_1d[3];                   /* 0x1d */
    s32 primaryTitleSelector;       /* 0x20 Obj_ConfigureListWindowTitleGraphics.c:43 */
    s32 secondaryTitleSelector;     /* 0x24 Obj_ConfigureListWindowTitleGraphics.c:44 */
    u8 secondaryTitleRowIndex;      /* 0x28 Obj_ConfigureListWindowTitleGraphics.c:45 */
    u8 unk_29[3];                   /* 0x29 */
    ObjListWindowTextRowLayout textRowLayout; /* 0x2c Obj_CreateListWindow.c:305 */
    u32 extraText;                  /* 0x34 encoded text, drawn for layout mode 2 (Obj_CreateListWindow.c:306, :312); */
                                    /*      Obj_CalculateListWindowWidth.c:87 */
    u8 minimumWidthPixels;          /* 0x38 Obj_CalculateListWindowWidth.c:97 */
    u8 unk_39[3];                   /* 0x39 */
    u16 (*heldInputCallback)(void);     /* 0x3c replaces Pad_GetHeld when set (Obj_CreateListWindow.c:112) */
    u16 (*pressedInputCallback)(void);  /* 0x40 Obj_CreateListWindow.c:110 */
    u16 (*repeatInputCallback)(void);   /* 0x44 Obj_CreateListWindow.c:111 */
    union {
        u32 flagsWord;              /* 0x48 */
        struct {
            u32 openSoundSuppressed : 1;          /* bit 0 Obj_CreateListWindow.c:287 */
            u32 closeSoundSuppressed : 1;         /* bit 1 Obj_CreateListWindow.c:288 */
            u32 confirmationSoundsSuppressed : 1; /* bit 2 Obj_CreateListWindow.c:285 */
            u32 cancellationSoundSuppressed : 1;  /* bit 3 Obj_CreateListWindow.c:286 */
            u32 outsideTouchCancelDisabled : 1;   /* bit 4 Obj_CreateListWindow.c:73 */
            u32 unk_48_5 : 27;                    /* bits 5-31 */
        };
    };
} ObjListWindowCreateInfo;
SYSTEM_DATA_ASSERT_SIZE(ObjListWindowCreateInfo, OBJ_LIST_WINDOW_CREATE_INFO_SIZE);

typedef struct ObjListWindowRowData {
    u8 rowCount;                    /* 0x000 Obj_CreateListWindow.c:90; Obj_BuildListTextRows.c:96 */
    u8 unk_001[3];                  /* 0x001 */
    u32 primaryTexts[OBJ_LIST_WINDOW_ROW_COUNT]; /* 0x004 encoded text (Obj_BuildListTextRows.c:104, :127) */
    u32 secondaryTextsOrValues[OBJ_LIST_WINDOW_ROW_COUNT]; /* 0x204 0 = none; a value when formatSecondaryValues */
                                    /*       (Obj_BuildListTextRows.c:158-169; Obj_CalculateListWindowWidth.c:58-60) */
    s32 unk_404;                    /* 0x404 copied to the base's unk_198 (Obj_BuildListTextRows.c:95) */
    u16 rowItemIds[OBJ_LIST_WINDOW_ROW_COUNT]; /* 0x408 copied to ObjListWindow.rowItemIds (Obj_BuildListTextRows.c:180) */
    s32 textAllocationHeapId;       /* 0x508 Obj_BuildListTextRows.c:120 */
    union {
        u8 flagsByte;               /* 0x50c */
        struct {
            u8 formatSecondaryValues : 1; /* bit 0 Obj_BuildListTextRows.c:160; Obj_CalculateListWindowWidth.c:59 */
            u8 unk_50c_1 : 1;       /* bit 1 copied to the row text parameters (Obj_BuildListTextRows.c:119) */
            u8 unk_50c_2 : 6;       /* bits 2-7 */
        };
    };
    u8 unk_50d[3];                  /* 0x50d */
} ObjListWindowRowData;
SYSTEM_DATA_ASSERT_SIZE(ObjListWindowRowData, OBJ_LIST_WINDOW_ROW_DATA_SIZE);

/* Kind 3: tile text, drawn into a sub-BG's character tiles; at most 2 lines (Obj_InitializeTileTextTransferLayout.c:16). */
typedef struct ObjTileText {
    ObjWindow base;
    u8 encodedByteCount;            /* 0x274 ObjTileTextRuntime.c:112 */
    u8 unk_275[3];                  /* 0x275 */
    u32 glyphPaletteGroups[62];     /* 0x278 ObjTileTextRuntime.c:113 */
    u8 rowTileCount;                /* 0x370 Obj_InitializeTileTextTransferLayout.c:31; Obj_QueueClearedTransferBuffers.c:19 */
    u8 lineCount;                   /* 0x371 Obj_InitializeTileTextTransferLayout.c:16; Obj_QueueClearedTransferBuffers.c:24 */
    u16 messageId;                  /* 0x372 ObjTileTextRuntime.c:51 */
    u32 tilemapTransferOffsets[2];  /* 0x374 per line (Obj_InitializeTileTextTransferLayout.c:34-38; Obj_QueueClearedTransferBuffers.c:21) */
    u16 characterTileIndices[2];    /* 0x37c per line (Obj_FreeSubBgCharacterTiles.c:24-26) */
    u8 *lastLineTileGraphics;       /* 0x380 the last line's tiles in the source graphics (Obj_BuildAndUploadTileTextGraphics.c:228, :242); polled with that line's destination (ObjTileTextRuntime.c:145) */
    s32 fontPaletteEntryIndex;      /* 0x384 ObjTileTextRuntime.c:49 */
    s32 subBgLayer;                 /* 0x388 ObjTileTextRuntime.c:50; Obj_FreeSubBgCharacterTiles.c:26 */
    u32 graphicsByteCount;          /* 0x38c Obj_BuildAndUploadTileTextGraphics.c:44-50 */
    u8 *graphicsBuffer;             /* 0x390 Obj_BuildAndUploadTileTextGraphics.c:47 */
    u8 unk_394[0xc];                /* 0x394 */
} ObjTileText;
SYSTEM_DATA_ASSERT_SIZE(ObjTileText, OBJ_TILE_TEXT_SIZE);

/*
 * Choice-indicator texture and UVs, built once (Obj_GetChoiceIndicatorDrawInfo.c:24-52)
 * and read by Obj_DrawChoiceIndicators.c:54-76 and Obj_DrawListWindow.c:187-209.
 */
typedef struct ObjChoiceIndicatorDrawInfo {
    u32 textureFormat;              /* 0x00 Obj_GetChoiceIndicatorDrawInfo.c:27 */
    u32 textureWidthSizeCode;       /* 0x04 */
    u32 textureHeightSizeCode;      /* 0x08 */
    u32 textureAddress;             /* 0x0c Obj_GetChoiceIndicatorDrawInfo.c:30 */
    u32 paletteAddress;             /* 0x10 Obj_GetChoiceIndicatorDrawInfo.c:23 */
    u32 textureU[2][4];             /* 0x14 fx12, per indicator variant (Obj_GetChoiceIndicatorDrawInfo.c:41-48) */
    u32 textureV[2][4];             /* 0x34 */
} ObjChoiceIndicatorDrawInfo;
SYSTEM_DATA_ASSERT_SIZE(ObjChoiceIndicatorDrawInfo, 0x54);

/* gObjManager.objectList: a 0x64-byte block (Obj_InitializeListStorage.c:10-11). */
typedef struct ObjWindowList {
    ObjWindow *head;                /* 0x00 Obj_FindById.c:6 */
    u16 objectCount;                /* 0x04 Obj_DestroyAll.c:40 */
    u8 unk_06[2];                   /* 0x06 */
    s32 nextObjectId;               /* 0x08 Obj_CreateFramedWindow.c:97, :293 */
    ObjChoiceIndicatorDrawInfo choiceIndicator; /* 0x0c returned by Obj_GetChoiceIndicatorDrawInfo.c:54 */
    u32 choiceIndicatorBuilt : 1;   /* 0x60 Obj_GetChoiceIndicatorDrawInfo.c:24, :52 */
} ObjWindowList;
SYSTEM_DATA_ASSERT_SIZE(ObjWindowList, 0x64);

/* gObjManager */
typedef struct ObjWindowManager {
    u8 boundsCount;                 /* 0x00 Obj_UpdateAllAndCollectBounds.c */
    u8 unk_01[3];                   /* 0x01 */
    ObjWindowList *objectList;      /* 0x04 Obj_InitializeListStorage.c:10 */
    ObjWindow *currentObject;       /* 0x08 Obj_SetCurrentById.c:11 */
} ObjWindowManager;

#endif

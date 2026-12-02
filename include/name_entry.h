#ifndef FFTA2_NAME_ENTRY_H
#define FFTA2_NAME_ENTRY_H

#include "ui_object.h"
#include "ui_list.h"
#include "menu_widget_grid.h"

/*
 * Name entry (overlay 12): the root window behind gNameEntryWindow and its
 * seven child windows. File references are src/ov012/ files unless the path
 * says otherwise.
 *
 * NameEntryWindow (0x204): NameEntry_Start creates it with
 * UiObj_Create(0, 0x204, NameEntry_HandleWindowMessage, args)
 * (NameEntryWindowRuntime.c:250, spelled sizeof(NameEntryWindow) there; the
 * ROM passes 0x204); that is above the 0xc0 pool slot, so it
 * comes from heap 3 (src/main/UiObj_Create.c:16-24), and UiObj_InitRecord
 * zero-fills the 0x204 bytes (src/main/UiObj_InitRecord.c:16). resourceLoader
 * at 0x200 is its last field (NameEntryWindowRuntime.c:77). Message 3
 * creates the children (NameEntryWindowRuntime.c:88-94), each with the
 * root as parent where it takes one; the children add their touch rects to
 * the root's hitRects (NameEntryInputRuntime.c:171, :527,
 * NameEntry_AddLayoutSelectorHitRects.c:24) and send their input messages to
 * its handler (NameEntryInputRuntime.c:102, NameEntryKeyboardRuntime.c:101).
 *
 * Child sizes, all zero-filled by UiObj_InitRecord: the layout 0, mode text
 * and layout 10 windows 0x88 (NameEntry_CreateLayout0Window.c:11,
 * NameEntry_CreateModeTextWindow.c:11, NameEntry_CreateLayout10Window.c:12),
 * the layout selector 0x94 (NameEntry_CreateLayoutSelectorWindow.c:19), the
 * action window 0x98 (NameEntryInputRuntime.c:249), the keyboard 0xb4
 * (NameEntryKeyboardRuntime.c:270) and the text slots 0xbc
 * (NameEntryInputRuntime.c:587); each create spells its size as sizeof of
 * the window type, and the ROM passes these constants.
 *
 * NameEntryWindowHeader (0x84) is the prefix all eight share: a UiObj and
 * the lifecycle word at +0x80. 0x84 is a bound, not a proven size: from
 * +0x84 the root keeps lifecycleState and each child its nameEntryMode.
 *
 * Fields carry the file:line of a reader or writer; unk_ fields have no
 * proven meaning. Flag words are s32 bitfields, as their readers use them.
 */

#define NAME_ENTRY_WINDOW_HEADER_SIZE 0x84
#define NAME_ENTRY_WINDOW_SIZE 0x204
#define NAME_ENTRY_PANEL_WINDOW_SIZE 0x88
#define NAME_ENTRY_LAYOUT_SELECTOR_WINDOW_SIZE 0x94
#define NAME_ENTRY_ACTION_WINDOW_SIZE 0x98
#define NAME_ENTRY_KEYBOARD_WINDOW_SIZE 0xb4
#define NAME_ENTRY_TEXT_SLOTS_WINDOW_SIZE 0xbc
#define NAME_ENTRY_HIT_RECTS_SIZE 0x144       /* HitRectSet, 16 rects of 0x14 + 4 (src/main/TouchHitRectRuntime.c:8-18) */
#define NAME_ENTRY_CHILD_WINDOW_COUNT 7       /* NameEntryWindowRuntime.c:68, :111, :135, :149, :220 */
#define NAME_ENTRY_TEXT_SLOT_COUNT 9          /* both modes (NameEntryInputRuntime.c:513, :517) */
#define NAME_ENTRY_LAYOUT_COUNT 3             /* NameEntryKeyboardRuntime.c:43; NameEntry_SetLayoutSelectorSelection.c:10 */
#define NAME_ENTRY_ACTION_COUNT 2             /* NameEntryInputRuntime.c:44, :59 */

/* NameEntryWindow.lifecycleState */
#define NAME_ENTRY_STATE_LOADING 0            /* NameEntryWindowRuntime.c:71 */
#define NAME_ENTRY_STATE_OPENING 1            /* children created, waiting for ready (NameEntryWindowRuntime.c:85, :99) */
#define NAME_ENTRY_STATE_INPUT 2              /* NameEntryWindowRuntime.c:118; NameEntry_ProcessInput.c:26 */
#define NAME_ENTRY_STATE_COMMIT_MESSAGE 3     /* NameEntryInputRuntime.c:712; NameEntry_PollPendingWindow.c:10 */
#define NAME_ENTRY_STATE_CLOSING 4            /* NameEntry_PollPendingWindow.c:17 */

/* NameEntryWindow.inputFocusGroup and the focus navigation groups (NameEntryInputRuntime.c:799-813) */
#define NAME_ENTRY_FOCUS_KEYBOARD 0
#define NAME_ENTRY_FOCUS_LAYOUT_SELECTOR 1
#define NAME_ENTRY_FOCUS_ACTIONS 2
#define NAME_ENTRY_FOCUS_TEXT_SLOTS 3
#define NAME_ENTRY_FOCUS_NONE 5               /* NameEntryWindowRuntime.c:74, :76, :169 */

struct NameEntryWindow;

/*
 * The +0x80 lifecycle word is a MenuWidgetLifecycleFlags (menu_widget_grid.h),
 * the same bits as the ov007 widgets use; the overlay 12 readers and writers:
 * cleared by the children's message 1 (NameEntry_HandleLayout0WindowMessage.c:20);
 * ready set on message 5 (NameEntry_HandleLayout0WindowMessage.c:29), read
 * NameEntryWindowRuntime.c:106, :112, cleared NameEntry_RequestWindowDestruction.c:19;
 * closeRequested NameEntry_RequestWindowDestruction.c:20, hides the tree on
 * message 8 (NameEntry_HandleLayout0WindowMessage.c:32-34); closing
 * NameEntry_RequestWindowDestruction.c:17, :21, NameEntryWindowRuntime.c:127-130;
 * closed set on message 6 (NameEntry_HandleLayout0WindowMessage.c:38), read
 * NameEntry_PollChildDestruction.c:3, NameEntry_RequestWindowDestruction.c:6;
 * destroyWhenClosed NameEntry_RequestWindowDestruction.c:25,
 * NameEntry_HandleLayout0WindowMessage.c:39. Nothing here writes a kind byte
 * at +0x7c, so the header is not a MenuWidgetObject.
 */
typedef struct NameEntryWindowHeader {
    UiObj object;                   /* 0x00 ui_object.h */
    u8 unk_7c[4];                   /* 0x7c */
    union {
        u32 lifecycleWord;          /* 0x80 NameEntry_HandleLayout0WindowMessage.c:20 */
        MenuWidgetLifecycleFlags lifecycle;
    };
} NameEntryWindowHeader;
SYSTEM_DATA_ASSERT_SIZE(NameEntryWindowHeader, NAME_ENTRY_WINDOW_HEADER_SIZE);

/* The layout 0, mode text and layout 10 windows: a layout and the mode, nothing else. */
typedef struct NameEntryPanelWindow {
    NameEntryWindowHeader header;   /* 0x00 */
    u8 nameEntryMode;               /* 0x84 msg[1] (NameEntry_HandleLayout0WindowMessage.c:17, NameEntry_HandleLayout10WindowMessage.c:31); */
                                    /*      NameEntry_HandleModeTextWindowMessage.c:23, :26, :30 */
    u8 unk_85[3];                   /* 0x85 */
} NameEntryPanelWindow;
SYSTEM_DATA_ASSERT_SIZE(NameEntryPanelWindow, NAME_ENTRY_PANEL_WINDOW_SIZE);

/* NameEntry_CreateLayoutSelectorWindow's record (NameEntry_CreateLayoutSelectorWindow.c:9-18), read by message 1. */
typedef struct NameEntryLayoutSelectorInitArgs {
    u8 nameEntryMode;               /* 0x00 NameEntry_CreateLayoutSelectorWindow.c:13; NameEntry_HandleLayoutSelectorMessage.c:36 */
    u8 selectedLayoutIndex;         /* 0x01 NameEntry_CreateLayoutSelectorWindow.c:14; NameEntry_HandleLayoutSelectorMessage.c:43 */
    u8 unk_02[2];                   /* 0x02 */
    s32 initialFocusIndex;          /* 0x04 NameEntry_CreateLayoutSelectorWindow.c:15; NameEntry_HandleLayoutSelectorMessage.c:44 */
    void *layoutResource;           /* 0x08 NameEntry_CreateLayoutSelectorWindow.c:16; NameEntry_HandleLayoutSelectorMessage.c:40 */
    struct NameEntryWindow *parentWindow; /* 0x0c NameEntry_CreateLayoutSelectorWindow.c:17; NameEntry_HandleLayoutSelectorMessage.c:39 */
} NameEntryLayoutSelectorInitArgs;
SYSTEM_DATA_ASSERT_SIZE(NameEntryLayoutSelectorInitArgs, 0x10);

typedef struct NameEntryLayoutSelectorWindow {
    NameEntryWindowHeader header;   /* 0x00 */
    u8 nameEntryMode;               /* 0x84 NameEntry_HandleLayoutSelectorMessage.c:36 */
    u8 selectedLayoutIndex;         /* 0x85 4 at init (NameEntry_HandleLayoutSelectorMessage.c:37); NameEntry_SetLayoutSelectorSelection.c:11-12; */
                                    /*      NameEntry_UpdateLayoutSelectorVisuals.c:19, NameEntry_ProcessLayoutSelectorPadInput.c:29, :35 */
    u8 unk_86[2];                   /* 0x86 */
    s32 focusedLayoutIndex;         /* 0x88 -1 = not focused (NameEntry_HandleLayoutSelectorMessage.c:38); */
                                    /*      NameEntry_SetLayoutSelectorFocus.c:8; NameEntry_ProcessLayoutSelectorPadInput.c:17 */
    union {
        u32 inputFlagsWord;         /* 0x8c cleared NameEntry_HandleLayoutSelectorMessage.c:35 */
        struct {
            s32 inputBlocked : 1;   /* bit 0 NameEntry_HandleLayoutSelectorMessage.c:45; NameEntryInputRuntime.c:598; */
                                    /*       NameEntry_ProcessLayoutSelectorPadInput.c:16 */
            s32 unk_8c_1 : 31;      /* bits 1-31 */
        };
    };
    struct NameEntryWindow *parentWindow; /* 0x90 NameEntry_HandleLayoutSelectorMessage.c:39; NameEntry_AddLayoutSelectorHitRects.c:14, */
                                    /*      NameEntry_ProcessLayoutSelectorPadInput.c:22, NameEntry_SetLayoutSelectorSelection.c:19 */
} NameEntryLayoutSelectorWindow;
SYSTEM_DATA_ASSERT_SIZE(NameEntryLayoutSelectorWindow, NAME_ENTRY_LAYOUT_SELECTOR_WINDOW_SIZE);

/* NameEntry_CreateActionWindow's record (NameEntryInputRuntime.c:239-248), read by message 1. */
typedef struct NameEntryActionInitArgs {
    u8 nameEntryMode;               /* 0x00 NameEntryInputRuntime.c:243, :203 */
    u8 visualVariant;               /* 0x01 NameEntryInputRuntime.c:244, :210 */
    u8 unk_02[2];                   /* 0x02 */
    s32 focusedActionIndex;         /* 0x04 NameEntryInputRuntime.c:245, :211 */
    void *layoutResource;           /* 0x08 NameEntryInputRuntime.c:246, :207 */
    struct NameEntryWindow *parentWindow; /* 0x0c NameEntryInputRuntime.c:247, :205 */
} NameEntryActionInitArgs;
SYSTEM_DATA_ASSERT_SIZE(NameEntryActionInitArgs, 0x10);

/* The two action buttons: index 0 deletes, index 1 commits (NameEntryInputRuntime.c:98-108, :759-763). */
typedef struct NameEntryActionWindow {
    NameEntryWindowHeader header;   /* 0x00 */
    u8 nameEntryMode;               /* 0x84 NameEntryInputRuntime.c:203 */
    u8 visualVariant;               /* 0x85 3 at init (NameEntryInputRuntime.c:204); NameEntryInputRuntime.c:52-53, :33-36 */
    u8 unk_86[2];                   /* 0x86 */
    s32 focusedActionIndex;         /* 0x88 -1 = not focused; NameEntryInputRuntime.c:60, :39, :96 */
    u32 alternateVisualMask;        /* 0x8c bit per action (NameEntryInputRuntime.c:76-78, :38, :206; 0 at init) */
    union {
        u32 inputFlagsWord;         /* 0x90 cleared NameEntryInputRuntime.c:202 */
        struct {
            s32 inputBlocked : 1;   /* bit 0 NameEntryInputRuntime.c:68; NameEntryInputRuntime.c:39, :95 */
            s32 unk_90_1 : 31;      /* bits 1-31 */
        };
    };
    struct NameEntryWindow *parentWindow; /* 0x94 NameEntryInputRuntime.c:205; NameEntryInputRuntime.c:102, :161 */
} NameEntryActionWindow;
SYSTEM_DATA_ASSERT_SIZE(NameEntryActionWindow, NAME_ENTRY_ACTION_WINDOW_SIZE);

/* NameEntry_CreateKeyboardWindow's record (NameEntryKeyboardRuntime.c:258-269), read by message 1. */
typedef struct NameEntryKeyboardInitArgs {
    u8 nameEntryMode;               /* 0x00 NameEntryKeyboardRuntime.c:262, :177 */
    u8 gridLayout;                  /* 0x01 NameEntryKeyboardRuntime.c:263, :197 */
    u8 gridVariant;                 /* 0x02 NameEntryKeyboardRuntime.c:264, :198 */
    u8 unk_03;                      /* 0x03 */
    s32 focusRow;                   /* 0x04 NameEntryKeyboardRuntime.c:265, :199 */
    s32 focusColumn;                /* 0x08 NameEntryKeyboardRuntime.c:266, :199 */
    void *layoutResource;           /* 0x0c NameEntryKeyboardRuntime.c:267, :184 */
    struct NameEntryWindow *parentWindow; /* 0x10 NameEntryKeyboardRuntime.c:268, :182 */
} NameEntryKeyboardInitArgs;
SYSTEM_DATA_ASSERT_SIZE(NameEntryKeyboardInitArgs, 0x14);

typedef struct NameEntryKeyboardWindow {
    NameEntryWindowHeader header;   /* 0x00 */
    u8 nameEntryMode;               /* 0x84 NameEntryKeyboardRuntime.c:177 */
    u8 gridLayout;                  /* 0x85 4 at init (NameEntryKeyboardRuntime.c:178); NameEntryKeyboardRuntime.c:44-45, :31, :285 */
    u8 gridVariant;                 /* 0x86 NameEntryKeyboardRuntime.c:179, :56-57, :31, :285 */
    u8 visibleRowCount;             /* 0x87 the list's (NameEntryKeyboardRuntime.c:194); NameEntryKeyboardRuntime.c:71, :275, :282 */
    u8 visibleColumnCount;          /* 0x88 NameEntryKeyboardRuntime.c:195; NameEntryKeyboardRuntime.c:73, :76, :276, :284 */
    u8 unk_89;                      /* 0x89 */
    union {
        s16 keyboardCellCount;      /* 0x8a the list's itemCount (NameEntryKeyboardRuntime.c:196) */
        u16 keyboardCellCountBits;  /*      read unsigned NameEntryKeyboardRuntime.c:34 */
    };
    s32 focusedRow;                 /* 0x8c -1 = not focused (NameEntryKeyboardRuntime.c:180); NameEntryKeyboardRuntime.c:65, :74, :111 */
    s32 focusedColumn;              /* 0x90 NameEntryKeyboardRuntime.c:181; NameEntryKeyboardRuntime.c:66, :75, :96 */
    s32 focusedCellIndex;           /* 0x94 row * visibleColumnCount + column (NameEntryKeyboardRuntime.c:76); */
                                    /*      NameEntryKeyboardRuntime.c:67, :23, :95 */
    union {
        u32 inputFlagsWord;         /* 0x98 cleared NameEntryKeyboardRuntime.c:176; NameEntry_ProcessInput.c:67-70 */
        struct {
            s32 inputBlocked : 1;   /* bit 0 NameEntryKeyboardRuntime.c:200; NameEntryInputRuntime.c:595; */
                                    /*       NameEntryKeyboardRuntime.c:23, :94 */
            s32 cellMessageRefreshPending : 1; /* bit 1 NameEntryKeyboardRuntime.c:46, :58, :32-34 (cleared after the last cell) */
            s32 suppressNextNavigationSound : 1; /* bit 2 set before a touch's control events (NameEntry_ProcessInput.c:67-72); */
                                    /*       NameEntryKeyboardRuntime.c:223-224 */
            s32 unk_98_3 : 29;      /* bits 3-31 */
        };
    };
    UiList *keyboardList;           /* 0x9c the layout's child list (NameEntryKeyboardRuntime.c:186); NameEntryKeyboardRuntime.c:77, :126; */
                                    /*      cell size NameEntry_ProcessInput.c:64-65 */
    struct NameEntryWindow *parentWindow; /* 0xa0 NameEntryKeyboardRuntime.c:182; NameEntryKeyboardRuntime.c:101, :228, :238 */
    s32 listOriginX;                /* 0xa4 window x + list x (NameEntryKeyboardRuntime.c:190); NameEntry_ProcessInput.c:58 */
    s32 listOriginY;                /* 0xa8 NameEntryKeyboardRuntime.c:191; NameEntry_ProcessInput.c:60, :64 */
    s32 listEndX;                   /* 0xac origin + list width (NameEntryKeyboardRuntime.c:192); NameEntry_ProcessInput.c:59 */
    s32 listEndY;                   /* 0xb0 NameEntryKeyboardRuntime.c:193; NameEntry_ProcessInput.c:60 */
} NameEntryKeyboardWindow;
SYSTEM_DATA_ASSERT_SIZE(NameEntryKeyboardWindow, NAME_ENTRY_KEYBOARD_WINDOW_SIZE);

/* NameEntry_CreateTextSlotsWindow's record (NameEntryInputRuntime.c:579-586), read by message 1. */
typedef struct NameEntryTextSlotsInitArgs {
    u8 nameEntryMode;               /* 0x00 NameEntryInputRuntime.c:583, :506 */
    u8 unk_01[3];                   /* 0x01 */
    void *layoutResource;           /* 0x04 NameEntryInputRuntime.c:584, :522 */
    struct NameEntryWindow *parentWindow; /* 0x08 NameEntryInputRuntime.c:585, :507 */
} NameEntryTextSlotsInitArgs;
SYSTEM_DATA_ASSERT_SIZE(NameEntryTextSlotsInitArgs, 0xc);

/*
 * The entered text: one slot per character, drawn by a child list
 * (NameEntryInputRuntime.c:524-527). Each slot is a two-byte text, a
 * character and its terminator (NameEntryInputRuntime.c:540-545), copied
 * with Text_Copy (NameEntryInputRuntime.c:293, :330, :534) and tested by
 * its first byte (NameEntryInputRuntime.c:360).
 */
typedef struct NameEntryTextSlotsWindow {
    NameEntryWindowHeader header;   /* 0x00; lifecycle word cleared NameEntryInputRuntime.c:529 */
    u8 nameEntryMode;               /* 0x84 NameEntryInputRuntime.c:506; NameEntryInputRuntime.c:379, :511 */
    u8 textSlotCount;               /* 0x85 0 at init and during the blank fill (NameEntryInputRuntime.c:508), */
                                    /*      then listSlotCount before the saved text is written back */
                                    /*      (NameEntryInputRuntime.c:538); NameEntry_GetTextSlotCount */
                                    /*      (NameEntryInputRuntime.c:343, :265, :363, :378) */
    u8 listSlotCount;               /* 0x86 NAME_ENTRY_TEXT_SLOT_COUNT (NameEntryInputRuntime.c:513, :517); the list's items */
                                    /*      (NameEntryInputRuntime.c:525); */
                                    /*      NameEntryInputRuntime.c:282, :294, :321 */
    u8 textCursorIndex;             /* 0x87 NameEntryInputRuntime.c:509, :284, :294, :324, :348 (NameEntry_GetTextCursorIndex) */
    s32 focusedSlotIndex;           /* 0x88 -1 = not focused; NameEntryInputRuntime.c:283, :295, :428, :462 */
    union {
        u32 inputFlagsWord;         /* 0x8c cleared NameEntryInputRuntime.c:510; bit 1 set NameEntryInputRuntime.c:296, :336 */
        struct {
            s32 inputBlocked : 1;   /* bit 0 NameEntryInputRuntime.c:551, :604; NameEntryInputRuntime.c:260, :423 */
            s32 slotTextRefreshPending : 1; /* bit 1 NameEntryInputRuntime.c:270-272 */
            s32 unk_8c_2 : 30;      /* bits 2-31 */
        };
    };
    u16 textSlots[NAME_ENTRY_TEXT_SLOT_COUNT]; /* 0x90 NameEntryInputRuntime.c:534, :293, :326-335, :360, :407 */
    u8 unk_a2[0xe];                 /* 0xa2 */
    u8 blankSlotText[2];            /* 0xb0 {1, 0} (NameEntryInputRuntime.c:530-531); NameEntryInputRuntime.c:326, :335, :534 */
    u8 unk_b2[2];                   /* 0xb2 */
    UiList *textSlotList;           /* 0xb4 the layout's child list (NameEntryInputRuntime.c:524); NameEntryInputRuntime.c:525-527, :297 */
    struct NameEntryWindow *parentWindow; /* 0xb8 NameEntryInputRuntime.c:507; NameEntryInputRuntime.c:433, :465, :527 */
} NameEntryTextSlotsWindow;
SYSTEM_DATA_ASSERT_SIZE(NameEntryTextSlotsWindow, NAME_ENTRY_TEXT_SLOTS_WINDOW_SIZE);

typedef struct NameEntryWindow {
    NameEntryWindowHeader header;   /* 0x00; lifecycle.ready, closeRequested, closeComplete and destroyAfterClose */
                                    /*      (NameEntryWindowRuntime.c:112, :120, :210, :225) */
    u8 lifecycleState;              /* 0x84 NAME_ENTRY_STATE_*; NameEntryWindowRuntime.c:71, :85, :118 */
    u8 nameEntryMode;               /* 0x85 message 1 (NameEntryWindowRuntime.c:61); NameEntryInputRuntime.c:687 */
    u8 keyboardLayout;              /* 0x86 NameEntryWindowRuntime.c:72; NameEntryInputRuntime.c:639, :650-652, :766-769 */
    u8 keyboardVariant;             /* 0x87 NameEntryWindowRuntime.c:73; NameEntryInputRuntime.c:614, :625, :652 */
    u8 inputFocusGroup;             /* 0x88 NAME_ENTRY_FOCUS_*; NameEntryWindowRuntime.c:74; NameEntryInputRuntime.c:818; */
                                    /*      NameEntry_ProcessInput.c:88 */
    u8 unk_89;                      /* 0x89 */
    s16 pendingMessageResult;       /* 0x8a 0 when the commit message opens (NameEntryInputRuntime.c:710); messages 16 and 17 */
                                    /*      (NameEntryWindowRuntime.c:160, :163); 0 closes (NameEntry_PollPendingWindow.c:15) */
    union {
        u32 actionAvailabilityWord; /* 0x8c NameEntryWindowRuntime.c:75 */
        struct {
            s32 hasTextSlots : 1;   /* bit 0 the text slots' textSlotCount != 0 (NameEntryInputRuntime.c:719); */
                                    /*       delete needs it (NameEntryInputRuntime.c:730) */
            s32 hasNonBlankSlot : 1; /* bit 1 NameEntryInputRuntime.c:721; commit needs it (NameEntryInputRuntime.c:743) */
            s32 unk_8c_2 : 30;      /* bits 2-31 */
        };
    };
    u8 rememberedFocusGroup;        /* 0x90 focus to return to (NameEntryWindowRuntime.c:76, :169, :186); */
                                    /*      NameEntryInputRuntime.c:844-846, :907 */
    u8 unk_91[3];                   /* 0x91 */
    union {
        s32 rememberedFocus;        /* 0x94 an action focus kept whole (NameEntryInputRuntime.c:910, :963) */
        struct {
            u16 rememberedKeyboardRow;    /* 0x94 NameEntryInputRuntime.c:905, :934; NameEntryInputRuntime.c:845 */
            u16 rememberedKeyboardColumn; /* 0x96 NameEntryInputRuntime.c:906, :935; NameEntryInputRuntime.c:864 */
        };
    };
    u8 hitRects[NAME_ENTRY_HIT_RECTS_SIZE]; /* 0x98 HitRects_Init, _Register, _Unregister (NameEntryWindowRuntime.c:87, :114, :121); */
                                    /*      ids read NameEntry_ProcessInput.c:30-47 */
    union {
        NameEntryWindowHeader *childWindows[NAME_ENTRY_CHILD_WINDOW_COUNT]; /* 0x1dc NameEntryWindowRuntime.c:88-94, :104, :127, :144, :215 */
        struct {
            NameEntryPanelWindow *layout0Window;          /* 0x1dc NameEntryWindowRuntime.c:88 */
            NameEntryPanelWindow *modeTextWindow;         /* 0x1e0 NameEntryWindowRuntime.c:89 */
            NameEntryKeyboardWindow *keyboard;            /* 0x1e4 NameEntryWindowRuntime.c:90; NameEntryInputRuntime.c:594, :814 */
            NameEntryPanelWindow *layout10Window;         /* 0x1e8 NameEntryWindowRuntime.c:91 */
            NameEntryLayoutSelectorWindow *layoutSelector; /* 0x1ec NameEntryWindowRuntime.c:92; NameEntryInputRuntime.c:597, :815 */
            NameEntryActionWindow *actions;               /* 0x1f0 NameEntryWindowRuntime.c:93; NameEntryInputRuntime.c:600, :816 */
            NameEntryTextSlotsWindow *textSlots;          /* 0x1f4 NameEntryWindowRuntime.c:94; NameEntryInputRuntime.c:603, :817 */
        };
    };
    void *pendingMessageRequest;    /* 0x1f8 UiWindow_CreateMessageRequest (NameEntryInputRuntime.c:708); NameEntryWindowRuntime.c:69; */
                                    /*      destroyed NameEntry_PollPendingWindow.c:13-14 */
    s32 childClosurePending;        /* 0x1fc NameEntryWindowRuntime.c:70, :137-138, :150 */
    void *resourceLoader;           /* 0x200 ResourceLoad_Start (NameEntryWindowRuntime.c:77); NameEntryWindowRuntime.c:86, :221-223 */
} NameEntryWindow;
SYSTEM_DATA_ASSERT_SIZE(NameEntryWindow, NAME_ENTRY_WINDOW_SIZE);

#endif

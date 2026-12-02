#ifndef FFTA2_CHARA_MAKE_H
#define FFTA2_CHARA_MAKE_H

#include "ui_object.h"
#include "ui_list.h"

/*
 * Character creation (overlay 12): the state record behind gCharaMakeState
 * and the four window kinds it creates. File references are src/ov012/ files
 * unless the path says otherwise.
 *
 * CharaMakeState (0x38): CharaMake_GetOrCreateState allocates it with
 * Mem_AllocFromHeap(5, 0x38, 2, 1) and zero-fills 0x38 bytes
 * (CharaMakeRuntime.c:20-21, spelled sizeof(CharaMakeState) there; the ROM
 * passes 0x38); choiceConfirmed at 0x34 is the last field
 * (CharaMakeRuntime.c:34). CharaMake_ReleaseState frees it
 * (CharaMakeRuntime.c:43-51).
 *
 * The windows: CharaMake_CreateWindows creates them with UiObj_Create
 * (CharaMakeRuntime.c:72-89), each init message carrying the resource
 * handle and a CharaMakeWindowConfig (UiObj_InitRecord copies argument0 and
 * argument1 into message 1, src/main/UiObj_InitRecord.c:14, :43-45). Image
 * windows (layouts 1, 3 and 6) and the choice step window (layout 2) ask for
 * 0x88 bytes, the choice list window (layout 4) for 0x1c8 (spelled
 * sizeof(CharaMakeImageWindow), sizeof(CharaMakeChoiceStepWindow) and
 * sizeof(CharaMakeChoiceListWindow) there; the ROM passes 0x88 and 0x1c8).
 * 0x88 fits a pool slot and 0x1c8 comes from heap 3
 * (src/main/UiObj_Create.c:16-24); either way UiObj_InitRecord zero-fills
 * the size (src/main/UiObj_InitRecord.c:16).
 *
 * Fields carry the file:line of a reader or writer; unk_ fields have no
 * proven meaning. Where the code reads a field both signed and unsigned,
 * both spellings are given.
 */

#define CHARA_MAKE_STATE_SIZE 0x38
#define CHARA_MAKE_WINDOW_CONFIG_SIZE 0x18
#define CHARA_MAKE_WINDOW_INIT_MESSAGE_SIZE 0xc
#define CHARA_MAKE_IMAGE_WINDOW_SIZE 0x88
#define CHARA_MAKE_CHOICE_STEP_WINDOW_SIZE 0x88
#define CHARA_MAKE_CHOICE_LIST_WINDOW_SIZE 0x1c8
#define CHARA_MAKE_HIT_RECTS_SIZE 0x144        /* HitRectSet, 16 rects of 0x14 + 4 (src/main/TouchHitRectRuntime.c:8-18) */
#define CHARA_MAKE_WINDOW_COUNT 5              /* CharaMakeState.windows (CharaMakeRuntime.c:105, :117, :133) */
#define CHARA_MAKE_CHOICE_STEP_COUNT 3         /* CharaMakeState.choiceStepCount (CharaMakeRuntime.c:29) */
#define CHARA_MAKE_MESSAGE_ID_COUNT 3          /* CharaMakeState.messageIds (CharaMakeRuntime.c:217-219) */
#define CHARA_MAKE_NO_MESSAGE 0xffff           /* ends CharaMakeState.messageIds (CharaMakeRuntime.c:158, :219) */

/* CharaMakeState.windows slots */
#define CHARA_MAKE_WINDOW_FIRST_IMAGE 0        /* layout 1 (CharaMakeRuntime.c:69-72) */
#define CHARA_MAKE_WINDOW_CHOICE_STEP 1        /* layout 2 (CharaMakeRuntime.c:73-75) */
#define CHARA_MAKE_WINDOW_SECOND_IMAGE 2       /* layout 3 (CharaMakeRuntime.c:76-79) */
#define CHARA_MAKE_WINDOW_CHOICE_LIST 3        /* layout 4 (CharaMakeRuntime.c:80-85) */
#define CHARA_MAKE_WINDOW_MESSAGE 4            /* the layout 6 window, moved here from pendingMessageWindow (CharaMakeRuntime.c:212) */

struct CharaMakeState;

/*
 * The record CharaMake_CreateWindows fills on the stack for every window: it
 * zero-fills 0x18 bytes (CharaMakeRuntime.c:64, spelled
 * sizeof(CharaMakeWindowConfig) there; the ROM passes 0x18); state at 0x14 is the last
 * field (CharaMakeRuntime.c:68).
 */
typedef struct CharaMakeWindowConfig {
    s32 layoutSelector;             /* 0x00 layout built by each window's message 1 (CharaMakeRuntime.c:69; */
                                    /*      CharaMake_HandleSharedImageWindowMessage.c:23) */
    s32 imageElementId;             /* 0x04 CharaMakeImageWindow.imageElementId (CharaMakeRuntime.c:70; */
                                    /*      CharaMake_HandleSharedImageWindowMessage.c:21) */
    s32 unk_08;                     /* 0x08 -1 or 0xc (CharaMakeRuntime.c:71, :88); CharaMakeImageWindow.unk_84 */
                                    /*      (CharaMake_HandleSharedImageWindowMessage.c:22) */
    s32 listElementId;              /* 0x0c child list element of the choice list window (CharaMakeRuntime.c:81; */
                                    /*      CharaMake_HandleChoiceListWindowMessage.c:30) */
    UiListDrawCallback itemDrawCallback; /* 0x10 CharaMake_UpdateChoiceRowImages (CharaMakeRuntime.c:82); */
                                    /*      CharaMake_HandleChoiceListWindowMessage.c:32 */
    struct CharaMakeState *state;   /* 0x14 CharaMakeRuntime.c:68; stored by every window (CharaMake_HandleSharedImageWindowMessage.c:20, */
                                    /*      CharaMake_HandleChoiceListWindowMessage.c:27) */
} CharaMakeWindowConfig;
SYSTEM_DATA_ASSERT_SIZE(CharaMakeWindowConfig, CHARA_MAKE_WINDOW_CONFIG_SIZE);

/* UiObj_Create's init message for the windows (CharaMakeRuntime.c:62, :65-67): handlers read msg[1] and msg[2]. */
typedef struct CharaMakeWindowInitMessage {
    s32 messageId;                  /* 0x00 0 (CharaMakeRuntime.c:65); UiObj_InitRecord sends its own id (src/main/UiObj_InitRecord.c:14, :43-45) */
    u32 resourceHandle;             /* 0x04 CharaMakeState.resourceHandle (CharaMakeRuntime.c:66) */
    CharaMakeWindowConfig *config;  /* 0x08 CharaMakeRuntime.c:67 */
} CharaMakeWindowInitMessage;
SYSTEM_DATA_ASSERT_SIZE(CharaMakeWindowInitMessage, CHARA_MAKE_WINDOW_INIT_MESSAGE_SIZE);

typedef struct CharaMakeState {
    u32 resourceHandle;             /* 0x00 UiDsl_SubmitLoadDescriptor (CharaMakeRuntime.c:28); freed CharaMakeRuntime.c:46-48; */
                                    /*      window init messages (CharaMakeRuntime.c:66) */
    UiObj *windows[CHARA_MAKE_WINDOW_COUNT]; /* 0x04 CHARA_MAKE_WINDOW_*; CharaMakeRuntime.c:72-85; destroyed and polled */
                                    /*      CharaMakeRuntime.c:102, :114, :127-129 */
    UiObj *pendingMessageWindow;    /* 0x18 the layout 6 image window (CharaMakeRuntime.c:89), moved to */
                                    /*      windows[CHARA_MAKE_WINDOW_MESSAGE] (CharaMakeRuntime.c:212-213) */
    u16 messageIds[CHARA_MAKE_MESSAGE_ID_COUNT]; /* 0x1c CharaMakeRuntime.c:217-219; shown by messageIndex (CharaMakeRuntime.c:158-159) */
    u8 selectedChoices[CHARA_MAKE_CHOICE_STEP_COUNT]; /* 0x22 by choiceStep (CharaMake_HandleChoiceListWindowMessage.c:70); */
                                    /*      result key 100 * [0] + 10 * [1] + [2] (CharaMakeRuntime.c:220-222); */
                                    /*      [2] picks the message ids (CharaMakeRuntime.c:215-216) */
    u8 choiceStepCount;             /* 0x25 3 (CharaMakeRuntime.c:29); CharaMakeRuntime.c:317 */
    u8 choiceStep;                  /* 0x26 0, then advanced (CharaMakeRuntime.c:30, :312); CharaMake_HandleChoiceStepWindowMessage.c:32-54 */
    u8 messageIndex;                /* 0x27 0, then advanced (CharaMakeRuntime.c:32, :348); CharaMakeRuntime.c:158, :352 */
    union {
        s8 choiceOpacity;           /* 0x28 0..0x1f fade of the choice step (CharaMakeRuntime.c:271, :291-293, :309-314); */
                                    /*      CharaMake_UpdateChoiceRowImages.c:24 */
        u8 choiceOpacityBits;       /*      read unsigned CharaMake_HandleChoiceStepWindowMessage.c:34, :42, :50; written CharaMakeRuntime.c:31 */
    };
    u8 unk_29;                      /* 0x29 */
    s16 stepFrameCount;             /* 0x2a frames in the current step (CharaMakeRuntime.c:299, :303-304, :337, :341-342) */
    s8 imageOpacity;                /* 0x2c 0..0x1f fade of the image windows (CharaMakeRuntime.c:272, :276-281, :320-328); */
                                    /*      CharaMake_HandleSharedImageWindowMessage.c:32-34 */
    u8 unk_2d[3];                   /* 0x2d */
    s32 choiceInputEnabled;         /* 0x30 1 when a choice is asked (CharaMakeRuntime.c:294), 0 once made */
                                    /*      (CharaMake_HandleChoiceListWindowMessage.c:72; CharaMakeRuntime.c:298); */
                                    /*      the list's hitTestEnabled follows it (CharaMake_HandleChoiceListWindowMessage.c:58-61); */
                                    /*      cursor image CharaMake_UpdateChoiceRowImages.c:20 */
    s32 choiceConfirmed;            /* 0x34 1 on the list's confirm event (CharaMake_HandleChoiceListWindowMessage.c:73), */
                                    /*      0 for the next step (CharaMakeRuntime.c:313); CharaMake_UpdateChoiceRowImages.c:22-23 */
} CharaMakeState;
SYSTEM_DATA_ASSERT_SIZE(CharaMakeState, CHARA_MAKE_STATE_SIZE);

/* CharaMake_HandleSharedImageWindowMessage's window (layouts 1, 3 and 6). */
typedef struct CharaMakeImageWindow {
    UiObj object;                   /* 0x00 ui_object.h */
    CharaMakeState *state;          /* 0x7c CharaMake_HandleSharedImageWindowMessage.c:20; imageOpacity read CharaMake_HandleSharedImageWindowMessage.c:32-34 */
    s32 imageElementId;             /* 0x80 CharaMake_HandleSharedImageWindowMessage.c:21, :25, :31 */
    s32 unk_84;                     /* 0x84 CharaMakeWindowConfig.unk_08 (CharaMake_HandleSharedImageWindowMessage.c:22) */
} CharaMakeImageWindow;
SYSTEM_DATA_ASSERT_SIZE(CharaMakeImageWindow, CHARA_MAKE_IMAGE_WINDOW_SIZE);

/* CharaMake_HandleChoiceStepWindowMessage's window (layout 2). */
typedef struct CharaMakeChoiceStepWindow {
    UiObj object;                   /* 0x00 ui_object.h */
    CharaMakeState *state;          /* 0x7c CharaMake_HandleChoiceStepWindowMessage.c:21; choiceStep and */
                                    /*      choiceOpacity read CharaMake_HandleChoiceStepWindowMessage.c:32-54 */
    u8 unk_80[CHARA_MAKE_CHOICE_STEP_WINDOW_SIZE - 0x80]; /* 0x80 allocated (CharaMakeRuntime.c:75), not reached */
} CharaMakeChoiceStepWindow;
SYSTEM_DATA_ASSERT_SIZE(CharaMakeChoiceStepWindow, CHARA_MAKE_CHOICE_STEP_WINDOW_SIZE);

/*
 * CharaMake_HandleChoiceListWindowMessage's window (layout 4). It builds the
 * layout as the parent object (CharaMake_HandleChoiceListWindowMessage.c:29),
 * so the child list's draw callback context is this window
 * (src/main/UiElementRuntime.c:227, :306, :149; CharaMake_UpdateChoiceRowImages.c:8).
 */
typedef struct CharaMakeChoiceListWindow {
    UiObj object;                   /* 0x00 ui_object.h */
    UiList *list;                   /* 0x7c the layout's child list (CharaMake_HandleChoiceListWindowMessage.c:30-31); */
                                    /*      CharaMake_UpdateChoiceRowImages.c:8, CharaMakeRuntime.c:177 */
    CharaMakeState *state;          /* 0x80 CharaMake_HandleChoiceListWindowMessage.c:27, :60, :69-73; */
                                    /*      CharaMake_UpdateChoiceRowImages.c:20-24 */
    u8 hitRects[CHARA_MAKE_HIT_RECTS_SIZE]; /* 0x84 UiList_InitHitRects (CharaMake_HandleChoiceListWindowMessage.c:37); */
                                    /*      HitRects_Register, HitRects_Unregister CharaMake_HandleChoiceListWindowMessage.c:49, :52 */
} CharaMakeChoiceListWindow;
SYSTEM_DATA_ASSERT_SIZE(CharaMakeChoiceListWindow, CHARA_MAKE_CHOICE_LIST_WINDOW_SIZE);

#endif

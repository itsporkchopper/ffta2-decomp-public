#ifndef FFTA2_EVENT_MESSAGE_TASK_H
#define FFTA2_EVENT_MESSAGE_TASK_H

#include "task.h"
#include "ui_texture_cache.h"

/* The two unit-message groups share one task slot. */
typedef struct {
    u32 segmentedTextPanelExitRequested;
    TaskRecord *inputFadeOutTask;
    TaskRecord *segmentedPanelTask;
    TaskRecord *unitMessageTask;
    UiTextureCacheEntry *choiceFaceTexture;
    u32 resourceCleanupSuppressed;
} EventMessageTaskState;
SYSTEM_DATA_ASSERT_SIZE(EventMessageTaskState, 0x18);

typedef struct {
    u8 unk_00[8];
    u32 unit;
    u8 groupLoadedByTask;
    u8 state;
    u8 unk_0e[2];
    u32 messageGroupNumber;
    u16 messageId;
    u8 facingCode;
    u8 showsFace;
} EventMessageUnitTaskContext;
SYSTEM_DATA_ASSERT_SIZE(EventMessageUnitTaskContext, 0x18);

typedef struct {
    u8 unk_00[0xd];
    u8 state;
    u8 unk_0e[2];
    u32 layoutResource;
    u8 effectSelector;
    u8 unk_15;
    s16 elapsedTicks;
    u8 unk_18[4];
} EventMessageSegmentedPanelContext;
SYSTEM_DATA_ASSERT_SIZE(EventMessageSegmentedPanelContext, 0x1c);

typedef struct {
    u8 unk_00[0xd];
    u8 state;
    u8 unk_0e[2];
    s32 fadeLevel;
} EventScriptInputFadeOutTaskContext;
SYSTEM_DATA_ASSERT_SIZE(EventScriptInputFadeOutTaskContext, 0x14);

extern EventMessageTaskState gEventMessageTaskState;

void EventMessage_StartSegmentedTextPanelTask(u8 effectSelector);
UiTextureCacheEntry *EventScript_GetChoiceFaceTexture(void);

#endif

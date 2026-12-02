#ifndef FFTA2_EVENT_SCRIPT_TASK_H
#define FFTA2_EVENT_SCRIPT_TASK_H

#include "types.h"
#include "assert_size.h"
#include "line_stepper.h"
#include "task.h"

/*
 * The context record of a task the event script starts with
 * EventScript_CreateTask(contextSize, entryPoint, taskId, parentContext).
 * EventScript_CreateTask allocates contextSize bytes and clears them
 * (EventScript_CreateTask.c:17-18), stores the record at task + 0x08 (:19),
 * the task at +0x04 (:20) and the parent context at +0x00 (:21), and
 * returns the task. EventScript_FinalizeTaskContext frees the record and
 * clears task + 0x08 (EventScript_FinalizeTaskContext.c:9-13).
 *
 * Every kind shares the 0x10-byte prefix below; the rest of the record is a
 * payload of its kind. Each payload's size is the contextSize its creator
 * passes, less the prefix, and is asserted. sizeof(EventScriptTaskContext)
 * is 0x60, the size of the largest kinds; shorter kinds allocate less, so
 * it is not asserted. Fields are
 * named from the creators and their updaters (the seven
 * EventScript_Update*Task.c files of these kinds use this type). Script
 * threads use EventScriptContext (include/event_script_context.h:11-30).
 * Choice windows, unit messages, segmented text panels and input fade-out
 * tasks are declared separately. File references are src/main/ files.
 *
 * The 0x16-byte steppers are LineStepper records (LineStepper_Init.c:3-8,
 * 11 s16); the first s16 is the current value the updaters apply.
 */

#define EVENT_SCRIPT_TASK_CONTEXT_PREFIX_SIZE 0x10

/* contextSize at each creator's EventScript_CreateTask call. */
#define EVENT_SCRIPT_MESSAGE_WINDOW_TASK_CONTEXT_SIZE 0x1c          /* EventScript_CreateMessageWindowTask.c:7 */
#define EVENT_SCRIPT_ARGUMENT_MESSAGE_WINDOW_TASK_CONTEXT_SIZE 0x18 /* EventScript_CreateArgumentMessageWindowTask.c:7, EventScript_CreateCustomArgumentMessageWindowTask.c:7 */
#define EVENT_SCRIPT_EFFECT_POSITION_OFFSET_TASK_CONTEXT_SIZE 0x60  /* EventScript_CreateEffectPositionOffsetTask.c:7 */
#define EVENT_SCRIPT_UNIT_APPEARANCE_TASK_CONTEXT_SIZE 0x2c         /* EventScript_CreateUnitAppearanceTask.c:7 */
#define EVENT_SCRIPT_UNIT_ENTRANCE_TASK_CONTEXT_SIZE 0x50           /* EventScript_CreateUnitEntranceTask.c:10 */
#define EVENT_SCRIPT_UNIT_POSITION_TASK_CONTEXT_SIZE 0x60           /* EventScript_CreateUnitPositionTask.c:8 */
#define EVENT_SCRIPT_UNIT_REMOVAL_TASK_CONTEXT_SIZE 0x50            /* EventScript_CreateUnitRemovalTask.c:9 */

struct EventScriptContext;
struct EventScriptTaskContext;

/* Message window (EventScript_CreateMessageWindowTask, EventScript_UpdateMessageWindowTask). */
typedef struct EventScriptMessageWindowTaskPayload {
    u16 messageIndex;               /* 0x10 EventScript_CreateMessageWindowTask.c:10; EventMessage_ReadRecord (EventScript_UpdateMessageWindowTask.c:70) */
    u8 unk_12;                      /* 0x12 command[4] bits 0-1 (EventScript_CreateMessageWindowTask.c:11); no reader seen */
    u8 titleSelectorCode;           /* 0x13 0 (EventScript_CreateMessageWindowTask.c:17); EventScript_UpdateMessageWindowTask.c:32,60 */
    u8 yPlacementOffset;            /* 0x14 command[6] (EventScript_CreateMessageWindowTask.c:18); read as s8 (EventScript_UpdateMessageWindowTask.c:68) */
    u8 useFramedStyle;              /* 0x15 command[4] bit 6 (EventScript_CreateMessageWindowTask.c:15); EventScript_UpdateMessageWindowTask.c:58 */
    u8 scaleTransitionEnabled;      /* 0x16 command[4] bit 4 (EventScript_CreateMessageWindowTask.c:13); EventScript_UpdateMessageWindowTask.c:67 */
    u8 textCentered;                /* 0x17 command[4] bit 5 (EventScript_CreateMessageWindowTask.c:14); EventScript_UpdateMessageWindowTask.c:66 */
    u8 textAdvanceInputSuppressed;  /* 0x18 command[4] bit 7 (EventScript_CreateMessageWindowTask.c:16); EventScript_UpdateMessageWindowTask.c:64 */
    u8 titleTextureLoadIssued;      /* 0x19 EventScript_UpdateMessageWindowTask.c:35,38,88 */
    u8 choiceCancellationDisabled;  /* 0x1a command[4] bit 3 (EventScript_CreateMessageWindowTask.c:12); EventScript_UpdateMessageWindowTask.c:65 */
    u8 unk_1b;                      /* 0x1b */
} EventScriptMessageWindowTaskPayload;
SYSTEM_DATA_ASSERT_SIZE(EventScriptMessageWindowTaskPayload, EVENT_SCRIPT_MESSAGE_WINDOW_TASK_CONTEXT_SIZE - EVENT_SCRIPT_TASK_CONTEXT_PREFIX_SIZE);

/*
 * Argument message window (EventScript_CreateArgumentMessageWindowTask,
 * EventScript_CreateCustomArgumentMessageWindowTask; both run
 * EventScript_UpdateArgumentMessageWindowTask).
 */
typedef struct EventScriptArgumentMessageWindowTaskPayload {
    u16 argumentMessageMode;        /* 0x10 command[2] (EventScript_CreateArgumentMessageWindowTask.c:10) or 0x400 */
                                    /*      (EventScript_CreateCustomArgumentMessageWindowTask.c:10); */
                                    /*      EventScript_UpdateArgumentMessageWindowTask.c:31,47-48,77 */
    u16 primaryArgument;            /* 0x12 EventScript_CreateArgumentMessageWindowTask.c:11; 0xffff = the script result */
                                    /*      (EventScript_UpdateArgumentMessageWindowTask.c:32); Text_SetPrimaryArgument (:50) */
    u8 secondaryArgument;           /* 0x14 EventScript_CreateArgumentMessageWindowTask.c:12; Text_SetSecondaryArgument */
                                    /*      (EventScript_UpdateArgumentMessageWindowTask.c:51-52,56-57,73) */
    u8 unk_15;                      /* 0x15 */
    u16 customEventMessageIndex;    /* 0x16 mode 0x400 only: EventScript_CreateCustomArgumentMessageWindowTask.c:13; */
                                    /*      EventScript_UpdateArgumentMessageWindowTask.c:74 */
} EventScriptArgumentMessageWindowTaskPayload;
SYSTEM_DATA_ASSERT_SIZE(EventScriptArgumentMessageWindowTaskPayload, EVENT_SCRIPT_ARGUMENT_MESSAGE_WINDOW_TASK_CONTEXT_SIZE - EVENT_SCRIPT_TASK_CONTEXT_PREFIX_SIZE);

/* Effect position offset (EventScript_CreateEffectPositionOffsetTask, EventScript_UpdateEffectPositionOffsetTask). */
typedef struct EventScriptEffectPositionOffsetTaskPayload {
    LineStepper xStepper;                             /* 0x10 EventScript_UpdateEffectPositionOffsetTask.c:22,29,32-33 */
    LineStepper yStepper;                             /* 0x26 EventScript_UpdateEffectPositionOffsetTask.c:23,30,32,34 */
    LineStepper zStepper;                             /* 0x3c EventScript_UpdateEffectPositionOffsetTask.c:24,31-32,35 */
    u8 unk_52[2];                   /* 0x52 */
    u32 unk_54;                     /* 0x54 no access seen */
    s16 deltaX;                     /* 0x58 EventScript_CreateEffectPositionOffsetTask.c:10; EventScript_UpdateEffectPositionOffsetTask.c:21 */
    s16 deltaY;                     /* 0x5a EventScript_CreateEffectPositionOffsetTask.c:11; EventScript_UpdateEffectPositionOffsetTask.c:18 */
    s16 deltaZ;                     /* 0x5c EventScript_CreateEffectPositionOffsetTask.c:12; EventScript_UpdateEffectPositionOffsetTask.c:19 */
    s16 stepCount;                  /* 0x5e EventScript_CreateEffectPositionOffsetTask.c:13; EventScript_UpdateEffectPositionOffsetTask.c:20 */
} EventScriptEffectPositionOffsetTaskPayload;
SYSTEM_DATA_ASSERT_SIZE(EventScriptEffectPositionOffsetTaskPayload, EVENT_SCRIPT_EFFECT_POSITION_OFFSET_TASK_CONTEXT_SIZE - EVENT_SCRIPT_TASK_CONTEXT_PREFIX_SIZE);

/* Unit appearance (EventScript_CreateUnitAppearanceTask, EventScript_UpdateUnitAppearanceTask). */
typedef struct EventScriptUnitAppearanceTaskPayload {
    LineStepper appearanceStepper;                             /* 0x10 EventScript_UpdateUnitAppearanceTask.c:16,21-23 */
    u8 appearanceKind;              /* 0x26 EventScript_CreateUnitAppearanceTask.c:11; EventScript_UpdateUnitAppearanceTask.c:15,22 */
    u8 requestedStartValue;         /* 0x27 EventScript_CreateUnitAppearanceTask.c:12; 0xff = the current value */
                                    /*      (EventScript_UpdateUnitAppearanceTask.c:14-15) */
    u8 endValue;                    /* 0x28 EventScript_CreateUnitAppearanceTask.c:13; EventScript_UpdateUnitAppearanceTask.c:16 */
    u8 stepCount;                   /* 0x29 EventScript_CreateUnitAppearanceTask.c:14; EventScript_UpdateUnitAppearanceTask.c:16 */
    u8 unk_2a[2];                   /* 0x2a */
} EventScriptUnitAppearanceTaskPayload;
SYSTEM_DATA_ASSERT_SIZE(EventScriptUnitAppearanceTaskPayload, EVENT_SCRIPT_UNIT_APPEARANCE_TASK_CONTEXT_SIZE - EVENT_SCRIPT_TASK_CONTEXT_PREFIX_SIZE);

/*
 * Unit entrance (EventScript_CreateUnitEntranceTask, EventScript_UpdateUnitEntranceTask).
 * Command bytes >= 0xc4 name byte variables (EventScript_CreateUnitEntranceTask.c:16,27-30).
 */
typedef struct EventScriptUnitEntranceTaskPayload {
    LineStepper axisStepper;                             /* 0x10 position along the entrance axis: */
                                    /*      EventScript_UpdateUnitEntranceTask.c:117,131,134-137,141 */
    LineStepper appearanceStepper;                             /* 0x26 EventScript_UpdateUnitEntranceTask.c:106,129-130,140 */
    u32 queuedAnimationUnit;        /* 0x3c EventScript_UpdateUnitEntranceTask.c:144,149,155 */
    u32 transitionEfxHandle;        /* 0x40 EventScript_UpdateUnitEntranceTask.c:87,91,93-94,99 */
    u8 assignedSelector;            /* 0x44 command[2] (EventScript_CreateUnitEntranceTask.c:14); EventScript_UpdateUnitEntranceTask.c:55 */
    u8 placementTemplateIndex;      /* 0x45 EventScript_CreateUnitEntranceTask.c:18-19,32; EventScript_UpdateUnitEntranceTask.c:54 */
    u8 tileX;                       /* 0x46 EventScript_CreateUnitEntranceTask.c:20,27; EventScript_UpdateUnitEntranceTask.c:54,63-64 */
    u8 tileY;                       /* 0x47 EventScript_CreateUnitEntranceTask.c:21,28; EventScript_UpdateUnitEntranceTask.c:54,62 */
    u8 entranceDirection;           /* 0x48 EventScript_CreateUnitEntranceTask.c:22,29; EventScript_UpdateUnitEntranceTask.c:54,111,133 */
    u8 entranceOffset;              /* 0x49 EventScript_CreateUnitEntranceTask.c:23,30; EventScript_UpdateUnitEntranceTask.c:112-115 */
    u8 unk_4a;                      /* 0x4a no access seen */
    u8 useTransitionEfx;            /* 0x4b command[8] bit 1 (EventScript_CreateUnitEntranceTask.c:25); EventScript_UpdateUnitEntranceTask.c:84 */
    u8 moveViewToEntrance;          /* 0x4c command[8] bit 0 (EventScript_CreateUnitEntranceTask.c:24); EventScript_UpdateUnitEntranceTask.c:61 */
    u8 entranceSoundSelector;       /* 0x4d command[9] | 0x80 when command[8] bit 2 (EventScript_CreateUnitEntranceTask.c:26); */
                                    /*      EventScript_UpdateUnitEntranceTask.c:120-122 */
    u8 postViewDelayCount;          /* 0x4e EventScript_UpdateUnitEntranceTask.c:74,78-79 */
    u8 stateAfterAnimation;         /* 0x4f EventScript_UpdateUnitEntranceTask.c:145,151,156 */
} EventScriptUnitEntranceTaskPayload;
SYSTEM_DATA_ASSERT_SIZE(EventScriptUnitEntranceTaskPayload, EVENT_SCRIPT_UNIT_ENTRANCE_TASK_CONTEXT_SIZE - EVENT_SCRIPT_TASK_CONTEXT_PREFIX_SIZE);

/* Unit position (EventScript_CreateUnitPositionTask, EventScript_UpdateUnitPositionTask). */
typedef struct EventScriptUnitPositionTaskPayload {
    LineStepper xStepper;                             /* 0x10 EventScript_UpdateUnitPositionTask.c:29,36,39-40 */
    LineStepper yStepper;                             /* 0x26 EventScript_UpdateUnitPositionTask.c:30,37,39,41 */
    LineStepper zStepper;                             /* 0x3c EventScript_UpdateUnitPositionTask.c:31,38-39,42 */
    u8 unk_52[2];                   /* 0x52 */
    u32 stepCountFromDistance;      /* 0x54 EventScript_CreateUnitPositionTask.c:15; nonzero: the step count is the distance */
                                    /*      over stepCountOrStepDistance (EventScript_UpdateUnitPositionTask.c:23-27) */
    s16 deltaX;                     /* 0x58 EventScript_CreateUnitPositionTask.c:12; EventScript_UpdateUnitPositionTask.c:20 */
    s16 deltaY;                     /* 0x5a EventScript_CreateUnitPositionTask.c:13; EventScript_UpdateUnitPositionTask.c:21 */
    s16 deltaZ;                     /* 0x5c EventScript_CreateUnitPositionTask.c:14; EventScript_UpdateUnitPositionTask.c:22 */
    u16 stepCountOrStepDistance;    /* 0x5e EventScript_CreateUnitPositionTask.c:16; EventScript_UpdateUnitPositionTask.c:24,27 */
} EventScriptUnitPositionTaskPayload;
SYSTEM_DATA_ASSERT_SIZE(EventScriptUnitPositionTaskPayload, EVENT_SCRIPT_UNIT_POSITION_TASK_CONTEXT_SIZE - EVENT_SCRIPT_TASK_CONTEXT_PREFIX_SIZE);

/* Unit removal (EventScript_CreateUnitRemovalTask, EventScript_UpdateUnitRemovalTask). */
typedef struct EventScriptUnitRemovalTaskPayload {
    u32 queuedAnimationUnit;        /* 0x10 0 (EventScript_CreateUnitRemovalTask.c:15); EventScript_UpdateUnitRemovalTask.c:46,51-52,80,86 */
    u32 stripTransitionUnit;        /* 0x14 EventScript_UpdateUnitRemovalTask.c:138-140 */
    u32 unk_18;                     /* 0x18 no access seen */
    u32 transitionEfxHandle;        /* 0x1c EventScript_UpdateUnitRemovalTask.c:61,65,67-68,74 */
    LineStepper axisStepper;                             /* 0x20 position along the exit axis: */
                                    /*      EventScript_UpdateUnitRemovalTask.c:108,116,119-122,126 */
    LineStepper appearanceStepper;                             /* 0x36 EventScript_UpdateUnitRemovalTask.c:98,114-115,125 */
    u8 direction;                   /* 0x4c command[3]; 0x1f / 0x20 = the unit's direction (EventScript_CreateUnitRemovalTask.c:14,18-22); */
                                    /*      EventScript_UpdateUnitRemovalTask.c:46,51,102,118 */
    u8 moveDistance;                /* 0x4d command[4] (EventScript_CreateUnitRemovalTask.c:16); EventScript_UpdateUnitRemovalTask.c:53,103-106 */
    u8 stateAfterAnimation;         /* 0x4e EventScript_UpdateUnitRemovalTask.c:48,58,82,87,94 */
    u8 useTransitionEfx;            /* 0x4f 1 for direction 0x20 (EventScript_CreateUnitRemovalTask.c:17,21); EventScript_UpdateUnitRemovalTask.c:45 */
} EventScriptUnitRemovalTaskPayload;
SYSTEM_DATA_ASSERT_SIZE(EventScriptUnitRemovalTaskPayload, EVENT_SCRIPT_UNIT_REMOVAL_TASK_CONTEXT_SIZE - EVENT_SCRIPT_TASK_CONTEXT_PREFIX_SIZE);

typedef struct EventScriptTaskContext {
    struct EventScriptContext *parentContext; /* 0x00 EventScript_CreateTask.c:21; the creators pass the opcode's script */
                                    /*      context (EventScript_OpCreateMessageWindowTask.c:3, EventScript_OpSetUnitAppearance.c:5,18); */
                                    /*      EventScript_FinalizeTaskContext.c:10-11 marks it when the task ends */
    TaskRecord *task;               /* 0x04 EventScript_CreateTask.c:20,24 */
    union {                         /* 0x08 by kind */
        u32 unit;                   /* 0x08 unit kinds: EventScript_CreateUnitAppearanceTask.c:9, EventScript_CreateUnitPositionTask.c:10, */
                                    /*      EventScript_CreateUnitRemovalTask.c:12, EventScript_UpdateUnitEntranceTask.c:56; */
                                    /*      EventScript_UpdateUnitPositionTask.c:19,39, EventScript_UpdateUnitRemovalTask.c:44 */
                                    /*      (the entrance updater casts it to u8 *, the removal updater to Unit *) */
        u32 windowId;               /* 0x08 message window kinds: Obj_CreateMessageWindow result (EventScript_UpdateMessageWindowTask.c:71-73,78,81-82, */
                                    /*      EventScript_UpdateArgumentMessageWindowTask.c:96,102-103) */
    };
    u8 unk_0c;                      /* 0x0c */
    u8 state;                       /* 0x0d 0 at create (EventScript_CreateMessageWindowTask.c:9); the updaters' switch */
                                    /*      (EventScript_UpdateMessageWindowTask.c:30, EventScript_UpdateUnitEntranceTask.c:48) */
    u8 unk_0e[2];                   /* 0x0e */
    union {                         /* 0x10 payload, by kind */
        EventScriptMessageWindowTaskPayload messageWindow;
        EventScriptArgumentMessageWindowTaskPayload argumentMessageWindow;
        EventScriptEffectPositionOffsetTaskPayload effectPositionOffset;
        EventScriptUnitAppearanceTaskPayload unitAppearance;
        EventScriptUnitEntranceTaskPayload unitEntrance;
        EventScriptUnitPositionTaskPayload unitPosition;
        EventScriptUnitRemovalTaskPayload unitRemoval;
    };
} EventScriptTaskContext;

TaskRecord *EventScript_CreateTask(s32 contextSize, TaskCallback entryPoint, s16 taskId, struct EventScriptContext *parentContext);
void EventScript_FinalizeTaskContext(TaskRecord *task);
TaskRecord *EventScript_Start(s32 scriptId);
TaskRecord *EventScript_Fork(struct EventScriptContext *parentContext, s32 relativeOffset, u8 threadId);
void EventScript_UpdateTask(TaskRecord *task);
void EventScript_AttachThread(s32 threadSlotIndex, TaskRecord *threadTask);
void EventScript_DetachThread(TaskRecord *threadTask);
void EventScript_DestroyTask(TaskRecord *threadTask);

TaskRecord *EventScript_CreateArgumentMessageWindowTask(struct EventScriptContext *eventContext, u8 *command);
TaskRecord *EventScript_CreateCustomArgumentMessageWindowTask(struct EventScriptContext *eventContext, u8 *command);
TaskRecord *EventScript_CreateMessageWindowTask(struct EventScriptContext *eventContext, u8 *command);
TaskRecord *EventScript_CreateEffectPositionOffsetTask(struct EventScriptContext *eventContext, u8 *command);
TaskRecord *EventScript_CreateUnitEntranceTask(struct EventScriptContext *eventContext, u8 *command);
TaskRecord *EventScript_CreateUnitPositionTask(struct EventScriptContext *eventContext, u8 *command);
TaskRecord *EventScript_CreateUnitRemovalTask(struct EventScriptContext *eventContext, u8 *command);
TaskRecord *EventScript_CreateUnitAppearanceTask(struct EventScriptContext *eventContext, u32 unit, u8 appearanceKind, u8 requestedStartValue, u8 endValue, u8 stepCount);
TaskRecord *EventScript_CreateChoiceWindowTask(struct EventScriptContext *eventContext, u8 *command, s32 useTemplateUnitData);

#endif

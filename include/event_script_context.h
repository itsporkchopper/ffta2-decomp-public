#ifndef FFTA2_EVENT_SCRIPT_CONTEXT_H
#define FFTA2_EVENT_SCRIPT_CONTEXT_H

#include "assert_size.h"
#include "event_path.h"
#include "event_script_opcode.h"
#include "task.h"

typedef s32 (*EventScriptWaitPredicate)();

struct EventScriptContext {
    EventScriptContext *parentContext;
    TaskRecord *task;
    union {
        u32 waitValue;
        TaskRecord *childTask;
    };
    union {
        u8 waitByte;
        u8 childFinished;
    };
    u8 state;
    u8 threadId;
    u8 taskIndex;
    u32 commandOffset;
    u8 *programBase;
    s32 ownsProgramBuffer : 1;
    EventScriptWaitPredicate waitPredicate;
    EventPathPoint pathPoints[16];
};
SYSTEM_DATA_ASSERT_SIZE(EventScriptContext, 0x60);

#endif

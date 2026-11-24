#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u8 pad[0xe]; u8 threadId; } O;
typedef struct { u32 f0; u32 f4; O *context; } H;
typedef struct { s32 f0; H *threads[12]; } G;
extern G *gEventScriptManagerControl;
BOOL EventScript_IsThreadRunning(s32 threadId)
{
    G *threadManager;
    s32 i;
    i = 0;
    goto cond;
body:
    threadManager = gEventScriptManagerControl;
    {
        H *task = threadManager->threads[i];
        if ((s32)task != -1) {
            if (threadId == 0xff) return 1;
            if (task->context->threadId == threadId) return 1;
        }
    }
    i++;
cond:
    if (i < 12) goto body;
    return 0;
}

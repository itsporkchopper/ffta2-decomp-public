#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u8 pad[0xe]; u8 threadId; } O;
typedef struct { u32 f0; u32 f4; O *context; } H;
typedef struct { s32 f0; H *threads[12]; } G;
extern G *gEventScriptManagerControl;
s32 EventScript_FindThreadSlot(s32 threadId)
{
    s32 i;
    i = 0;
    goto cond;
body:
    {
        H *task = gEventScriptManagerControl->threads[i];
        O *context;
        if ((s32)task == -1) {
            goto found;
        }
        context = task->context;
        if (threadId == 0x80) goto next;
        if (context->threadId != threadId) goto next;
        return -1;
    }
found:
    return i;
next:
    i++;
cond:
    if (i < 12) goto body;
    return -1;
}

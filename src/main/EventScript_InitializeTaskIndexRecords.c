#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
typedef struct { u8 a; u8 b; u16 c; } A;
extern A gEventScriptFirstTaskRecordMarker[];
void EventScript_InitializeTaskIndexRecords(void)
{
    s32 i = 0;
    u8 ff = 0xff;
    goto cond;
body:
    gEventScriptFirstTaskRecordMarker[i].a = ff;
    gEventScriptFirstTaskRecordMarker[i].b = 0;
    gEventScriptFirstTaskRecordMarker[i].c = 0;
    i++;
cond:
    if (i < 20) goto body;
}

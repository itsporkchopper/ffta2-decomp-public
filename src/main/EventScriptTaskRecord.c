#include "types.h"

#pragma push
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
typedef struct { u8 taskRecordMarker; u8 b; u16 c; } EventScriptTaskIndexRecordView;
extern EventScriptTaskIndexRecordView gEventScriptFirstTaskRecordMarker[];
void EventScript_InitializeTaskIndexRecords(void)
{
    s32 taskRecordIndex = 0;
    u8 clearedRecordMarker = 0xff;
    goto cond;
body:
    gEventScriptFirstTaskRecordMarker[taskRecordIndex].taskRecordMarker = clearedRecordMarker;
    gEventScriptFirstTaskRecordMarker[taskRecordIndex].b = 0;
    gEventScriptFirstTaskRecordMarker[taskRecordIndex].c = 0;
    taskRecordIndex++;
cond:
    if (taskRecordIndex < 20) goto body;
}
#pragma pop

void EventScript_ClearTaskIndexRecord(s32 taskRecordIndex)
{
    if (gEventScriptFirstTaskRecordMarker[taskRecordIndex].taskRecordMarker == 0xff) return;
    gEventScriptFirstTaskRecordMarker[taskRecordIndex].b = 0;
    gEventScriptFirstTaskRecordMarker[taskRecordIndex].taskRecordMarker = 0xff;
}

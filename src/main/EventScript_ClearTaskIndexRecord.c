#include "types.h"
typedef struct { u8 taskRecordMarker; u8 b; u16 c; } EventScriptTaskIndexRecordView;
extern EventScriptTaskIndexRecordView gEventScriptFirstTaskRecordMarker[];
void EventScript_ClearTaskIndexRecord(s32 taskRecordIndex)
{
    if (gEventScriptFirstTaskRecordMarker[taskRecordIndex].taskRecordMarker == 0xff) return;
    gEventScriptFirstTaskRecordMarker[taskRecordIndex].b = 0;
    gEventScriptFirstTaskRecordMarker[taskRecordIndex].taskRecordMarker = 0xff;
}

#include "types.h"
typedef struct { u8 a; u8 b; u16 c; } A;
extern A gEventScriptFirstTaskRecordMarker[];
void EventScript_ClearTaskIndexRecord(s32 i)
{
    if (gEventScriptFirstTaskRecordMarker[i].a == 0xff) return;
    gEventScriptFirstTaskRecordMarker[i].b = 0;
    gEventScriptFirstTaskRecordMarker[i].a = 0xff;
}

#include "types.h"
#include "save_data.h"
extern SaveEventState *SaveData_GetEventState(void);
void EventScript_PopQueuedScript(void)
{
    SaveEventState *savedEventState = SaveData_GetEventState();
    s32 i = 0;
    goto c;
b:
    savedEventState->queuedScriptIds[i] = savedEventState->queuedScriptIds[i + 1];
    i++;
c:
    if (i < savedEventState->queueCount - 1) goto b;
    savedEventState->queueCount = savedEventState->queueCount - 1;
    savedEventState->queuedScriptIds[savedEventState->queueCount] = 0;
}

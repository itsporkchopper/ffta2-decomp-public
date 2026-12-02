#include "types.h"
#include "save_data.h"
extern SaveEventState *SaveData_GetEventState(void);
void EventScript_Enqueue(s16 scriptId)
{
    SaveEventState *savedEventState = SaveData_GetEventState();
    s32 queueCount = savedEventState->queueCount;
    savedEventState->queueCount = queueCount + 1;
    savedEventState->queuedScriptIds[queueCount] = scriptId;
}

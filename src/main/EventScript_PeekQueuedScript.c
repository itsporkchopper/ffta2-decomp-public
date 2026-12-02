#include "types.h"
#include "save_data.h"
extern SaveEventState *SaveData_GetEventState(void);
s16 EventScript_PeekQueuedScript(void)
{
    return SaveData_GetEventState()->queuedScriptIds[0];
}

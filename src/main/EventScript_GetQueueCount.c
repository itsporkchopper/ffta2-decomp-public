#include "types.h"
#include "save_data.h"
extern SaveEventState *SaveData_GetEventState(void);
s8 EventScript_GetQueueCount(void)
{
    return SaveData_GetEventState()->queueCount;
}

#include "types.h"
extern u16 *SaveData_GetEventState(void);
void EventScript_SetSavedEventState(u16 eventState)
{
    *SaveData_GetEventState() = eventState;
}

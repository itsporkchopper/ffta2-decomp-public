#include "save_data.h"
extern SaveEventState *SaveData_GetEventState(void);
void EventScript_SetSavedEventState(u16 eventState)
{
    SaveData_GetEventState()->eventState = eventState;
}

#include "types.h"
extern u16 *SaveData_GetEventState(void);
void EventScript_SetSavedEventState(u16 v)
{
    *SaveData_GetEventState() = v;
}

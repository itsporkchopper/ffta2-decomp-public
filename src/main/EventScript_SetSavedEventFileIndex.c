#include "types.h"
extern u16 *SaveData_GetEventState(void);
void EventScript_SetSavedEventFileIndex(u16 v)
{
    SaveData_GetEventState()[1] = v;
}

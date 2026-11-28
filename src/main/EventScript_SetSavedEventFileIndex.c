#include "types.h"
extern u16 *SaveData_GetEventState(void);
void EventScript_SetSavedEventFileIndex(u16 eventFileIndex)
{
    SaveData_GetEventState()[1] = eventFileIndex;
}

#include "save_data.h"
extern SaveEventState *SaveData_GetEventState(void);
void EventScript_SetSavedEventFileIndex(u16 eventFileIndex)
{
    SaveData_GetEventState()->eventFileIndex = eventFileIndex;
}

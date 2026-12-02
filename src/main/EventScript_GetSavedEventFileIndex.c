#include "save_data.h"
extern SaveEventState *SaveData_GetEventState(void);
u16 EventScript_GetSavedEventFileIndex(void)
{
    return SaveData_GetEventState()->eventFileIndex;
}

#include "save_data.h"
extern SaveEventState *SaveData_GetEventState(void);
u16 EventScript_GetSavedEventState(void)
{
    return SaveData_GetEventState()->eventState;
}

#include "save_data.h"
extern SaveEventState *SaveData_GetEventState(void);
u8 *EventScript_GetSavedResourceSelection(void)
{
    return (u8 *)&SaveData_GetEventState()->entryDataSelection;
}

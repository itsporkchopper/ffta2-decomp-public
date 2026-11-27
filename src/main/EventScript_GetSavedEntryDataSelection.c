#include "types.h"
extern u16 *EventScript_GetSavedResourceSelection();
u16 EventScript_GetSavedEntryDataSelection(void)
{
    return *EventScript_GetSavedResourceSelection();
}

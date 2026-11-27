#include "types.h"
extern u8 *SaveData_GetEventState(void);
u8 *EventScript_GetSavedResourceSelection(void)
{
    return SaveData_GetEventState() + 0x14;
}

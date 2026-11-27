#include "types.h"
extern u16 *SaveData_GetEventState(void);
u16 EventScript_GetSavedEventState(void)
{
    return *SaveData_GetEventState();
}

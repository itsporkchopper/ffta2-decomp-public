#include "types.h"
extern u16 *SaveData_GetEventState(void);
u16 EventScript_GetSavedEventFileIndex(void)
{
    return SaveData_GetEventState()[1];
}

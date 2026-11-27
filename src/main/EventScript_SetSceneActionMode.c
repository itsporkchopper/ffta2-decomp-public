#include "types.h"
extern u8 *SaveData_GetEventState(void);
void EventScript_SetSceneActionMode(u8 v)
{
    SaveData_GetEventState()[4] = v;
}

#include "types.h"

extern u8 *SaveData_GetSceneLoadParameters(void);

void EventScript_SetSelectedMapId(u16 v)
{
    *(u16 *)(SaveData_GetSceneLoadParameters() + 0xa) = v;
}

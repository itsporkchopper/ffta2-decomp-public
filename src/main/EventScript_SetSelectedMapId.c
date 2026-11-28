#include "types.h"

extern u8 *SaveData_GetSceneLoadParameters(void);

void EventScript_SetSelectedMapId(u16 mapId)
{
    *(u16 *)(SaveData_GetSceneLoadParameters() + 0xa) = mapId;
}

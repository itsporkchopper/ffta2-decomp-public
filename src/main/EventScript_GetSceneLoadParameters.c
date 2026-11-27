#include "types.h"

extern u8 *SaveData_GetSceneLoadParameters(void);

u8 *EventScript_GetSceneLoadParameters(void)
{
    return SaveData_GetSceneLoadParameters() + 4;
}

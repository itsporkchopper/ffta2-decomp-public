#include "types.h"

extern u8 *SaveData_GetSceneLoadParameters(void);

u16 EventScript_GetSelectedMapId(void)
{
    return *(u16 *)(SaveData_GetSceneLoadParameters() + 0xa);
}

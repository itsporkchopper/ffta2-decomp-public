#include "types.h"
extern u8 *EventScript_GetSceneLoadParameters(void);
u32 EventScript_GetFirstSceneLoadParameterByte(void)
{
    return *EventScript_GetSceneLoadParameters();
}

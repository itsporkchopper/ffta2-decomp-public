#include "types.h"
extern u8 *EventScript_GetSceneLoadParameters(void);
u32 func_02113a94(void)
{
    return *EventScript_GetSceneLoadParameters();
}

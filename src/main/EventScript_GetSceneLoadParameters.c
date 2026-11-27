#include "types.h"

extern u8 *func_020bcb88(void);

u8 *EventScript_GetSceneLoadParameters(void)
{
    return func_020bcb88() + 4;
}

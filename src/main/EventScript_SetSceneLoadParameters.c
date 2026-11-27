#include "types.h"

extern u8 *SaveData_GetSceneLoadParameters(void);

void EventScript_SetSceneLoadParameters(u8 a, u8 b, u8 c, u8 d)
{
    u8 *p = SaveData_GetSceneLoadParameters();
    p[5] = a;
    p[7] = b;
    p[4] = c;
    p[6] = d;
}

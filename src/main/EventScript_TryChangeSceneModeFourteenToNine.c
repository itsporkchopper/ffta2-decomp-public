#include "types.h"

extern s32 EventScript_GetSceneMode(void);
extern void EventScript_SetSceneMode(s32);

s32 EventScript_TryChangeSceneModeFourteenToNine(void)
{
    if (EventScript_GetSceneMode() != 0xe) return 0;
    EventScript_SetSceneMode(9);
    return 1;
}

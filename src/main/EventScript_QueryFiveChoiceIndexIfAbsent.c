#include "types.h"
extern s32 UiWindow_GetFiveChoiceIndexIfAbsent();
s32 EventScript_QueryFiveChoiceIndexIfAbsent()
{
    return UiWindow_GetFiveChoiceIndexIfAbsent();
}

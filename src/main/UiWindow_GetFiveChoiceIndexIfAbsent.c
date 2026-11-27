#include "types.h"

extern s32 data_0211dee8[];
extern s32 UiWindow_IsFiveChoiceWindowAbsent(void);

s32 UiWindow_GetFiveChoiceIndexIfAbsent(void)
{
    if (UiWindow_IsFiveChoiceWindowAbsent() != 0) return data_0211dee8[1];
    return -1;
}

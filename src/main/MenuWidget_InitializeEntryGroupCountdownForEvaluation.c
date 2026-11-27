#include "types.h"
extern s32 MenuWidget_InitializeEntryGroupCountdown(u32 a, u32 b);
s32 MenuWidget_InitializeEntryGroupCountdownForEvaluation(u32 a)
{
    return MenuWidget_InitializeEntryGroupCountdown(a, 0);
}

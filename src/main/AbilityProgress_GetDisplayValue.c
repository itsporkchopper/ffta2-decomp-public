#include "types.h"

s32 AbilityProgress_GetDisplayValue(s32 progressValue)
{
    s32 displayValue = progressValue * 10;
    if (displayValue < 0) {
        displayValue = 0;
    } else if (displayValue > 999) {
        displayValue = 999;
    }
    return displayValue;
}

#include "types.h"

extern s8 data_02132e50;

BOOL Title_ShouldPlayInitialEffects(void)
{
    return data_02132e50 == 0;
}

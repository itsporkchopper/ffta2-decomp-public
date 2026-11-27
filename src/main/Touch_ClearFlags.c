#include "types.h"

extern void Touch_SetFlags(s32);

void Touch_ClearFlags(void)
{
    Touch_SetFlags(0);
}

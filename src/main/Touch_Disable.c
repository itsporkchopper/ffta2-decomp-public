#include "types.h"

extern u8 gTouch[];

void Touch_Disable(void)
{
    gTouch[0x10] = 0;
}

#include "types.h"

void Task_SetPreCallback(u8 *t, u32 v)
{
    *(u32 *)(t + 0x44) = v;
}

#include "types.h"

void Task_SetPostCallback(u8 *t, u32 v)
{
    *(u32 *)(t + 0x48) = v;
}

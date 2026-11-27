#include "types.h"
void UnitActor_SetPositionCallback(u8 *o, u32 v)
{
    *(u32 *)(o + 0x68) = v;
}

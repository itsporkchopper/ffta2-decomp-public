#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern void EfxPool_StartSequenceWithInitialByte(u32, u32);
void EfxPool_StartSequenceWithUnitPropertyByte(u32 a, u32 b)
{
    EfxPool_StartSequenceWithInitialByte(a, (u8)Unit_GetProperty(b, 2));
}

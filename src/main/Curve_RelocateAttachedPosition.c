#include "types.h"
extern void Curve_RelocateVectorTables(u8 *a, u32 b);
u8 *Curve_RelocateAttachedPosition(u8 *descriptor, u32 relocationBase)
{
    Curve_RelocateVectorTables(descriptor, relocationBase);
    return descriptor + 0x84;
}

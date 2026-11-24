#include "types.h"
extern void Curve_RelocateVectorTables(u8 *a, u32 b);
u8 *func_02029d68(u8 *a, u32 b)
{
    Curve_RelocateVectorTables(a, b);
    return a + 0x84;
}

#include "types.h"

extern void *func_0202dc34(void *p, s32 a);
extern void Curve_RelocateChannelTables(void *p, s32 a);
extern void Curve_RelocateVectorTables(void *p, s32 a);

void *func_0202c0ac(u8 *p, s32 a)
{
    func_0202dc34(p, a);
    Curve_RelocateVectorTables(p + 0x27c, a);
    Curve_RelocateVectorTables(p + 0x2b0, a);
    Curve_RelocateVectorTables(p + 0x2e4, a);
    return p + 0x318;
}

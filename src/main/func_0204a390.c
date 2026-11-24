#include "types.h"
extern void func_0202ba84(void);
extern void Curve_RelocateChannelTables(u8 *p, u32 a);
u8 *func_0204a390(u8 *p, u32 a)
{
    func_0202ba84();
    Curve_RelocateChannelTables(p + 0x50, a);
    Curve_RelocateChannelTables(p + 0x60, a);
    Curve_RelocateChannelTables(p + 0x70, a);
    return p + 0x90;
}

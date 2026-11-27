#include "types.h"

extern void func_02021da0(void *);

void EfxAux_ReleaseColorCurve(u8 *o)
{
    if (o == 0) {
        return;
    }
    func_02021da0(o);
    func_02021da0(o + 0x10);
    func_02021da0(o + 0x20);
    func_02021da0(o + 0x30);
}

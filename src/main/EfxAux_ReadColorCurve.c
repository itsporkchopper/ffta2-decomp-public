#include "types.h"

extern u8 *func_02021d04(void *, u8 *);

u8 *EfxAux_ReadColorCurve(u8 *o, u8 *src)
{
    src = func_02021d04(o, src);
    src = func_02021d04(o + 0x10, src);
    src = func_02021d04(o + 0x20, src);
    return func_02021d04(o + 0x30, src);
}

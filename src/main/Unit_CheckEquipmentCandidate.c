#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern void MI_CpuCopy8(u32, void *, u32);
extern u32 Unit_CheckInventoryEquipmentCandidate(u32, u32, void *, s32);
u32 Unit_CheckEquipmentCandidate(u32 a, u32 b, u32 c, u32 *out)
{
    u8 buf[10];
    u32 f;
    s32 ok;
    if (a == 0) return 0;
    MI_CpuCopy8(Unit_GetProperty(a, 0x25), buf, 10);
    f = Unit_CheckInventoryEquipmentCandidate(a, b, buf, (s8)c);
    ok = 1;
    if (f & 1) ok = 0;
    if (f & 0x20) {
        if ((f & 0x10) == 0 || (f & 0x40) != 0) ok = 0;
    }
    if (f & 0x400) ok = 0;
    if (out != 0) *out = ok;
    return f;
}

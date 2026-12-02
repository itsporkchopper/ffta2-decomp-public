#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern void MI_CpuCopy8(u32, void *, u32);
extern u32 Unit_CheckInventoryEquipmentCandidate(u32, u32, void *, s32);
u32 Unit_CheckEquipmentCandidate(u32 unit, u32 candidateAddress, u32 equipmentSlot, u32 *out)
{
    u8 buf[10];
    u32 f;
    s32 ok;
    if (unit == 0) return 0;
    MI_CpuCopy8(Unit_GetProperty(unit, 0x25), buf, 10);
    f = Unit_CheckInventoryEquipmentCandidate(unit, candidateAddress, buf, (s8)equipmentSlot);
    ok = 1;
    if (f & 1) ok = 0;
    if (f & 0x20) {
        if ((f & 0x10) == 0 || (f & 0x40) != 0) ok = 0;
    }
    if (f & 0x400) ok = 0;
    if (out != 0) *out = ok;
    return f;
}

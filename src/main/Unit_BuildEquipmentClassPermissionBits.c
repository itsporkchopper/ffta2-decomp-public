#include "types.h"
extern BOOL UnitData_GetProperty(u32, u32, s32);
extern void BitArray_Set(void *, s32, u32);
void Unit_BuildEquipmentClassPermissionBits(u32 a, u32 b, u32 *out)
{
    s32 i = 0x90;
    out[0] = 0;
    out[1] = 0;
    goto cond;
body:
    if (UnitData_GetProperty(a, b, i) != 0) BitArray_Set(out, i - 0x8f, 1);
    i++;
cond:
    if (i <= 0xb2) goto body;
}

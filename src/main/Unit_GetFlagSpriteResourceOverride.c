#include "unit_data.h"
extern BOOL BitArray_Test(u32 a, s32 i);
u32 Unit_GetFlagSpriteResourceOverride(u32 v)
{
    s32 i;
    if (v != 0) {
        i = 0;
        goto cond;
body:
        if (BitArray_Test(v, i) != 0) {
            UnitFlagRecord *unitFlags = SystemData_GetUnitFlagRecord(i);
            if (unitFlags == 0) goto end;
            if (unitFlags->spriteResourceOverride != 0) return unitFlags->spriteResourceOverride;
        }
        i++;
cond:
        if (i < 0x49) goto body;
    }
end:
    return 0;
}

#include "types.h"
extern s32 Unit_EquipmentArrayContainsId(u32 o, s32 k);
extern s32 Unit_TestFlag(u32 o, s32 k);
s32 Unit_CanReflectAbilities(u32 o)
{
    if (Unit_EquipmentArrayContainsId(o, 0x14c) != 0) return 1;
    return Unit_TestFlag(o, 8);
}

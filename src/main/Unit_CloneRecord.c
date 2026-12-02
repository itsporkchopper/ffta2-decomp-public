#include "unit.h"
extern Unit *Unit_FindFreeRecord(s32 poolSelector);
extern void MI_CpuCopy8(u32 src, Unit *dst, u32 byteCount);
Unit *Unit_CloneRecord(u32 sourceUnit)
{
    Unit *clonedUnit = Unit_FindFreeRecord(1);
    if (clonedUnit == 0)
        return 0;
    MI_CpuCopy8(sourceUnit, clonedUnit, 0x11c);
    clonedUnit->battleSlot = 0;
    clonedUnit->battleSlotNumber = 0;
    clonedUnit->flags &= ~0x8;
    clonedUnit->flags |= 0x10;
    return clonedUnit;
}

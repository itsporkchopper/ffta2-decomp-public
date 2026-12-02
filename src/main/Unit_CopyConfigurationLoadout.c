#include "unit.h"

extern void MI_CpuCopy8(void *src, void *dst, u32 byteCount);

void Unit_CopyConfigurationLoadout(Unit *unit, u8 *config)
{
    MI_CpuCopy8(config + 0x10, unit->equippedItemIds, 10);
    unit->equippedRAbilityId = *(u16 *)(config + 4);
    unit->equippedPAbilityId = *(u16 *)(config + 6);
}

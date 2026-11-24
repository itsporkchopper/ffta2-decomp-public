#include "types.h"

extern void MI_CpuCopy8(void *src, void *dst, u32 n);

void Unit_CopyConfigurationLoadout(u8 *unit, u8 *config)
{
    MI_CpuCopy8(config + 0x10, unit + 0x44, 10);
    *(u16 *)(unit + 0x4e) = *(u16 *)(config + 4);
    *(u16 *)(unit + 0x50) = *(u16 *)(config + 6);
}

#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 *f8;
    u32 fc;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 pad13;
    u32 f14;
    u32 pad18;
    u32 pad1c;
    u32 f20;
    u32 f24;
} G;

extern G gItemMenuControlStateStorage;

extern u8 gItemMenuEquipmentItemState[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);

void ItemMenu_ResetEquipmentItemState(void)
{
    gItemMenuControlStateStorage.f24 = 1;
    MI_CpuFill8(gItemMenuEquipmentItemState, 0, 0x19c);
}

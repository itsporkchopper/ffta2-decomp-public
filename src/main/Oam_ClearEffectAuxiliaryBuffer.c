#include "types.h"

typedef struct {
    u32 pad[4];
    u32 f10;
    u8 f14;
} G;

extern G *gOamEffectStagingPointerStorage;
extern void MI_CpuFill8(u32 a, u32 b, u32 c);

void Oam_ClearEffectAuxiliaryBuffer(void)
{
    MI_CpuFill8(gOamEffectStagingPointerStorage->f10, 0, gOamEffectStagingPointerStorage->f14 << 2);
}

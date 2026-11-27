#include "types.h"

typedef struct {
    u32 f0;
    u32 f4[2];
    u8 pad[1];
    u8 fd;
} G;

extern G *data_02128fac;
extern void MI_CpuFill8(u32 a, u32 b, u32 c);

void Oam_ClearEffectBuffer(s32 i)
{
    MI_CpuFill8(data_02128fac->f4[i], 0xc0, data_02128fac->fd << 3);
}

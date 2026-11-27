#include "types.h"

typedef struct {
    u8 f0;
    u8 pad1[3];
    u32 f4;
    u32 f8;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 pad2;
    u32 f10;
    u8 f14;
    u8 pad3[3];
    u32 f18;
} G;

extern G *data_02128fac;
extern void Oam_ReleaseEffectStaging(void);
extern u32 Mem_AllocSigned(s32 a, u32 b);
extern void Oam_ClearEffectBuffer(s32 a);
extern void Oam_ClearEffectAuxiliaryBuffer(void);

void Oam_InitializeEffectStaging(u8 a, u8 b)
{
    Oam_ReleaseEffectStaging();
    data_02128fac = (G *)Mem_AllocSigned(4, 0x1c);
    data_02128fac->f0 = a;
    data_02128fac->fd = b;
    data_02128fac->fe = 0;
    data_02128fac->f4 = Mem_AllocSigned(4, data_02128fac->fd << 3);
    Oam_ClearEffectBuffer(0);
    data_02128fac->f8 = Mem_AllocSigned(4, data_02128fac->fd << 3);
    Oam_ClearEffectBuffer(1);
    data_02128fac->fc = 0;
    data_02128fac->f14 = data_02128fac->fd >> 2;
    data_02128fac->f10 = Mem_AllocSigned(4, data_02128fac->f14 << 2);
    Oam_ClearEffectAuxiliaryBuffer();
    data_02128fac->f18 = 1;
}

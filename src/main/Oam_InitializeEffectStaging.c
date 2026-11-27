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

extern G *gOamEffectStagingPointerStorage;
extern void Oam_ReleaseEffectStaging(void);
extern u32 Mem_AllocSigned(s32 a, u32 b);
extern void Oam_ClearEffectBuffer(s32 a);
extern void Oam_ClearEffectAuxiliaryBuffer(void);

void Oam_InitializeEffectStaging(u8 a, u8 b)
{
    Oam_ReleaseEffectStaging();
    gOamEffectStagingPointerStorage = (G *)Mem_AllocSigned(4, 0x1c);
    gOamEffectStagingPointerStorage->f0 = a;
    gOamEffectStagingPointerStorage->fd = b;
    gOamEffectStagingPointerStorage->fe = 0;
    gOamEffectStagingPointerStorage->f4 = Mem_AllocSigned(4, gOamEffectStagingPointerStorage->fd << 3);
    Oam_ClearEffectBuffer(0);
    gOamEffectStagingPointerStorage->f8 = Mem_AllocSigned(4, gOamEffectStagingPointerStorage->fd << 3);
    Oam_ClearEffectBuffer(1);
    gOamEffectStagingPointerStorage->fc = 0;
    gOamEffectStagingPointerStorage->f14 = gOamEffectStagingPointerStorage->fd >> 2;
    gOamEffectStagingPointerStorage->f10 = Mem_AllocSigned(4, gOamEffectStagingPointerStorage->f14 << 2);
    Oam_ClearEffectAuxiliaryBuffer();
    gOamEffectStagingPointerStorage->f18 = 1;
}

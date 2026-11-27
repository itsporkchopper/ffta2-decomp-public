#include "types.h"

typedef struct {
    u8 f0;
    u8 pad1[3];
    u32 f4[2];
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
extern void TransferQueue_Push(s32 a, u32 b, u32 c, u32 d);
extern void Oam_ClearEffectBuffer(s32 a);
extern void Oam_ClearEffectAuxiliaryBuffer(void);

void Oam_QueueEffectBufferAndSwap(void)
{
    if (gOamEffectStagingPointerStorage->f18 == 0) {
        return;
    }
    if (gOamEffectStagingPointerStorage->fe == 0) {
        gOamEffectStagingPointerStorage->f18 = 0;
    }
    TransferQueue_Push(0x12, gOamEffectStagingPointerStorage->f0 << 3, gOamEffectStagingPointerStorage->f4[gOamEffectStagingPointerStorage->fc], gOamEffectStagingPointerStorage->fd << 3);
    gOamEffectStagingPointerStorage->fc++;
    if (gOamEffectStagingPointerStorage->fc >= 2) {
        gOamEffectStagingPointerStorage->fc = 0;
    }
    gOamEffectStagingPointerStorage->fe = 0;
    Oam_ClearEffectBuffer(gOamEffectStagingPointerStorage->fc);
    Oam_ClearEffectAuxiliaryBuffer();
}

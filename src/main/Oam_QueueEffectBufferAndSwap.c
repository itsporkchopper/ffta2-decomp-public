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

extern G *data_02128fac;
extern void TransferQueue_Push(s32 a, u32 b, u32 c, u32 d);
extern void Oam_ClearEffectBuffer(s32 a);
extern void Oam_ClearEffectAuxiliaryBuffer(void);

void Oam_QueueEffectBufferAndSwap(void)
{
    if (data_02128fac->f18 == 0) {
        return;
    }
    if (data_02128fac->fe == 0) {
        data_02128fac->f18 = 0;
    }
    TransferQueue_Push(0x12, data_02128fac->f0 << 3, data_02128fac->f4[data_02128fac->fc], data_02128fac->fd << 3);
    data_02128fac->fc++;
    if (data_02128fac->fc >= 2) {
        data_02128fac->fc = 0;
    }
    data_02128fac->fe = 0;
    Oam_ClearEffectBuffer(data_02128fac->fc);
    Oam_ClearEffectAuxiliaryBuffer();
}

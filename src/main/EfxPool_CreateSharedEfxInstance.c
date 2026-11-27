#include "types.h"

typedef struct {
    u8 pad[0xc];
    u32 w0c;
    u8 pad2[0x2c - 0x10];
    u32 w2c;
} Req;

extern u32 gEfxPoolSharedMagicResourceHandle[];
extern u8 gEfxPoolResourceHeapOverrideIds[];
extern u8 gEfxPoolSharedEfxAlphaFactor[];
extern void MI_CpuFill8(void *, u32, u32);
extern void EfxPool_CreateInstance(Req *);
extern void EfxElement_SetSceneActorCaptureEnabled(u32);

void EfxPool_CreateSharedEfxInstance(void)
{
    Req q;

    if (gEfxPoolSharedMagicResourceHandle[2] == 0) {
        return;
    }
    MI_CpuFill8(&q, 0, 0x30);
    q.w0c = gEfxPoolSharedMagicResourceHandle[2];
    gEfxPoolResourceHeapOverrideIds[0x7d] = 0x1f;
    q.w2c = (u32)gEfxPoolSharedEfxAlphaFactor;
    EfxPool_CreateInstance(&q);
    EfxElement_SetSceneActorCaptureEnabled(0);
}

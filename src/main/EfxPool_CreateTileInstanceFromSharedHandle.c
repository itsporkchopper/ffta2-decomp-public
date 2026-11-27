#include "types.h"

typedef struct {
    u8 b0;
    u8 pad1[3];
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
    u32 w14;
    u8 pad18[8];
    u8 b20;
    u8 b21;
    u8 pad22[0x30 - 0x22];
} Req;

extern u32 gEfxPoolSharedMagicResourceHandle;
extern u32 gEfxPoolSharedTileInitialByteStorage;
extern void MI_CpuFill8(void *, u32, u32);
extern void EfxPool_CreateInstance(Req *);

void EfxPool_CreateTileInstanceFromSharedHandle(u8 a, u8 b, u32 c, u32 d)
{
    Req q;

    MI_CpuFill8(&q, 0, 0x30);
    q.wc = gEfxPoolSharedMagicResourceHandle;
    q.b20 = a;
    q.b21 = b;
    q.w10 = c;
    q.w14 = d;
    q.w8 = 1;
    q.w4 = (u32)&gEfxPoolSharedTileInitialByteStorage;
    EfxPool_CreateInstance(&q);
}

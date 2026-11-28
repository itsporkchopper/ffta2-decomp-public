#include "types.h"

typedef struct {
    u8 primaryBattleSlot;
    u8 pad1[3];
    u32 initialData;
    u32 initialDataSize;
    u32 handle;
    u32 pad10[8];
} EfxPoolHandleInstanceRequestView;

extern void MI_CpuFill8(void *, u32, u32);
extern u32 EfxPool_CreateInstance(EfxPoolHandleInstanceRequestView *);

u32 EfxPool_CreateInstanceFromHandle(u32 handle)
{
    EfxPoolHandleInstanceRequestView request;

    MI_CpuFill8(&request, 0, 0x30);
    request.handle = handle;
    return EfxPool_CreateInstance(&request);
}

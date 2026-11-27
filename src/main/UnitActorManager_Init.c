#include "types.h"
typedef struct {
    u8 pad[0x25a4];
    u32 f25a4;
    u8 pad2[0x26ad - 0x25a8];
    u8 f26ad : 1;
    u8 pad3[2];
    u8 f26b0;
} A;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void UnitActorManager_Init(A *o, u32 v)
{
    MI_CpuFill8(o, 0, 0x26b4);
    o->f25a4 = v;
    o->f26ad = 1;
    o->f26b0 = 0x1f;
}

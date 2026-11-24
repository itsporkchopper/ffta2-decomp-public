#include "types.h"

typedef struct O { u8 pad[0xf7]; u8 f7; u8 f8; } O;
extern void MI_CpuFill8(void *p, u32 v, u32 n);

void EfxTransform_Init(O *transform, u8 a, u8 b)
{
    MI_CpuFill8(transform, 0, 0xfc);
    transform->f7 = a;
    transform->f8 = b;
}

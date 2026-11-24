#include "types.h"
typedef struct { u8 pad[8]; s32 cnt; s32 id; u8 pad2[0x18]; s32 f28b0; s32 f30; s32 f34; } E;
typedef struct { u8 pad[0x28]; u8 alpha; u8 flags; u8 pad2[6]; s32 scaleX; s32 scaleY; } F;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void ItemIconInstance_Init(void *renderer, F *instance, s32 iconKey)
{
    MI_CpuFill8(instance, 0, 0x38);
    *(s32 *)((u8 *)instance + 0xc) = iconKey;
    instance->scaleX = 0x1000;
    instance->scaleY = 0x1000;
    instance->alpha = 0x1f;
    instance->flags = 1;
    (*(s32 *)((u8 *)instance + 8))++;
}

#include "types.h"
typedef struct { u8 pad[8]; s32 cnt; s32 id; u8 pad2[0x18]; s32 f28b0; s32 f30; s32 f34; } E;
typedef struct { u8 pad[0x28]; u8 b28; u8 b29; u8 pad2[6]; s32 f30; s32 f34; } F;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void ItemIconInstance_Init(void *s, F *f, s32 id)
{
    MI_CpuFill8(f, 0, 0x38);
    *(s32 *)((u8 *)f + 0xc) = id;
    f->f30 = 0x1000;
    f->f34 = 0x1000;
    f->b28 = 0x1f;
    f->b29 = 1;
    (*(s32 *)((u8 *)f + 8))++;
}

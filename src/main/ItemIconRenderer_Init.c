#include "types.h"
typedef struct { u8 pad[8]; void *o; } T;
typedef struct { u8 pad[0x10c]; s32 f10c; T *f110; T *f114; } S;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern T *Task_Create(s32 a, void *fn, s32 b, s32 c);
extern void ItemIconRenderer_LoadTask(void *);
extern void ItemIconRenderer_DrawTask(void *);
void ItemIconRenderer_Init(S *s)
{
    MI_CpuFill8(s, 0, 0x118);
    s->f10c = -1;
    s->f114 = Task_Create(6, ItemIconRenderer_LoadTask, 0x1000, 0xa9);
    s->f114->o = s;
    s->f110 = Task_Create(6, ItemIconRenderer_DrawTask, 0, 0xb5);
    s->f110->o = s;
}

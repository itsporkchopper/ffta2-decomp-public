#include "types.h"
typedef struct { u8 pad[8]; void *renderer; } T;
typedef struct { u8 pad[0x10c]; s32 paletteAddress; T *drawTask; T *loadTask; } S;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern T *Task_Create(s32 heapId, void *entryPoint, s32 stackByteCount, s32 taskId);
extern void ItemIconRenderer_LoadTask(void *);
extern void ItemIconRenderer_DrawTask(void *);
void ItemIconRenderer_Init(S *renderer)
{
    MI_CpuFill8(renderer, 0, 0x118);
    renderer->paletteAddress = -1;
    renderer->loadTask = Task_Create(6, ItemIconRenderer_LoadTask, 0x1000, 0xa9);
    renderer->loadTask->renderer = renderer;
    renderer->drawTask = Task_Create(6, ItemIconRenderer_DrawTask, 0, 0xb5);
    renderer->drawTask->renderer = renderer;
}

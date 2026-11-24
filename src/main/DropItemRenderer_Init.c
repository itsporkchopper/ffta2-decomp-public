#include "types.h"
typedef struct { u8 pad[0xc93c]; s8 b; } G;
extern void MI_CpuFill8(void *a, s32 b, s32 c);
extern G *Battle_GetContext(void);
extern void *Task_Create(s32 a, void *fn, s32 b, s32 c);
extern void DropItemRenderer_LoadTask(void *);
void DropItemRenderer_Init(void *renderer)
{
    u8 *loadTask;
    MI_CpuFill8(renderer, 0, 0xf0);
    Battle_GetContext()->b++;
    loadTask = Task_Create(6, DropItemRenderer_LoadTask, 0x400, 0xa9);
    *(void **)(loadTask + 8) = renderer;
}

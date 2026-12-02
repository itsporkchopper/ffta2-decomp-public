#include "battle_context.h"
extern void MI_CpuFill8(void *a, s32 b, s32 c);
extern BattleContext *Battle_GetContext(void);
extern void *Task_Create(s32 heapId, void *entryPoint, s32 stackByteCount, s32 taskId);
extern void DropItemRenderer_LoadTask(void *);
void DropItemRenderer_Init(void *renderer)
{
    u8 *loadTask;
    MI_CpuFill8(renderer, 0, 0xf0);
    Battle_GetContext()->runtimeActivityCount++;
    loadTask = Task_Create(6, DropItemRenderer_LoadTask, 0x400, 0xa9);
    *(void **)(loadTask + 8) = renderer;
}

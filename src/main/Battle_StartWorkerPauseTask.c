#include "types.h"
extern u32 Task_Create(s32 a, void *b, s32 c, s32 d);
extern void Battle_PauseWorkerTasksTask(void);
extern u32 data_02129a8c;
void Battle_StartWorkerPauseTask(void)
{
    data_02129a8c = Task_Create(5, Battle_PauseWorkerTasksTask, 0x1000, 0xa3);
}

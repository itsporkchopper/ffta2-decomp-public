#include "types.h"
extern u32 Task_Create(s32 a, void *b, s32 c, s32 d);
extern void Battle_PauseWorkerTasksTask(void);
extern u32 gBattleWorkerPauseTask;
void Battle_StartWorkerPauseTask(void)
{
    gBattleWorkerPauseTask = Task_Create(5, Battle_PauseWorkerTasksTask, 0x1000, 0xa3);
}

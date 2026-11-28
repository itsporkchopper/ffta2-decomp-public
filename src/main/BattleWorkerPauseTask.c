#include "types.h"

extern u32 gBattleWorkerPauseTask;

extern u8 *Battle_GetContext(void);
extern BOOL Battle_IsRuntimeIdleOrSpriteRequestsPending(void);
extern s32 UnitActor_AreAllQueuesEmpty(void *p);
extern void Task_PauseById(s32 a);
typedef struct { u8 pad[0xc]; void (*cb)(s32); } M;
void Battle_PauseWorkerTasksTask(M *m)
{
    s32 r;
    for (;;) {
        m->cb(1);
        if (Battle_IsRuntimeIdleOrSpriteRequestsPending() == 0) continue;
        if (*(s32 *)(Battle_GetContext() + 0x3dd0) != 0) continue;
        if (*(s32 *)(Battle_GetContext() + 0x3dd0) != 0) continue;
        if (Battle_GetContext() == 0) r = 1;
        else r = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x9db8);
        if (r != 0) break;
    }
    Task_PauseById(0xa8);
    Task_PauseById(0xa9);
    Task_PauseById(0xaa);
    Task_PauseById(0xab);
    gBattleWorkerPauseTask = 0;
}

extern u32 Task_Create(s32 a, void *b, s32 c, s32 d);
void Battle_StartWorkerPauseTask(void)
{
    gBattleWorkerPauseTask = Task_Create(5, Battle_PauseWorkerTasksTask, 0x1000, 0xa3);
}

BOOL Battle_IsWorkerPauseTaskAbsent(void)
{
    return gBattleWorkerPauseTask == 0;
}

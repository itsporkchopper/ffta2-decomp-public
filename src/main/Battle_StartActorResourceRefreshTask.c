#include "types.h"
extern u32 Task_Create(u32, void *, u32, u32);
extern void Battle_RunActorResourceRefreshTask(u32);
extern u32 gBattleActorResourceRefreshTask;
void Battle_StartActorResourceRefreshTask(void)
{
    gBattleActorResourceRefreshTask = Task_Create(5, Battle_RunActorResourceRefreshTask, 0x1000, 0xa9);
}

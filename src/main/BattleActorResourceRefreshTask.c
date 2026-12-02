#include "battle_context.h"

extern u32 gBattleActorResourceRefreshTask;

extern BattleContext *Battle_GetContext(void);
extern void UnitActorManager_RefreshActorResources(void *, u32);
void Battle_RunActorResourceRefreshTask(u32 task)
{
    UnitActorManager_RefreshActorResources((u8 *)&Battle_GetContext()->actorManager, task);
    gBattleActorResourceRefreshTask = 0;
}

extern u32 Task_Create(u32, void *, u32, u32);
void Battle_StartActorResourceRefreshTask(void)
{
    gBattleActorResourceRefreshTask = Task_Create(5, Battle_RunActorResourceRefreshTask, 0x1000, 0xa9);
}

BOOL Battle_IsActorResourceRefreshTaskAbsent(void)
{
    return gBattleActorResourceRefreshTask == 0;
}

#include "types.h"

extern u32 gBattleActorResourceRefreshTask;

extern u8 *Battle_GetContext(void);
extern void UnitActorManager_RefreshActorResources(void *, u32);
void Battle_RunActorResourceRefreshTask(u32 a)
{
    UnitActorManager_RefreshActorResources(Battle_GetContext() + 0x1b8 + 0x9c00, a);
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

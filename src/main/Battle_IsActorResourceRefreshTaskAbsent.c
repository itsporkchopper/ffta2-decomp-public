#include "types.h"
extern u32 gBattleActorResourceRefreshTask;
BOOL Battle_IsActorResourceRefreshTaskAbsent(void)
{
    return gBattleActorResourceRefreshTask == 0;
}

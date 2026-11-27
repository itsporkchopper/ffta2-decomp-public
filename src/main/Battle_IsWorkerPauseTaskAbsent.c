#include "types.h"
extern u32 gBattleWorkerPauseTask;
BOOL Battle_IsWorkerPauseTaskAbsent(void)
{
    return gBattleWorkerPauseTask == 0;
}

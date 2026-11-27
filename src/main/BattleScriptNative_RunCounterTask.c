#include "types.h"
extern struct { s32 a, b; } gBattleScriptCounterTaskState;
void BattleScriptNative_RunCounterTask(void)
{
    gBattleScriptCounterTaskState.b++;
}

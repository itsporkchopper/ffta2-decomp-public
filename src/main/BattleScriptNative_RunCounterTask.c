#include "task.h"
extern struct { TaskRecord *task; u32 counter; } gBattleScriptCounterTaskState;
void BattleScriptNative_RunCounterTask(TaskRecord *task)
{
    gBattleScriptCounterTaskState.counter++;
}

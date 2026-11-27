#include "types.h"
typedef struct { u32 f0 : 1; } B;
extern B gBattleUnitAiScriptWorkerQueueHandleStorage;
extern u32 gBattleCurrentUnitAiRuntime;
void Battle_ResetUnitAiRuntimeState(void)
{
    gBattleCurrentUnitAiRuntime = 0;
    gBattleUnitAiScriptWorkerQueueHandleStorage.f0 = 0;
}

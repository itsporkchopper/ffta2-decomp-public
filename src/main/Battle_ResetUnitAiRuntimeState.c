#include "types.h"
typedef struct { u32 f0 : 1; } B;
extern B gBattleUnitAiScriptWorkerQueueHandleStorage;
extern u32 data_02131168;
void Battle_ResetUnitAiRuntimeState(void)
{
    data_02131168 = 0;
    gBattleUnitAiScriptWorkerQueueHandleStorage.f0 = 0;
}

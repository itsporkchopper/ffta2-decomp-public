#include "types.h"
extern struct { u8 p[0xa]; u16 f; } *gBattleCurrentUnitAiRuntime;
s32 Battle_IsUnitAiScriptWorkerPending(void)
{
    if (gBattleCurrentUnitAiRuntime == 0) return 0;
    return (gBattleCurrentUnitAiRuntime->f & 2) == 0;
}

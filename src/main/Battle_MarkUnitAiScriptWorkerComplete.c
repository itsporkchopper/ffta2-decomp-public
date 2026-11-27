#include "types.h"
extern struct { u8 p[0xa]; u16 f; } *gBattleCurrentUnitAiRuntime;
void Battle_MarkUnitAiScriptWorkerComplete(void)
{
    gBattleCurrentUnitAiRuntime->f |= 2;
}

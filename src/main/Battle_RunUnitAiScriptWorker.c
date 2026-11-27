#include "types.h"
extern struct { u8 p[0x1c]; u32 f; } *gBattleCurrentUnitAiRuntime;
extern void Battle_InitializeAndRunUnitAiScript();
extern void Thread_CallWithTemporaryStack(void *fn, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
void Battle_RunUnitAiScriptWorker(u32 a)
{
    Thread_CallWithTemporaryStack(Battle_InitializeAndRunUnitAiScript, gBattleCurrentUnitAiRuntime->f, 0x1700, a, 0, 0, 0);
}

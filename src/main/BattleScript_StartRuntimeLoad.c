#include "battle_context.h"
typedef struct { u32 f0, f4; void *f8; u32 fc; } O;
typedef struct { u8 pad[8]; O *argument; } Task;
extern BattleContext *Battle_GetContext(void);
extern void MI_CpuFill8(void *, u32, u32);
extern Task *Task_Create(u32, void *, u32, u32);
extern void BattleScript_LoadRuntimeTask(void);
typedef struct { u32 f0, programIndex; Task *loadTask; } BattleScriptRuntimeView;
void BattleScript_StartRuntimeLoad(BattleScriptRuntimeView *scriptRuntime, u32 programIndex){ BattleContext *battleContext = Battle_GetContext(); s32 activityCount = battleContext->runtimeActivityCount;
 battleContext->runtimeActivityCount = activityCount + 1; MI_CpuFill8(scriptRuntime, 0, 0x10); scriptRuntime->programIndex = programIndex;
 scriptRuntime->loadTask = Task_Create(0xc, BattleScript_LoadRuntimeTask, 0x400, 0xa9); scriptRuntime->loadTask->argument = (O*)scriptRuntime; }
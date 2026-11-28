#include "types.h"
typedef struct { u8 pad[4]; s32 f4; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
extern struct { u32 f0; u32 f4; } gBattleScriptCounterTaskState;
extern void Task_Resume(void);
extern u32 Task_Create(s32, void *, s32, s32);
extern void BattleScriptNative_RunCounterTask(void);
s32 BattleScriptNative_StartCounterTask(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    if (vmView->f2d0->f4 != 0) {
        Task_Resume();
        gBattleScriptCounterTaskState.f4 = 0;
        gBattleScriptCounterTaskState.f0 = Task_Create(6, (void *)BattleScriptNative_RunCounterTask, 0, 0xa9);
    }
    return 2;
}

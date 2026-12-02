#include "battle_context.h"
#include "script_vm.h"
extern const char gScriptBuiltinRunEventQueueAndWaitForSceneRequestArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern void UnitActorManager_ClearUnitFlagRenderModes(u8 *p);
extern void Battle_DisableCursorHeightWindow(void);
extern void EventScript_RequestQueueStart(void);
extern s32 EventScript_IsQueueActive(void);
extern s32 EventScript_GetPendingSceneRequest(void);
extern void Battle_EnableCursorHeightWindow(void);
s32 ScriptBuiltin_RunEventQueueAndWaitForSceneRequest(void *vm, u32 functionId)
{
    s32 a;
    s32 restoreCursorHeightWindow, t;
    ScriptVm_ReadArguments(vm, gScriptBuiltinRunEventQueueAndWaitForSceneRequestArgumentFormat, &a);
    switch (a) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        UnitActorManager_ClearUnitFlagRenderModes((u8 *)&Battle_GetContext()->actorManager);
        restoreCursorHeightWindow = (Battle_GetContext()->battleFlags & 2) != 0;
        Battle_DisableCursorHeightWindow();
        EventScript_RequestQueueStart();
        t = 1;
    w1:
        if (EventScript_IsQueueActive() != 0) {
            Battle_GetContext()->task->yield(t);
            goto w1;
        }
        t = 1;
    w2:
        if (EventScript_GetPendingSceneRequest() != 2) {
            Battle_GetContext()->task->yield(t);
            goto w2;
        }
        if (restoreCursorHeightWindow != 0) Battle_EnableCursorHeightWindow();
        break;
    }
    return 2;
}

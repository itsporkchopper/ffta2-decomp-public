#include "battle_context.h"
#include "script_vm.h"
extern const char gScriptBuiltinRequestUnitStripVisibilityAndWaitArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern s32 MenuGraphics_BeginUnitStripExit(void);
extern s32 MenuGraphics_InitializeCollectedUnitStrip(void);
extern void UnitSelection_WaitUntilIdle(u32 self);
extern void EventScript_SetSceneMode(s32 sceneMode);
s32 ScriptBuiltin_RequestUnitStripVisibilityAndWait(void *self, u32 functionId)
{
    s32 visible;
    s32 t;
    ScriptVm_ReadArguments(self, gScriptBuiltinRequestUnitStripVisibilityAndWaitArgumentFormat, &visible);
    t = 1;
    if (visible == 0) {
    w:
        if (MenuGraphics_BeginUnitStripExit() == 0) {
            Battle_GetContext()->task->yield(t);
            goto w;
        }
        UnitSelection_WaitUntilIdle((u32)Battle_GetContext()->task);
        EventScript_SetSceneMode(0);
    } else {
    w2:
        if (MenuGraphics_InitializeCollectedUnitStrip() == 0) {
            Battle_GetContext()->task->yield(t);
            goto w2;
        }
    }
    return 2;
}

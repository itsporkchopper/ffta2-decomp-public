#include "event_script_opcode.h"
typedef struct { u32 pad : 9; s32 t : 1; u32 f : 1; } B;
extern s32 Scene_HasRuntimeTasks(void);
extern void EventScript_ResetSceneLocalVariablesAndFlags(void);
extern void EventScript_ResetSavedSceneRuntimeState(void);
extern B *SaveData_GetSecondaryBlockThunk(void);
extern s32 EventScript_GetSkipSceneLocalResetFlag(void);
extern void EventScript_GetSceneResourceEntryId(void);
extern void EventScript_SetSavedSceneResourceEntryId(void);
extern void EventScript_SetBattleMenuHelpResumeFlag(u32);
extern void EventScript_SetSkipSceneLocalResetFlag(u32);
extern void EventScript_SetTransitionResourceEntryId(u32);
extern void EventScript_SetTransitionQueuedScriptId(u32);
extern void EventScript_SetOverlayLoadHandshakeState(u32);
extern void Scene_GetSubmode(void);
extern void Scene_StartRuntimeTasks(void);
extern void EventScript_SetPendingSceneResourceEntryId(u32);
extern void EventScript_SetSceneCheckResult(u32);
s32 EventScript_OpStartSceneRuntime(EventScriptContext *scriptContext, u8 *command)
{
    if (Scene_HasRuntimeTasks() != 0) {
        EventScript_ResetSceneLocalVariablesAndFlags();
        EventScript_ResetSavedSceneRuntimeState();
        return 0x10;
    }
    if (SaveData_GetSecondaryBlockThunk()->t == 0) {
        s32 v = command[2] != 0;
        SaveData_GetSecondaryBlockThunk()->f = v;
    }
    if (SaveData_GetSecondaryBlockThunk()->t == 0) {
        if (EventScript_GetSkipSceneLocalResetFlag() == 0) EventScript_ResetSceneLocalVariablesAndFlags();
        EventScript_GetSceneResourceEntryId();
        EventScript_SetSavedSceneResourceEntryId();
    }
    EventScript_SetBattleMenuHelpResumeFlag(0);
    EventScript_SetSkipSceneLocalResetFlag(0);
    EventScript_SetTransitionResourceEntryId(0);
    EventScript_SetTransitionQueuedScriptId(0);
    EventScript_SetOverlayLoadHandshakeState(0);
    Scene_GetSubmode();
    Scene_StartRuntimeTasks();
    EventScript_SetPendingSceneResourceEntryId(0xffff);
    EventScript_SetSceneCheckResult(0);
    return 0x19;
}

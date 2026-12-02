#include "event_script_opcode.h"
#include "save_data.h"
extern s32 Scene_HasRuntimeTasks(void);
extern void EventScript_ResetSceneLocalVariablesAndFlags(void);
extern void EventScript_ResetSavedSceneRuntimeState(void);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern s32 EventScript_GetSkipSceneLocalResetFlag(void);
extern u16 EventScript_GetSceneResourceEntryId(void);
extern void EventScript_SetSavedSceneResourceEntryId(u16 entryId);
extern void EventScript_SetBattleMenuHelpResumeFlag(u32);
extern void EventScript_SetSkipSceneLocalResetFlag(u32);
extern void EventScript_SetTransitionResourceEntryId(u32);
extern void EventScript_SetTransitionQueuedScriptId(u32);
extern void EventScript_SetOverlayLoadHandshakeState(u32);
extern u16 Scene_GetSubmode(void);
extern void Scene_StartRuntimeTasks(s32 m);
extern void EventScript_SetPendingSceneResourceEntryId(u32);
extern void EventScript_SetSceneCheckResult(u32);
s32 EventScript_OpStartSceneRuntime(EventScriptContext *scriptContext, u8 *command)
{
    if (Scene_HasRuntimeTasks() != 0) {
        EventScript_ResetSceneLocalVariablesAndFlags();
        EventScript_ResetSavedSceneRuntimeState();
        return 0x10;
    }
    if (SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState == 0) {
        s32 commandFlag = command[2] != 0;
        SaveData_GetSecondaryBlockThunk()->controlFlags.bit10 = commandFlag;
    }
    if (SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState == 0) {
        if (EventScript_GetSkipSceneLocalResetFlag() == 0) EventScript_ResetSceneLocalVariablesAndFlags();
        EventScript_SetSavedSceneResourceEntryId(
            EventScript_GetSceneResourceEntryId());
    }
    EventScript_SetBattleMenuHelpResumeFlag(0);
    EventScript_SetSkipSceneLocalResetFlag(0);
    EventScript_SetTransitionResourceEntryId(0);
    EventScript_SetTransitionQueuedScriptId(0);
    EventScript_SetOverlayLoadHandshakeState(0);
    Scene_StartRuntimeTasks(Scene_GetSubmode());
    EventScript_SetPendingSceneResourceEntryId(0xffff);
    EventScript_SetSceneCheckResult(0);
    return 0x19;
}

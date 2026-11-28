#include "event_script_opcode.h"
extern u32 EventScript_GetSceneResourceEntryId(void);
extern u8 *SaveData_GetSecondaryBlockThunk(void);
extern s32 Scene_GetCurrentId(void);
extern s32 EventScript_GetSceneActionMode(void);
extern void EventScript_ApplySceneFlagChecks(void);
extern s32 EventScript_GetSceneCheckResult(void);
extern void MenuWidget_ApplyEntryGroupResult(u32 a, u8 *b, s32 c);
s32 EventScript_OpApplyEntryGroupResult(EventScriptContext *context, u8 *command) {
    u32 a = EventScript_GetSceneResourceEntryId();
    u8 *b = SaveData_GetSecondaryBlockThunk();
    if (a != 0) {
        if (Scene_GetCurrentId() == 4 && EventScript_GetSceneActionMode() == 4) EventScript_ApplySceneFlagChecks();
        MenuWidget_ApplyEntryGroupResult(a, b + 0x13a0, EventScript_GetSceneCheckResult() == 1);
    }
    return 0x10;
}

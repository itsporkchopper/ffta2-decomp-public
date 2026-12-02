#include "event_script_opcode.h"
#include "save_data.h"
extern u16 EventScript_GetSceneResourceEntryId(void);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern s32 Scene_GetCurrentId(void);
extern s32 EventScript_GetSceneActionMode(void);
extern void EventScript_ApplySceneFlagChecks(void);
extern s32 EventScript_GetSceneCheckResult(void);
extern void MenuWidget_ApplyEntryGroupResult(u32 entryId, SaveSceneEntryParameters *list, s32 flag);
s32 EventScript_OpApplyEntryGroupResult(EventScriptContext *context, u8 *command) {
    u32 entryId = EventScript_GetSceneResourceEntryId();
    SaveSecondaryBlock *secondarySaveBlock = SaveData_GetSecondaryBlockThunk();
    if (entryId != 0) {
        if (Scene_GetCurrentId() == 4 && EventScript_GetSceneActionMode() == 4) EventScript_ApplySceneFlagChecks();
        MenuWidget_ApplyEntryGroupResult(entryId, &secondarySaveBlock->sceneEntryParameters, EventScript_GetSceneCheckResult() == 1);
    }
    return 0x10;
}

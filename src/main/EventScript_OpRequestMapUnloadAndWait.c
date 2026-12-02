#include "event_script_opcode.h"
#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void EventScript_SetSceneTransitionState(s32 sceneTransitionState);
extern void EfxAux_ReleaseSavedPlaybackNodes(s32 preserveSavedRecords);
extern void SaveData_ClearTileFlagGridUnlessPreserved(s32 preserved);
s32 EventScript_OpRequestMapUnloadAndWait(EventScriptContext *context, u8 *command)
{
    EventScript_SetSceneTransitionState(4);
    EfxAux_ReleaseSavedPlaybackNodes(SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState);
    SaveData_ClearTileFlagGridUnlessPreserved(SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState);
    return 0x1a;
}

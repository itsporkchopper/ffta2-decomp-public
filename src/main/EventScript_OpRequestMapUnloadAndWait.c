#include "event_script_opcode.h"
typedef struct { u32 pad : 9; s32 f : 1; } B;
extern B *SaveData_GetSecondaryBlockThunk(void);
extern void EventScript_SetSceneTransitionState(s32 a);
extern void EfxAux_ReleaseSavedPlaybackNodes(s32 a);
extern void SaveData_ClearTileFlagGridUnlessPreserved(s32 a);
s32 EventScript_OpRequestMapUnloadAndWait(EventScriptContext *context, u8 *command)
{
    EventScript_SetSceneTransitionState(4);
    EfxAux_ReleaseSavedPlaybackNodes(SaveData_GetSecondaryBlockThunk()->f);
    SaveData_ClearTileFlagGridUnlessPreserved(SaveData_GetSecondaryBlockThunk()->f);
    return 0x1a;
}

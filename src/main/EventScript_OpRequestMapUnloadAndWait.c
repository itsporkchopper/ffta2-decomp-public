#include "types.h"
typedef struct { u32 pad : 9; s32 f : 1; } B;
extern B *func_020bca7c(void);
extern void EventScript_SetSceneTransitionState(s32 a);
extern void EfxAux_ReleaseSavedPlaybackNodes(s32 a);
extern void SaveData_ClearTileFlagGridUnlessPreserved(s32 a);
s32 EventScript_OpRequestMapUnloadAndWait(void)
{
    EventScript_SetSceneTransitionState(4);
    EfxAux_ReleaseSavedPlaybackNodes(func_020bca7c()->f);
    SaveData_ClearTileFlagGridUnlessPreserved(func_020bca7c()->f);
    return 0x1a;
}

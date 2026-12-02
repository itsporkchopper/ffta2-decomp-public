#include "event_script_context.h"
typedef struct {
    u32 firstFrameIndex : 8;
    u32 lastFrameIndex : 8;
    u32 playbackState : 2;
    u32 loopEnabled : 1;
    u32 pad1 : 1;
    u32 stateSaved : 1;
} MapSavedTextureAnimationState;
extern void Map_SetTextureAnimationLoopEnabled(u32 animationId, u32 loopEnabled);
extern void Map_StartTextureAnimationRange(u32 animationId, s32 firstFrameIndex, s32 lastFrameIndex);
extern MapSavedTextureAnimationState *Map_GetSavedAnimationStateByIndex(u32 i);
extern s32 Map_IsTextureAnimationLooping(u32 animationId);
extern s32 Map_IsTextureAnimationDoneOrMissing(u32 animationId);
s32 EventScript_OpStartMapTextureAnimation(EventScriptContext *opcodeContext, u8 *command) {
    u32 id = command[2];
    s32 firstFrameIndex = (s8)command[3];
    s32 lastFrameIndex = (s8)command[4];
    MapSavedTextureAnimationState *savedState;
    Map_SetTextureAnimationLoopEnabled(id, command[5] != 0);
    Map_StartTextureAnimationRange(id, firstFrameIndex, lastFrameIndex);
    savedState = Map_GetSavedAnimationStateByIndex(id);
    savedState->loopEnabled = (command[5] != 0);
    savedState->firstFrameIndex = firstFrameIndex;
    savedState->lastFrameIndex = lastFrameIndex;
    savedState->playbackState = 1;
    savedState->stateSaved = 1;
    if (Map_IsTextureAnimationLooping(id) != 0 || Map_IsTextureAnimationDoneOrMissing(id) != 0) return 0x10;
    opcodeContext->waitByte = id;
    return 0x1b;
}

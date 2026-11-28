#include "event_script_opcode.h"
typedef struct {
    u32 lo : 8;
    u32 mid : 8;
    u32 a : 2;
    u32 f18 : 1;
    u32 pad1 : 1;
    u32 f20 : 1;
} W;
extern void Map_SetTextureAnimationLoopEnabled(u32 a, u32 b);
extern void Map_StartTextureAnimationRange(u32 a, s32 b, s32 c);
extern W *Map_GetSavedAnimationStateByIndex(u32 a);
extern s32 Map_IsTextureAnimationLooping(u32 a);
extern s32 Map_IsTextureAnimationDoneOrMissing(u32 a);
s32 EventScript_OpStartMapTextureAnimation(EventScriptContext *opcodeContext, u8 *command) {
    u8 *self = (u8 *)opcodeContext;
    u32 id = command[2];
    s32 b = (s8)command[3];
    s32 c = (s8)command[4];
    W *w;
    Map_SetTextureAnimationLoopEnabled(id, command[5] != 0);
    Map_StartTextureAnimationRange(id, b, c);
    w = Map_GetSavedAnimationStateByIndex(id);
    w->f18 = (command[5] != 0);
    w->lo = b;
    w->mid = c;
    w->a = 1;
    w->f20 = 1;
    if (Map_IsTextureAnimationLooping(id) != 0 || Map_IsTextureAnimationDoneOrMissing(id) != 0) return 0x10;
    self[0xc] = id;
    return 0x1b;
}

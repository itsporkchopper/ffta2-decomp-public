#include "event_script_opcode.h"
extern s32 Unit_ResolveSelector(u32 a);
extern s32 EventScript_QueueUnitAnimation(s32 a, u16 b, s32 c, s32 d, s32 e, s32 f);
extern s32 Unit_GetProperty(s32 a, s32 b);
static inline s32 z(s32 a) { return Unit_GetProperty(a, 6) == 0; }
s32 EventScript_OpPlayUnitAnimationWithLayerPalettes(EventScriptContext *opcodeContext, u8 *command) {
    u8 *self = (u8 *)opcodeContext;
    s32 b5 = command[5];
    s32 r = Unit_ResolveSelector(command[2]);
    { u8 c = (b5 >> 1) & 0x1f; u8 d = b5 & 1; r = EventScript_QueueUnitAnimation(r, command[3] | (command[4] << 8), c, d, 1, 0); }
    if (z(r)) return 0x10;
    *(s32 *)(self + 8) = r;
    return 0x1c;
}

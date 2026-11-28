#include "event_script_opcode.h"
extern s32 Unit_ResolveSelector(u32 a);
extern s32 EventScript_QueueUnitAnimation(s32 a, u16 b, s32 c, s32 d, s32 e, s32 f);
s32 EventScript_OpPlayUnitAnimation(EventScriptContext *opcodeContext, u8 *command) {
    u8 *scriptView = (u8 *)opcodeContext;
    s32 flag;
    u8 * pp;
    u8 * ss;
    s32 b5;
    s32 r;
    pp = command; b5 = pp[5]; ss = scriptView;
    flag = (b5 >> 7) & 1;
    r = Unit_ResolveSelector(pp[2]);
    { u8 c = (b5 >> 1) & 0x1f; u8 d = b5 & 1; r = EventScript_QueueUnitAnimation(r, pp[3] | (pp[4] << 8), c, d, 0, 0); }
    if (r == 0) return 0x10;
    if (flag != 0) return 0x10;
    *(s32 *)(ss + 8) = r;
    return 0x1c;
}

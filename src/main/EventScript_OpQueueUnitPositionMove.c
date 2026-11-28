#include "event_script_opcode.h"
extern s32 EventScript_QueueUnitPositionMove(u32 a, s32 b, s32 c, s16 d, s16 e, s16 f, s32 g);
s32 EventScript_OpQueueUnitPositionMove(EventScriptContext *opcodeContext, u8 *p) {
    u8 *self = (u8 *)opcodeContext;
    s32 b7 = p[7];
    s32 r = EventScript_QueueUnitPositionMove(p[2], b7 & 1 ? 1 : 0, (b7 >> 1) & 1 ? 1 : 0, p[3] | (p[4] << 8), p[5] | (p[6] << 8), p[8] | (p[9] << 8), (b7 >> 2) & 1 ? 1 : 0);
    if (r == 0) return 0x10;
    *(s32 *)(self + 8) = r;
    self[0xc] = 1;
    return 0x1c;
}

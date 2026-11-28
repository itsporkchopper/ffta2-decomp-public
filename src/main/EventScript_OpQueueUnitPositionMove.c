#include "event_script_opcode.h"
extern s32 EventScript_QueueUnitPositionMove(u32 a, s32 b, s32 c, s16 d, s16 e, s16 f, s32 g);
s32 EventScript_OpQueueUnitPositionMove(EventScriptContext *opcodeContext, u8 *command) {
    u8 *self = (u8 *)opcodeContext;
    s32 b7 = command[7];
    s32 r = EventScript_QueueUnitPositionMove(command[2], b7 & 1 ? 1 : 0, (b7 >> 1) & 1 ? 1 : 0, command[3] | (command[4] << 8), command[5] | (command[6] << 8), command[8] | (command[9] << 8), (b7 >> 2) & 1 ? 1 : 0);
    if (r == 0) return 0x10;
    *(s32 *)(self + 8) = r;
    self[0xc] = 1;
    return 0x1c;
}

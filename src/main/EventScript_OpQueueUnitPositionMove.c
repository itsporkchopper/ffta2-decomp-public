#include "event_script_context.h"
extern s32 EventScript_QueueUnitPositionMove(u32 selector, s32 durationFromDistance, s32 useTileCoordinates, s16 n, s16 e, s16 f, s32 last);
s32 EventScript_OpQueueUnitPositionMove(EventScriptContext *opcodeContext, u8 *command) {
    s32 moveOptions = command[7];
    s32 unit = EventScript_QueueUnitPositionMove(command[2], moveOptions & 1 ? 1 : 0, (moveOptions >> 1) & 1 ? 1 : 0, command[3] | (command[4] << 8), command[5] | (command[6] << 8), command[8] | (command[9] << 8), (moveOptions >> 2) & 1 ? 1 : 0);
    if (unit == 0) return 0x10;
    opcodeContext->waitValue = unit;
    opcodeContext->waitByte = 1;
    return 0x1c;
}

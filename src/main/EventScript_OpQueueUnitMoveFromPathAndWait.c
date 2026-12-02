#include "event_script_context.h"
extern void Battle_SetActorPaletteTintMode(u32);
#pragma opt_common_subs off
s32 EventScript_OpQueueUnitMoveFromPathAndWait(EventScriptContext *opcodeContext, u8 *command)
{
    s8 t;
    s32 unit;
    t = command[4] & 0x1f;
    Battle_SetActorPaletteTintMode(1);
    { s32 removeFlaggedTilePoints, reverseOrder, c; removeFlaggedTilePoints = ((command[3] >> 6) & 1) ? 1 : 0; reverseOrder = ((command[4] >> 5) & 1) ? 1 : 0; c = ((command[3] >> 5) & 1) ? 1 : 0; unit = EventScript_QueueUnitMoveFromPath(&opcodeContext->pathPoints, command[2], (u8)(command[3] & 0x1f), t, c, reverseOrder, removeFlaggedTilePoints); }
    if (unit == 0) return 0x10;
    opcodeContext->waitValue = unit;
    return 0x1d;
}

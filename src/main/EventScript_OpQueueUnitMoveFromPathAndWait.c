#include "event_script_opcode.h"
extern void Battle_SetActorPaletteTintMode(u32);
extern s32 EventScript_QueueUnitMoveFromPath(u8 *a, u32 b, u8 c, s8 d, s32 e, s32 f, s32 g);
#pragma opt_common_subs off
s32 EventScript_OpQueueUnitMoveFromPathAndWait(EventScriptContext *opcodeContext, u8 *command)
{
    u8 *scriptView = (u8 *)opcodeContext;
    s8 t;
    s32 r;
    t = command[4] & 0x1f;
    Battle_SetActorPaletteTintMode(1);
    { s32 a, b, c; a = ((command[3] >> 6) & 1) ? 1 : 0; b = ((command[4] >> 5) & 1) ? 1 : 0; c = ((command[3] >> 5) & 1) ? 1 : 0; r = EventScript_QueueUnitMoveFromPath(scriptView + 0x20, command[2], command[3] & 0x1f, t, c, b, a); }
    if (r == 0) return 0x10;
    *(s32 *)(scriptView + 8) = r;
    return 0x1d;
}

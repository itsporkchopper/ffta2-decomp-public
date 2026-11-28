#include "event_script_opcode.h"
extern void Battle_SetActorPaletteTintMode(u32 a);
extern void EventPath_Concatenate(u8 a, u8 b, u8 c);
extern s32 EventScript_QueueUnitMoveFromPath(u8 *a, u32 b, u8 c, s8 d, s32 e, s32 f, s32 g);
#pragma opt_common_subs off
s32 EventScript_OpConcatenatePathsAndQueueUnitMove(EventScriptContext *opcodeContext, u8 *command) {
    u8 *self = (u8 *)opcodeContext;
    s8 hi;
    s32 k;
    s8 t;
    s8 lo;
    s8 c;
    s32 r;
    u8 h2;
    u8 l2;
    u32 t2;
    h2 = (command[3] >> 4) & 0xf;
    l2 = command[3] & 0xf;
    t2 = command[4] & 0x1f;
    t = t2;
    lo = l2;
    hi = h2;
    c = 0x10;
    if (lo == hi) c = lo;
    Battle_SetActorPaletteTintMode(1);
    if (lo < hi) {
        EventPath_Concatenate(c, lo, (s8)(lo + 1));
        lo += 2;
        k = c;
        goto c1;
    b1:
        EventPath_Concatenate(k, k, lo);
        lo++;
    c1:
        if (lo <= hi) goto b1;
    } else if (lo > hi) {
        EventPath_Concatenate(c, lo, (s8)(lo - 1));
        lo -= 2;
        k = c;
        goto c2;
    b2:
        EventPath_Concatenate(k, k, lo);
        lo--;
    c2:
        if (lo >= hi) goto b2;
    }
    { s32 g, e; g = ((command[4] >> 6) & 1) ? 1 : 0; e = ((command[4] >> 5) & 1) ? 1 : 0; r = EventScript_QueueUnitMoveFromPath(self + 0x20, command[2], c, t, e, 0, g); }
    if (r == 0) return 0x10;
    *(s32 *)(self + 8) = r;
    return 0x1d;
}

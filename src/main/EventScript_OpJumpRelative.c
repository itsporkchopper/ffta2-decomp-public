#include "event_script_opcode.h"
s32 EventScript_OpJumpRelative(EventScriptContext *opcodeContext, u8 *p)
{
    u32 *o = (u32 *)opcodeContext;
    s32 v = p[2] | (p[3] << 8) | (p[4] << 16) | (p[5] << 24);
    o[4] += (s16)v;
    return 0x10;
}

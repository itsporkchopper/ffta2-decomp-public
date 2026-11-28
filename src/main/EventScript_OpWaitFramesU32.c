#include "event_script_opcode.h"
s32 EventScript_OpWaitFramesU32(EventScriptContext *opcodeContext, u8 *p) {
    u32 *o = (u32 *)opcodeContext;
    o[2] = p[2] | (p[3] << 8) | (p[4] << 16) | (p[5] << 24); return 0x12; }

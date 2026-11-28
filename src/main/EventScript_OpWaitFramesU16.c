#include "event_script_opcode.h"
s32 EventScript_OpWaitFramesU16(EventScriptContext *opcodeContext, u8 *p) {
    u32 *o = (u32 *)opcodeContext;
    o[2] = p[2] | (p[3] << 8); return 0x12; }

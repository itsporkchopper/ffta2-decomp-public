#include "event_script_opcode.h"
extern u32 EventScript_GetResult(void);
extern s32 EventScript_TestIntegerComparison(u32 h, u32 a, u32 b);
s32 EventScript_OpBranchOnValueComparison(EventScriptContext *opcodeContext, u8 *p) {
    u8 *self = (u8 *)opcodeContext;
    u32 h = EventScript_GetResult();
    if (EventScript_TestIntegerComparison(h, p[2] | (p[3] << 8) | (p[4] << 16) | (p[5] << 24), p[6]) != 0) {
        *(s32 *)(self + 0x10) += (s16)(p[7] | (p[8] << 8));
    }
    return 0x10;
}

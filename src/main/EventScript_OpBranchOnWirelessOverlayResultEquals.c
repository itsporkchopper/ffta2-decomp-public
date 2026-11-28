#include "event_script_opcode.h"
extern u32 EventScript_GetWirelessOverlayResult(void);
s32 EventScript_OpBranchOnWirelessOverlayResultEquals(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    u32 v = cmd[2] | (cmd[3] << 8) | (cmd[4] << 16) | (cmd[5] << 24);
    if (v == EventScript_GetWirelessOverlayResult()) {
        *(s32 *)(self + 0x10) += (s16)(cmd[6] | (cmd[7] << 8));
    }
    return 0x10;
}

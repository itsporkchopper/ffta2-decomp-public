#include "event_script_context.h"
extern u32 EventScript_GetWirelessOverlayResult(void);
s32 EventScript_OpBranchOnWirelessOverlayResultEquals(EventScriptContext *opcodeContext, u8 *cmd) {
    u32 expectedResult = cmd[2] | (cmd[3] << 8) | (cmd[4] << 16) | (cmd[5] << 24);
    if (expectedResult == EventScript_GetWirelessOverlayResult()) {
        opcodeContext->commandOffset += (s16)(cmd[6] | (cmd[7] << 8));
    }
    return 0x10;
}

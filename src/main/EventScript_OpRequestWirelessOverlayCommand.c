#include "event_script_opcode.h"
extern void Wireless_RequestOverlayCommand(u32 command);
extern void EventScript_SetWirelessOverlayResult(s32 wirelessOverlayResult);
s32 EventScript_OpRequestWirelessOverlayCommand(EventScriptContext *self, u8 *cmd) {
    Wireless_RequestOverlayCommand(cmd[2] | (cmd[3] << 8) | (cmd[4] << 16) | (cmd[5] << 24));
    EventScript_SetWirelessOverlayResult(0);
    return 0x10;
}

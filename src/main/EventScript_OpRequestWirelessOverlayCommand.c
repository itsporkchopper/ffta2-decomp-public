#include "types.h"
extern void Wireless_RequestOverlayCommand(u32 a);
extern void func_02091a7c(s32 a);
s32 EventScript_OpRequestWirelessOverlayCommand(u8 *self, u8 *cmd) {
    Wireless_RequestOverlayCommand(cmd[2] | (cmd[3] << 8) | (cmd[4] << 16) | (cmd[5] << 24));
    func_02091a7c(0);
    return 0x10;
}

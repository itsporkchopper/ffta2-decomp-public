#include "event_script_opcode.h"
extern void Graphics_ConfigureFullscreenOverlay(u32 a, u32 b, u32 c);
#pragma opt_propagation off
s32 EventScript_OpConfigureFullscreenOverlay(EventScriptContext *scriptContext, u8 *command) {
    s32 v = command[2]; u8 hi; u32 z = 0; u32 k = 0x4650; u32 x;
    hi = (v >> 4) & 0xf;
    x = v & 0xf;
    if (hi != 0) k = (u32)z;
    Graphics_ConfigureFullscreenOverlay((u32)z + x, k, x);
    return 0x10;
}
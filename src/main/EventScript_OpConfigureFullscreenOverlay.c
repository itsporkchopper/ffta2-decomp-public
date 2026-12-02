#include "event_script_opcode.h"
extern void Graphics_ConfigureFullscreenOverlay(u32 overlayMode, u32 overlayDepthOffset, u32 c);
#pragma opt_propagation off
s32 EventScript_OpConfigureFullscreenOverlay(EventScriptContext *scriptContext, u8 *command) {
    s32 v = command[2]; u8 hi; u32 z = 0; u32 overlayDepthOffset = 0x4650; u32 overlayMode;
    hi = (v >> 4) & 0xf;
    overlayMode = v & 0xf;
    if (hi != 0) overlayDepthOffset = (u32)z;
    Graphics_ConfigureFullscreenOverlay((u32)z + overlayMode, overlayDepthOffset, overlayMode);
    return 0x10;
}
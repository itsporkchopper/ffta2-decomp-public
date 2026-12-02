#include "event_script_context.h"
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void Graphics_ConfigureScreenFadeFromDescriptor(void *descriptor);
extern s32 Graphics_QueryScreenFadeComplete(s32 screenSelection);
#pragma opt_lifetimes off
#pragma opt_propagation off

s32 EventScript_OpConfigureAndWaitScreenFade(EventScriptContext *opcodeContext, u8 *command)
{
    struct { u32 screenMask, mode; u8 targetPercent; u8 pad; u16 frameCount; u32 e; } fadeDescriptor;
    u32 mode;    u8 screenMask;    u32 frameCount;    u32 targetPercent;    s32 screenMaskAndMode;

    screenMaskAndMode = command[2];
    frameCount = command[3];
    targetPercent = command[4];
    screenMask = (screenMaskAndMode >> 4) & 0xf;
    mode = screenMaskAndMode & 0xf;
    MI_CpuFill8(&fadeDescriptor, 0, 0x10);
    fadeDescriptor.screenMask = screenMask;
    fadeDescriptor.mode = mode;
    fadeDescriptor.targetPercent = targetPercent;
    fadeDescriptor.frameCount = frameCount;
    Graphics_ConfigureScreenFadeFromDescriptor(&fadeDescriptor);
    if (Graphics_QueryScreenFadeComplete(screenMask) != 0) return 0x10;
    opcodeContext->waitPredicate = Graphics_QueryScreenFadeComplete;
    opcodeContext->waitValue = screenMask;
    return 0x16;
}

#include "event_script_context.h"
typedef struct { s32 mode; u8 transformPercent; u8 pad; u16 stepCountMinusOne; } ScenePaletteTransformParameters;
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern s32 Graphics_ConfigureScenePaletteTransform(ScenePaletteTransformParameters *parametersInput);
extern s32 Graphics_IsPaletteTransformComplete(void);
extern void Graphics_ReleasePaletteTransformBuffers(void);
s32 EventScript_OpSetPaletteTransform(EventScriptContext *opcodeContext, u8 *command) {
    ScenePaletteTransformParameters transformParameters;
    MI_CpuFill8(&transformParameters, 0, 8);
    if (command[2] == 0) {
        transformParameters.mode = 1;
        transformParameters.transformPercent = 0x64;
    } else {
        transformParameters.mode = 0;
        transformParameters.transformPercent = 0;
    }
    transformParameters.stepCountMinusOne = command[3];
    if (Graphics_ConfigureScenePaletteTransform(&transformParameters) == 0) return 0x10;
    opcodeContext->waitPredicate = Graphics_IsPaletteTransformComplete;
    if (command[2] != 0) opcodeContext->waitValue = (u32)Graphics_ReleasePaletteTransformBuffers;
    return 0x15;
}

#include "event_script_opcode.h"
typedef struct { s32 a; u8 b; u8 pad; u16 h; } L;
extern void MI_CpuFill8(void *d, u32 v, u32 n);
extern s32 Graphics_ConfigureScenePaletteTransform(L *l);
extern void Graphics_IsPaletteTransformComplete(void);
extern void Graphics_ReleasePaletteTransformBuffers(void);
s32 EventScript_OpSetPaletteTransform(EventScriptContext *opcodeContext, u8 *command) {
    u8 *self = (u8 *)opcodeContext;
    L l;
    MI_CpuFill8(&l, 0, 8);
    if (command[2] == 0) {
        l.a = 1;
        l.b = 0x64;
    } else {
        l.a = 0;
        l.b = 0;
    }
    l.h = command[3];
    if (Graphics_ConfigureScenePaletteTransform(&l) == 0) return 0x10;
    *(void **)(self + 0x1c) = (void *)Graphics_IsPaletteTransformComplete;
    if (command[2] != 0) *(void **)(self + 8) = (void *)Graphics_ReleasePaletteTransformBuffers;
    return 0x15;
}

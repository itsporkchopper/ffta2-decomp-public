#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern void Graphics_ConfigureMainScreenFade(u32 a, u32 b, u32 c);
extern s32 Graphics_QueryScreenFadeComplete(u32 a);
s32 EventScript_OpConfigureMainScreenFadeAndWait(EventScriptContext *opcodeContext, u8 *a) {
    S *s = (S *)opcodeContext;
    Graphics_ConfigureMainScreenFade(a[2], a[4], a[3]);
    if (Graphics_QueryScreenFadeComplete(1) != 0) return 0x10;
    s->f1c = Graphics_QueryScreenFadeComplete;
    s->f8 = 1;
    return 0x16;
}

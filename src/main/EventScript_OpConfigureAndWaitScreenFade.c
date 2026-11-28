#include "event_script_opcode.h"
typedef struct { u8 pad[8]; u32 f8; u8 pad2[0x10]; void *f1c; } O;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Graphics_ConfigureScreenFadeFromDescriptor(void *p);
extern s32 Graphics_QueryScreenFadeComplete(u32 a);
#pragma opt_lifetimes off
#pragma opt_propagation off

s32 EventScript_OpConfigureAndWaitScreenFade(EventScriptContext *opcodeContext, u8 *command)
{
    O *scriptView = (O *)opcodeContext;
    struct { u32 a, b; u8 c; u8 pad; u16 d; u32 e; } s;
    u32 b;    u8 a;    u32 d;    u32 c;    s32 t;

    t = command[2];
    d = command[3];
    c = command[4];
    a = (t >> 4) & 0xf;
    b = t & 0xf;
    MI_CpuFill8(&s, 0, 0x10);
    s.a = a;
    s.b = b;
    s.c = c;
    s.d = d;
    Graphics_ConfigureScreenFadeFromDescriptor(&s);
    if (Graphics_QueryScreenFadeComplete(a) != 0) return 0x10;
    scriptView->f1c = (void *)Graphics_QueryScreenFadeComplete;
    scriptView->f8 = a;
    return 0x16;
}

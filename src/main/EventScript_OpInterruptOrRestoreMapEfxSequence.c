#include "event_script_opcode.h"
typedef struct { u8 b0, b1; } Q;
extern Q *EventScript_GetSceneLoadParameters(void);
extern void EfxMapController_InterruptOrRestoreSequence(u32 a, u32 b);
s32 EventScript_OpInterruptOrRestoreMapEfxSequence(EventScriptContext *scriptContext, u8 *command) {
    s32 x, f;
    Q *q = EventScript_GetSceneLoadParameters();
    x = command[2];
    f = (x & 1) == 0;
    if (q->b1 != 0) EfxMapController_InterruptOrRestoreSequence(f, ((x >> 1) & 1) == 0);
    return 0x10;
}

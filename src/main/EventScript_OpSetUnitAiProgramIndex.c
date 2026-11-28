#include "event_script_opcode.h"
typedef struct { u8 p[0x18]; u16 h; } T;
extern s32 Unit_ResolveSelector(u32 a);
extern s32 Unit_GetProperty(s32 o, s32 m);
static inline BOOL z(s32 o) { return Unit_GetProperty(o, 6) == 0; }
s32 EventScript_OpSetUnitAiProgramIndex(EventScriptContext *scriptContext, u8 *command) {
    T *t;
    s32 o = Unit_ResolveSelector(command[2]);
    if (z(o)) return 0x10;
    t = (T *)Unit_GetProperty(o, 1);
    if (t != 0) t->h = command[3] | (command[4] << 8);
    return 0x10;
}

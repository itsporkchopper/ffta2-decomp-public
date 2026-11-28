#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 Unit_ResolveSelector(u32 a);
extern s32 Unit_GetProperty(s32 o, s32 m);
extern void UnitActor_LoadAnimationBindingsInCurrentDirectionByUnit(s32 o, u32 b, u32 c);
static inline BOOL z(s32 o) { return Unit_GetProperty(o, 6) == 0; }
s32 EventScript_OpLoadUnitAnimationBindingsAndWait(EventScriptContext *opcodeContext, u8 *command) {
    S *scriptView = (S *)opcodeContext;
    s32 o = Unit_ResolveSelector(command[2]);
    if (z(o)) return 0x10;
    UnitActor_LoadAnimationBindingsInCurrentDirectionByUnit(o, (u16)(command[3] | (command[4] << 8)), 1);
    scriptView->f8 = o;
    return 0x1c;
}

#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 Unit_ResolveSelector(u32 selector);
extern void UnitActor_SetVisibleByUnit(s32 unit, u32 visible);
s32 EventScript_OpSetUnitActorVisible(EventScriptContext *scriptContext, u8 *command) {
 u32 visible; if (command[3] != 0) visible = 1; else visible = 0;
 UnitActor_SetVisibleByUnit(Unit_ResolveSelector(command[2]), visible);
 return 0x10;
}

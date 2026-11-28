#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 Unit_ResolveSelector(u32 a);
extern void UnitActor_SetVisibleByUnit(s32 o, u32 b);
s32 EventScript_OpSetUnitActorVisible(EventScriptContext *scriptContext, u8 *command) {
 u32 f; if (command[3] != 0) f = 1; else f = 0;
 UnitActor_SetVisibleByUnit(Unit_ResolveSelector(command[2]), f);
 return 0x10;
}

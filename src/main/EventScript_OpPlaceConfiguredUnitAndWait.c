#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 EventScript_PlaceUnitFromCompactCommand(u8 *a, u32 b);
extern void Battle_AreResourceAndActorQueuesEmpty();
s32 EventScript_OpPlaceConfiguredUnitAndWait(EventScriptContext *opcodeContext, u8 *a) {
    S *s = (S *)opcodeContext;
 s32 r = EventScript_PlaceUnitFromCompactCommand(a, 0);
 if (r == 0) { return 0x10; } else { s->f1c = Battle_AreResourceAndActorQueuesEmpty; return 0x15; }
}

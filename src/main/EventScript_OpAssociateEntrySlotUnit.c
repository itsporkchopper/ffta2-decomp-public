#include "event_script_opcode.h"
typedef struct { s32 a, b; } P;
extern s32 Unit_ResolveSelector(u32 a);
extern void ClanPub_AssociateEntrySlotObjectsAndRefreshState(u32 a, P *p, u32 n);
s32 EventScript_OpAssociateEntrySlotUnit(EventScriptContext *scriptContext, u8 *command) {
 P p = {0, 0}; u32 h;
 h = (u16)(command[2] | (command[3] << 8));
 p.a = Unit_ResolveSelector(command[4]);
 ClanPub_AssociateEntrySlotObjectsAndRefreshState(h, &p, 1);
 return 0x10;
}

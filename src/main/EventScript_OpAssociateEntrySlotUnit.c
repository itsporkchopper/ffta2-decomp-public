#include "event_script_opcode.h"
typedef struct { s32 a, b; } P;
extern s32 Unit_ResolveSelector(u32 a);
extern void ClanPub_AssociateEntrySlotObjectsAndRefreshState(u32 a, P *p, u32 n);
s32 EventScript_OpAssociateEntrySlotUnit(EventScriptContext *s, u8 *a) {
 P p = {0, 0}; u32 h;
 h = (u16)(a[2] | (a[3] << 8));
 p.a = Unit_ResolveSelector(a[4]);
 ClanPub_AssociateEntrySlotObjectsAndRefreshState(h, &p, 1);
 return 0x10;
}

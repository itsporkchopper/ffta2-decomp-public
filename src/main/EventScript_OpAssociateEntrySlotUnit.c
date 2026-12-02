#include "event_script_opcode.h"
typedef struct { s32 firstUnit, b; } EntryUnitList;
extern s32 Unit_ResolveSelector(u32 selector);
extern void ClanPub_AssociateEntrySlotObjectsAndRefreshState(u32 entryId, EntryUnitList *unitList, u32 unitCount);
s32 EventScript_OpAssociateEntrySlotUnit(EventScriptContext *scriptContext, u8 *command) {
 EntryUnitList unitList = {0, 0}; u32 entryId;
 entryId = (u16)(command[2] | (command[3] << 8));
 unitList.firstUnit = Unit_ResolveSelector(command[4]);
 ClanPub_AssociateEntrySlotObjectsAndRefreshState(entryId, &unitList, 1);
 return 0x10;
}

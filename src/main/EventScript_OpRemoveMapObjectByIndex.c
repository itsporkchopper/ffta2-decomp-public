#include "event_script_opcode.h"
extern void BattleMapObject_RemoveAndTryClearTileDataByIndex(u32 a);
s32 EventScript_OpRemoveMapObjectByIndex(EventScriptContext *scriptContext, u8 *command) { BattleMapObject_RemoveAndTryClearTileDataByIndex(command[2]); return 0x10; }

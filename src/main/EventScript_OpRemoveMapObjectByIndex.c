#include "event_script_opcode.h"
extern void BattleMapObject_RemoveAndTryClearTileDataByIndex(u32 a);
s32 EventScript_OpRemoveMapObjectByIndex(EventScriptContext *s, u8 *a) { BattleMapObject_RemoveAndTryClearTileDataByIndex(a[2]); return 0x10; }

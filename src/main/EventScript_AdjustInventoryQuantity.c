#include "event_script_opcode.h"
extern u32 EventScript_GetResult(void);
extern void Inventory_AdjustQuantity(u32, s32);
s32 EventScript_AdjustInventoryQuantity(EventScriptContext *scriptContext, u8 *command)
{
    u32 v = (u16)(command[2] | (command[3] << 8));
    s32 s = (s8)command[4];
    if (v == 0xffff) v = (u16)EventScript_GetResult();
    Inventory_AdjustQuantity(v, s);
    return 0x10;
}

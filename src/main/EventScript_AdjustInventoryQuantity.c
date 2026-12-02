#include "event_script_opcode.h"
extern u32 EventScript_GetResult(void);
extern void Inventory_AdjustQuantity(u32, s32);
s32 EventScript_AdjustInventoryQuantity(EventScriptContext *scriptContext, u8 *command)
{
    u32 itemId = (u16)(command[2] | (command[3] << 8));
    s32 quantityDelta = (s8)command[4];
    if (itemId == 0xffff) itemId = (u16)EventScript_GetResult();
    Inventory_AdjustQuantity(itemId, quantityDelta);
    return 0x10;
}

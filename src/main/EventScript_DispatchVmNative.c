#include "script_vm.h"

extern const char gEventScriptAdjustInventoryQuantityArgumentFormat[];
extern const char gEventScriptTestTileRectangleOccupancyArgumentFormat[];
extern s32 Inventory_AdjustQuantity(s32, s32);
extern s32 EventScript_TestTileRectangleOccupancy(s32, s32, s32, s32, s32);
extern s32 ScriptBuiltin_DispatchGameDataOperations(void *, u32);

s32 EventScript_DispatchVmNative(ScriptVm *vm, s32 functionId)
{
    switch (functionId) {
    case 0x4000: {
        s32 itemId;
        s32 quantityDelta;
        ScriptVm_ReadArguments(vm, gEventScriptAdjustInventoryQuantityArgumentFormat, &itemId, &quantityDelta);
        vm->intResult = Inventory_AdjustQuantity((u16)itemId, (s8)quantityDelta);
        return 2;
    }
    case 0x4001: {
        s32 unit;
        s32 x0;
        s32 y0;
        s32 x1;
        s32 y1;
        ScriptVm_ReadArguments(vm, gEventScriptTestTileRectangleOccupancyArgumentFormat, &unit, &x0, &y0, &x1, &y1);
        vm->intResult = EventScript_TestTileRectangleOccupancy(unit, x0 & 0xff, y0 & 0xff, x1 & 0xff, y1 & 0xff);
        return 2;
    }
    default:
        return ScriptBuiltin_DispatchGameDataOperations(vm, functionId);
    }
}

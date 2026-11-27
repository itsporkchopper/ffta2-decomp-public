#include "types.h"

typedef struct {
    u8 pad[0x208];
    s32 f208;
} S;

extern const char gEventScriptAdjustInventoryQuantityArgumentFormat[];
extern const char gEventScriptNativeOperation16385ArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Inventory_AdjustQuantity(s32, s32);
extern s32 EventScript_TestTileRectangleOccupancy(s32, s32, s32, s32, s32);
extern s32 ScriptBuiltin_DispatchGameDataOperations();

s32 EventScript_DispatchVmNative(S *self, s32 msg)
{
    switch (msg) {
    case 0x4000: {
        s32 a;
        s32 b;
        ScriptVm_ReadArguments(self, gEventScriptAdjustInventoryQuantityArgumentFormat, &a, &b);
        self->f208 = Inventory_AdjustQuantity((u16)a, (s8)b);
        return 2;
    }
    case 0x4001: {
        s32 a;
        s32 b;
        s32 c;
        s32 d;
        s32 e;
        ScriptVm_ReadArguments(self, gEventScriptNativeOperation16385ArgumentFormat, &a, &b, &c, &d, &e);
        self->f208 = EventScript_TestTileRectangleOccupancy(a, b & 0xff, c & 0xff, d & 0xff, e & 0xff);
        return 2;
    }
    default:
        return ScriptBuiltin_DispatchGameDataOperations(self, msg);
    }
}

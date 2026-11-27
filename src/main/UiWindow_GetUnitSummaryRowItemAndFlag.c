#include "types.h"

typedef struct Obj {
    u8 pad0[0x7c];
    s32 f7c;
    s32 f80;
    u8 pad84;
    u8 f85;
} Obj;

extern const u8 gUiWindowUnitSummaryRowEventTemplatePropertyIds[];
extern const u8 gUiWindowUnitSummaryItemVisibilityMasks[];

extern s32 Unit_GetEventTemplateProperty(s32 a, s32 b);
extern s32 Unit_GetStockRecordItemAtIndex(s32 a, s32 b);
extern s32 Unit_GetProperty(s32 a, s32 b);
extern s32 BattleSlot_GetProperty(s32 a, s32 b);

s32 UiWindow_GetUnitSummaryRowItemAndFlag(Obj *o, u32 idx, s32 *out)
{
    s32 r;
    s32 h;
    s32 x;

    r = Unit_GetEventTemplateProperty(o->f80, gUiWindowUnitSummaryRowEventTemplatePropertyIds[idx]);
    h = Unit_GetStockRecordItemAtIndex(r, o->f85);
    x = Unit_GetProperty(o->f80, 1);
    *out = 0;
    switch (idx) {
    case 0:
    case 1:
    case 2:
    case 3:
        if ((u32)BattleSlot_GetProperty(x, 0x3d) >= 4) *out = 1;
        break;
    case 4:
        if (BattleSlot_GetProperty(x, 0x3c) != 0) *out = 1;
        break;
    case 5:
        if (BattleSlot_GetProperty(x, 0x3e) != 0) *out = 1;
        break;
    }
    if ((gUiWindowUnitSummaryItemVisibilityMasks[o->f7c] & (1 << idx)) == 0) h = 0xffff;
    return h;
}

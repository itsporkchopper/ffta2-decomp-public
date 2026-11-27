#include "types.h"
typedef struct { u32 a; u32 b; } P8;
typedef struct { u16 h; u16 h2; u32 w4; u8 b8; u8 pad[3]; u32 f; } F;
extern F gBattleFirstUnitWindowSelectionDescriptor[];
extern u8 gBattlePendingUnitWindowSelectionStorage;
extern s32 MenuGraphics_GetSelectedUnit(void);
extern s32 Unit_GetProperty(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiWindow_HideSharedMessageWindow(s32 a);
extern void Battle_ApplyPendingUnitWindowSelections(void);

static inline BOOL chk(s32 d)
{
    return (Unit_GetProperty(d, 8) & 0x20) != 0;
}

void Battle_SetUnitWindowSelection(s32 d, s32 b, s32 idx, u16 *src)
{
    F *e = &gBattleFirstUnitWindowSelectionDescriptor[idx];
    u8 t;
    u32 h;
    if (b != 0 && d != 0) {
        s32 c = MenuGraphics_GetSelectedUnit();
        if (c != d) {
            gBattlePendingUnitWindowSelectionStorage = Unit_GetProperty(d, 2);
        }
    }
    if (d == 0 || chk(d)) {
        gBattlePendingUnitWindowSelectionStorage = 0;
        MI_CpuFill8(e, 0, 0x10);
        UiWindow_HideSharedMessageWindow(idx);
        return;
    }
    t = Unit_GetProperty(d, 2);
    if (t == e->b8) {
        h = src == 0 ? 0 : *src;
        if (e->h == h) {
            Battle_ApplyPendingUnitWindowSelections();
            return;
        }
    }
    e->b8 = t;
    e->f |= 1;
    if (src != 0) {
        *(P8 *)e = *(P8 *)src;
    } else {
        MI_CpuFill8(e, 0, 8);
    }
    Battle_ApplyPendingUnitWindowSelections();
}

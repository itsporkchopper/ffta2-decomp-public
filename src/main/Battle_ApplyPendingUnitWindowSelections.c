#include "types.h"
typedef struct { u32 f; u8 pad[12]; } F;
typedef struct { u8 a; u8 pad[15]; } E;
extern F gBattleFirstUnitWindowSelectionFlags[];
extern E gBattleFirstUnitWindowSelectedSlotIndex[];
extern F gBattleFirstUnitWindowSelectionDescriptor[];
extern u8 gBattlePendingUnitWindowSelectionStorage;
extern s32 Battle_GetUnitBySlotIndex();
extern s32 UiWindow_TryShowUnitMessageWindow(s32 a, s32 b, void *c);
extern s32 MenuGraphics_RequestUnitSelection(s32 a);
#pragma opt_strength_reduction off
void Battle_ApplyPendingUnitWindowSelections(void)
{
    s32 i = 0;
    goto cond;
body:
    if (gBattleFirstUnitWindowSelectionFlags[i].f & 1) {
        if (UiWindow_TryShowUnitMessageWindow(i, Battle_GetUnitBySlotIndex(gBattleFirstUnitWindowSelectedSlotIndex[i].a), &gBattleFirstUnitWindowSelectionDescriptor[i]) != 0) {
            gBattleFirstUnitWindowSelectionFlags[i].f &= ~1;
        }
    }
    i++;
cond:
    if (i < 2) goto body;
    if (gBattlePendingUnitWindowSelectionStorage != 0) {
        if (MenuGraphics_RequestUnitSelection(Battle_GetUnitBySlotIndex()) != 0) {
            gBattlePendingUnitWindowSelectionStorage = 0;
        }
    }
}

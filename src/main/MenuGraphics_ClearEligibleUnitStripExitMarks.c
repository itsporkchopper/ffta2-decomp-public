#include "types.h"
extern BOOL MenuGraphics_GetUnitStripState(void);
extern s32 UnitList_CollectUnits(s32 mode, s32 selectionArgument, u32 *out, s32 n);
extern s32 Unit_IsEligibleForCurrentOrderSelection(u32 o);
extern void MenuGraphics_ClearUnitStripExitMarksForUnits(u32 *list, u8 n);
void MenuGraphics_ClearEligibleUnitStripExitMarks(void)
{
    u32 collectedUnits[12];
    u32 eligibleUnits[12];
    s32 collectedUnitCount, i, eligibleUnitCount;
    if (!MenuGraphics_GetUnitStripState()) return;
    collectedUnitCount = UnitList_CollectUnits(5, 0, collectedUnits, 0xc);
    eligibleUnitCount = 0;
    i = 0;
    goto cond;
body:
    if (collectedUnits[i] != 0) {
        if (Unit_IsEligibleForCurrentOrderSelection(collectedUnits[i]) != 0) {
            eligibleUnits[eligibleUnitCount] = collectedUnits[i];
            eligibleUnitCount++;
        }
    }
    i++;
cond:
    if (i < collectedUnitCount) goto body;
    if (eligibleUnitCount == 0) return;
    MenuGraphics_ClearUnitStripExitMarksForUnits(eligibleUnits, eligibleUnitCount);
}

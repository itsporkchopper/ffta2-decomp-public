#include "types.h"
extern BOOL MenuGraphics_GetUnitStripState(void);
extern s32 UnitList_CollectUnits(s32 a, s32 b, u32 *out, s32 n);
extern s32 Unit_IsEligibleForCurrentOrderSelection(u32 o);
extern void MenuGraphics_ClearUnitStripExitMarksForUnits(u32 *p, u8 n);
void MenuGraphics_ClearEligibleUnitStripExitMarks(void)
{
    u32 b[12];
    u32 a[12];
    s32 n, i, cnt;
    if (!MenuGraphics_GetUnitStripState()) return;
    n = UnitList_CollectUnits(5, 0, b, 0xc);
    cnt = 0;
    i = 0;
    goto cond;
body:
    if (b[i] != 0) {
        if (Unit_IsEligibleForCurrentOrderSelection(b[i]) != 0) {
            a[cnt] = b[i];
            cnt++;
        }
    }
    i++;
cond:
    if (i < n) goto body;
    if (cnt == 0) return;
    MenuGraphics_ClearUnitStripExitMarksForUnits(a, cnt);
}

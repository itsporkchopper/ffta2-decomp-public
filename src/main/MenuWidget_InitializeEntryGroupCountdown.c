#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u8 st : 4; u8 m : 4; u8 b1; } R;
typedef struct { u8 type; } T;
typedef struct { u8 b0, b1; u16 h2; u16 l[8]; s32 f0 : 1; s32 f1 : 1; u8 b18; } W;
typedef struct { u8 n : 3; u8 m : 2; u8 r : 3; } B;
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern T *SystemData_GetMenuEntryDefinition(u32 id);
extern u32 MenuWidget_GetEntryInitialDayCountdown(u32 id);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 id, W *w);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(R *r);
extern void MenuWidget_InitializeEntryMemberEvaluationCountdown(u32 id, u32 v);
extern void MenuWidget_RecountTypeOneAndTwoStateFilteredEntries(void);
extern void MenuWidget_RecountStateFilteredAssignedUnits(void);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u32 UnitList_CollectUnits(u32 a, u32 id, u32 *buf, u32 n);
extern void MenuWidget_StoreEntryEvaluationSummary(u32 id, B *b, u32 z);
void MenuWidget_InitializeEntryGroupCountdown(u32 id, s32 flag)
{
    W w;
    u32 arr[6];
    B b;
    R *r;
    T *t;
    u8 v;
    u16 *p;
    s32 n, k;
    r = MenuWidget_GetSavedEntryRecord(id);
    t = SystemData_GetMenuEntryDefinition(id);
    switch (r->st) {
    case 1: case 2: case 3: case 10: case 11:
        break;
    case 0: case 4: case 5: case 6: case 7: case 8: case 9:
    default:
        return;
    }
    if (t->type == 5) return;
    v = MenuWidget_GetEntryInitialDayCountdown(id);
    n = MenuWidget_BuildEntryGroupSummaryFromRecords(id, &w);
    k = 0;
    p = w.l;
    goto c0;
b0:
    {
        R *x = MenuWidget_GetSavedEntryRecord(p[k]);
        if (MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(x) != 0) {
            x->b1 = v;
        } else {
            MenuWidget_InitializeEntryMemberEvaluationCountdown(p[k], v);
        }
    }
    k++;
c0:
    if (k < n) goto b0;
    MenuWidget_RecountTypeOneAndTwoStateFilteredEntries();
    MenuWidget_RecountStateFilteredAssignedUnits();
    if (flag == 0) return;
    MI_CpuFill8(&b, 0, 1);
    b.n = UnitList_CollectUnits(1, id, arr, 6);
    b.m = 1;
    MenuWidget_StoreEntryEvaluationSummary(id, &b, 0);
}

#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
typedef struct { u8 st : 4; u8 m : 4; } R;
typedef struct { u8 type; u8 p1[0xf]; u8 b10; u8 p2[0x47]; u16 h58; } T;
typedef struct { u16 h0, h2; u16 l[8]; s32 pad : 1; s32 f : 1; u32 x; } W;
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern T *SystemData_GetMenuEntryDefinition(u32 id);
extern void SaveData_SetFlag(u32 a, u32 b);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 id, W *w);
extern void MenuWidget_InitializeEntryGroupMemberDayCountdown(u32 id, u32 v, s32 c);
void MenuWidget_StartEntryGroupDayCountdown(u32 id, s32 flag)
{
    W w;
    R *r; T *t; s32 n, k;
    r = MenuWidget_GetSavedEntryRecord(id);
    t = SystemData_GetMenuEntryDefinition(id);
    if (r->st == 3) return;
    if (flag == 0) {
        if (r->st != 1 && r->st != 2) return;
    }
    if (t->type == 5) return;
    if (t->h58 != 0) SaveData_SetFlag(t->h58, 0);
    n = MenuWidget_BuildEntryGroupSummaryFromRecords(id, &w);
    k = 0;
    goto c0;
b0:
    {
        s32 fl = 1;
        if (w.f != 0) {
            if (w.h2 != w.l[k]) fl = 0;
        }
        MenuWidget_InitializeEntryGroupMemberDayCountdown(w.l[k], t->b10, fl);
        k++;
    }
c0:
    if (k < n) goto b0;
}

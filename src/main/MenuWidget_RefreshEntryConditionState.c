#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; u8 b1; } R;
typedef struct { u8 p0[0x58]; u16 h58; } C;
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern C *SystemData_GetMenuEntryDefinition(u32 id);
extern s32 MenuWidget_HasNonzeroEntryRecordResultCode(R *r);
extern s32 MenuWidget_ClassifyEntryPrerequisites(u32 id);
extern void MenuWidget_TransitionEntryState(u32 id, u32 a, u32 b);
extern s32 SaveData_GetFlag(u32 v);
extern void MenuWidget_BuildEntryGroupSummaryFromRecords(u32 id, void *o);
extern void MenuWidget_ApplyEntryStateOneTransition(u32 id);
void MenuWidget_RefreshEntryConditionState(u32 id)
{
    R *r = MenuWidget_GetSavedEntryRecord(id);
    u16 buf[14];
    C *c;
    SystemData_GetMenuEntryDefinition(id);
    switch (r->lo) {
    case 0:
        if (MenuWidget_ClassifyEntryPrerequisites(id) != 1) return;
        MenuWidget_ApplyEntryStateOneTransition(id);
        return;
    case 1:
        if (MenuWidget_HasNonzeroEntryRecordResultCode(r) != 0) return;
        if (MenuWidget_ClassifyEntryPrerequisites(id) == 1) return;
        MenuWidget_TransitionEntryState(id, 0, 0);
        return;
    case 5: case 6: case 10: case 11:
        if (r->f != 2) return;
        MenuWidget_BuildEntryGroupSummaryFromRecords(id, buf);
        c = SystemData_GetMenuEntryDefinition(buf[1]);
        if (c->h58 == 0) return;
        if (SaveData_GetFlag(c->h58) == 0) return;
        r->f = 3;
        break;
    default:
        break;
    }
}
